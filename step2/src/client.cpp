/*
 * Client.cc
 *
 *  Created on: Nov 2, 2025
 *      Author: brett
 */
#include <cstring>
#include <filesystem>
#include <omnetpp.h>
#include "defines.hh"
#include "image_data_m.h"
#include "update_weights_m.h"
#include <blt/fs/stream_wrappers.h>

#include "train_m.h"

using namespace omnetpp;

class Client : public cSimpleModule
{
public:
    float weights[weights_size]{};

protected:
    void initialize() override;
    void handleMessage(cMessage* msg) override;

    void transmit(cMessage* msg);
};

void Client::transmit(cMessage* msg)
{
    auto* transmit = new cPacket(("Trasmission" + std::string(msg->getName())).c_str());
    transmit->setKind(ClientMessage_t::Transmit);
    transmit->addPar("Message").setTakeOwnership(false);
    transmit->par("Message").setObjectValue(msg);
    transmit->addPar("falloff").setLongValue(0);
    scheduleAt(simTime() + SimTime(1, SIMTIME_MS), transmit);
}

Define_Module(Client);

void Client::initialize()
{
}

void Client::handleMessage(cMessage* msg)
{
    switch (msg->getKind())
    {
    case ClientMessage_t::Transmit:
        {
            auto channel = gate("connection$o")->getTransmissionChannel();
            auto& falloff_par = msg->par("falloff");

            if (channel->getTransmissionFinishTime() <= simTime())
            {
                auto obj = dynamic_cast<cMessage*>(msg->par("Message").getObjectValue());
                delete msg;
                send(obj, "connection$o");
            }else
            {
                // reschedule the transmission with some random delay.
                auto falloff = static_cast<int>(falloff_par.longValue());
                // keep increasing the falloff if we keep failing to send.
                auto new_falloff = intuniform(falloff, falloff+100);
                // reduce if the falloff is too high.
                if (new_falloff > 1000)
                    new_falloff -= 1000;
                falloff_par.setLongValue(new_falloff);

                scheduleAt(channel->getTransmissionFinishTime() + SimTime(new_falloff, SIMTIME_MS), msg);
            }
        }
        return;
    case ClientMessage_t::SendData:
        // send data to server
        {
            auto* pkt = new ClientData("SendServerData");
            pkt->setKind(BaseStationMessage_t::ReceiveImageData);
            std::filesystem::path client_path = "client_" + std::to_string(getIndex());
            std::ifstream file{client_path / "images.dat", std::ios::in | std::ios::binary};
            blt::fs::fstream_reader_t reader{file};
            blt::fs::reader_serializer_t serializer{reader};
            long images_per_client = 0;
            unsigned int number_of_rows = 0;
            unsigned int row_length = 0;
            serializer >> images_per_client;
            serializer >> number_of_rows;
            serializer >> row_length;
            BLT_TRACE("Sending {} images of size {}x{}", images_per_client, number_of_rows, row_length);
            pkt->setImagesPerClient(images_per_client);
            pkt->setNumberOfRows(number_of_rows);
            pkt->setRowLength(row_length);
            const auto length = images_per_client * number_of_rows * row_length;
            pkt->setDataArraySize(length);

            std::unique_ptr<unsigned char[]> data(new unsigned char[length]);
            file.read(reinterpret_cast<char*>(data.get()), length);
            for (long i = 0; i < length; i++)
                pkt->setData(i, data[i]);

            transmit(pkt);
        }
        break;
    case ClientMessage_t::StartTraining:
        {
            auto lmsg = msg->dup();
            lmsg->setKind(ClientMessage_t::PerformTrainingStep);
            scheduleAt(simTime() + SimTime(1, SIMTIME_MS), lmsg);
        }
        break;
    case ClientMessage_t::UpdateWeights:
        {
            auto weightMsg = check_and_cast<UpdateWeights*>(msg);
            for (int i = 0; i < weights_size; i++)
                weights[i] = weightMsg->getWeights(i);
        }
        break;
    case ClientMessage_t::PerformTrainingStep:
        {
            auto trainMsg = check_and_cast<TrainMsg*>(msg);

            if (trainMsg->getLocalSteps() > 0)
            {
                // state-of-the-art simulated training.
                for (float& weight : weights)
                    weight = static_cast<float>(uniform(0, 1));
                const auto weight_update = new UpdateWeights("UpdateWeights");
                weight_update->setKind(BaseStationMessage_t::UpdateWeights);
                weight_update->setNumber_of_weights(weights_size);
                weight_update->setWeightsArraySize(weights_size);

                for (int i = 0; i < weights_size; i++)
                    weight_update->setWeights(i, weights[i]);

                transmit(weight_update);

                trainMsg->setLocalSteps(trainMsg->getLocalSteps() - 1);
                scheduleAt(simTime() + SimTime(1, SIMTIME_MS), trainMsg->dup());
            }
            else
            {
                auto finished = new cMessage("FinishedTraining");
                finished->setKind(BaseStationMessage_t::FinishedTraining);
                transmit(finished);
            }
        }
        break;
    case ClientMessage_t::ReceiveData:
        // Handle saving data from the server. Doesn't matter here because I'm not doing any training.
        break;
    default:
        break;
    }
    delete msg;
}
