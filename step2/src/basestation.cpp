/*
 * basestation.cc
 *
 *  Created on: Nov 3, 2025
 *      Author: brett
 */
#include <cstring>
#include <omnetpp.h>
#include <iostream>
#include "defines.hh"
#include <filesystem>
#include <blt/fs/stream_wrappers.h>
#include "train_m.h"
#include "update_weights_m.h"

using namespace omnetpp;


void setup_clients(const long amount)
{
    BLT_TRACE("{}", std::filesystem::current_path());
    if (!std::filesystem::exists(images_file) || !std::filesystem::exists(image_labels))
        throw std::runtime_error("Images or labels file not found!");
    const idx_file_t images{images_file};
    const idx_file_t labels{image_labels};

    BLT_ASSERT_MSG(images.get_dimensions()[0] == labels.get_dimensions()[0],
                   "We expected the same amount of images and labels");

    const auto total_images = static_cast<long>(images.get_dimensions()[0]);
    const auto image_size = images.data_size(1);
    BLT_TRACE("Loaded {} images of size {}", total_images, image_size);
    const auto row_length = images.get_dimensions()[2];
    const auto number_of_rows = images.get_dimensions()[1];
    BLT_TRACE("Image dimensions: {}x{}", number_of_rows, row_length);

    const auto images_per_client = total_images / amount;
    BLT_TRACE("Images per client: {}", images_per_client);

    auto& image_array = images.get_data_as<blt::u8>();
    auto& label_array = labels.get_data_as<blt::u8>();
    BLT_TRACE("Loaded {} labels", label_array.size());

    for (long i = 0, client = 0; client < amount; i += images_per_client, ++client)
    {
        std::filesystem::path client_path = "client_" + std::to_string(client);
        std::filesystem::remove_all(client_path);
        std::filesystem::create_directories(client_path);
        // fstream: the worst C++ feature.
        std::ofstream file{client_path / "images.dat", std::ios::binary | std::ios::out};
        blt::fs::fstream_writer_t writer{file};
        // this will actually write the full size of the type to the file.
        blt::fs::writer_serializer_t serializer{writer};
        serializer << images_per_client;
        serializer << number_of_rows;
        serializer << row_length;
        for (long j = i; j < std::min(i + images_per_client, total_images); j++)
        {
            file << label_array[i];
            for (blt::u32 y = 0; y < number_of_rows; y++)
            {
                for (blt::u32 x = 0; x < row_length; x++)
                {
                    serializer << image_array[i * image_size + y * row_length + x];
                }
            }
        }
    }
}

class BaseStation : public cSimpleModule
{
private:
    long clientCount = 0;
    float best_weights[weights_size]{};
protected:
    void initialize() override;
    void handleMessage(cMessage* msg) override;

    void transmit(cMessage* msg, int client);
};

void BaseStation::transmit(cMessage* msg, const int client)
{
    auto* transmit = new cPacket(("Trasmission" + std::string(msg->getName())).c_str());
    transmit->setKind(BaseStationMessage_t::Transmit);
    transmit->addPar("Client").setLongValue(client);
    transmit->addPar("Message").setTakeOwnership(false);
    transmit->par("Message").setObjectValue(msg);
    transmit->addPar("falloff").setLongValue(0);
    scheduleAt(simTime() + SimTime(1, SIMTIME_MS), transmit);
}

Define_Module(BaseStation);

void BaseStation::initialize()
{
    cModule* network = getSimulation()->getSystemModule();
    clientCount = network->par("client_count").intValue();
    // meta init required to emulate a bunch of clients with "private" "data"
    setup_clients(clientCount);

    const int gate_size = gateSize("cons");

    for (int i = 0; i < gate_size; i++)
    {
        auto* msg = new cMessage("SendMeData");
        msg->setKind(ClientMessage_t::SendData);
        transmit(msg, i);
    }
}

void BaseStation::handleMessage(cMessage* msg)
{
    switch (msg->getKind())
    {
    case BaseStationMessage_t::Transmit:
        {
            const auto client = static_cast<int>(msg->par("Client").longValue());
            auto& falloff_par = msg->par("falloff");

            const auto channel = gate("cons$o", client)->getTransmissionChannel();

            if (channel->getTransmissionFinishTime() <= simTime())
            {
                const auto obj = dynamic_cast<cMessage*>(msg->par("Message").getObjectValue());
                delete msg;
                send(obj, "cons$o", client);
            }else
            {
                // reschedule the transmission with some random delay.
                const auto falloff = static_cast<int>(falloff_par.longValue());
                auto new_falloff = intuniform(falloff, falloff+100);
                // reduce if the falloff is too high.
                if (new_falloff > 1000)
                    new_falloff -= 1000;
                falloff_par.setLongValue(new_falloff);

                scheduleAt(channel->getTransmissionFinishTime() + SimTime(new_falloff, SIMTIME_MS), msg);
            }
        }
        return;
    case BaseStationMessage_t::LocalTrainNetwork:
        {
            // train network packet. Only used in very naive simulation.
            // because I have not setup the neural network yet,
            // we will pretend that training is occurring even if none is happening.
            const auto network_train_time = SimTime(100, SIMTIME_S);
            const auto weight_update = new UpdateWeights("UpdateWeights");
            weight_update->setKind(ClientMessage_t::UpdateWeights);
            weight_update->setNumber_of_weights(weights_size);
            weight_update->setWeightsArraySize(weights_size);
            // just random weights for now.
            for (int i = 0; i < weights_size; i++)
                weight_update->setWeights(i, static_cast<float>(uniform(0, 1.0)));
            const int gate_size = gateSize("cons");
            for (int i = 0; i < gate_size; i++)
                transmit(weight_update->dup(), i);
            delete weight_update;
            scheduleAt(simTime() + network_train_time, msg->dup());
        }
        break;
    case BaseStationMessage_t::ReceiveImageData:
        {
            static int data_fragment_num = 0;
            ++data_fragment_num;
            if constexpr (simulation_type == SimulationType_t::VERY_NAIVE)
            {
                if (data_fragment_num == clientCount)
                {
                    data_fragment_num = 0;
                    // all clients have sent their data
                    auto msg = new cMessage("TrainNetwork");
                    msg->setKind(BaseStationMessage_t::LocalTrainNetwork);
                    scheduleAt(simTime() + SimTime(1, SIMTIME_MS), msg);
                }
            } else if constexpr (simulation_type == SimulationType_t::NAIVE)
            {
                const int gate_size = gateSize("cons");
                int senderGateIndex = msg->getArrivalGate() ? msg->getArrivalGate()->getIndex() : -1;
                for (int i = 0; i < gate_size; i++)
                {
                    // do not self broadcast.
                    if (i == senderGateIndex)
                        continue;
                    const auto cpy = msg->dup();
                    cpy->setKind(ClientMessage_t::ReceiveData);
                    transmit(cpy, i);
                }
                if (data_fragment_num == clientCount)
                {
                    // all clients have sent their data
                    // inform them to start training.
                    for (int i = 0; i < gate_size; i++)
                    {
                        auto msg = new TrainMsg("StartTraining");
                        msg->setLocalSteps(local_steps);
                        msg->setKind(ClientMessage_t::StartTraining);
                        transmit(msg, i);
                    }
                }
            }
        }
        break;
    case BaseStationMessage_t::UpdateWeights:
        {
            // somebody thinks their weights are better than the base station's current weights.
            // later will replace this if with a real loss function + check.
            if (uniform(0, 1.0) < 0.5)
            {
                for (int i = 0; i < weights_size; i++)
                    best_weights[i] = check_and_cast<UpdateWeights*>(msg)->getWeights(i);

                // inform all the clients of the new best weights.
                const auto weight_update = new UpdateWeights("UpdateWeights");
                weight_update->setKind(ClientMessage_t::UpdateWeights);
                weight_update->setNumber_of_weights(weights_size);
                weight_update->setWeightsArraySize(weights_size);
                for (int i = 0; i < weights_size; i++)
                    weight_update->setWeights(i, best_weights[i]);
                const int gate_size = gateSize("cons");
                for (int i = 0; i < gate_size; i++)
                {
                    transmit(weight_update->dup(), i);
                }
                delete weight_update;
            }
        }
        break;
    case BaseStationMessage_t::FinishedTraining:
        {
            // immediately start training again once the client finishes.
            // No sync is done here.
            int senderGateIndex = msg->getArrivalGate() ? msg->getArrivalGate()->getIndex() : -1;
            if (senderGateIndex >= 0)
            {
                auto msg = new TrainMsg("StartTraining");
                msg->setLocalSteps(local_steps);
                msg->setKind(ClientMessage_t::StartTraining);
                transmit(msg, senderGateIndex);
            }
        }
        break;
    default:
        break;
    }
    delete msg;
}
