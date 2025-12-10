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
#include <image_data.h>
#include <queue>
#include <logistic.h>


using namespace omnetpp;


class BLTBaseStation final : public cSimpleModule
{
    cMessage* sendTimer = nullptr;

    std::queue<cMessage*> pending_messages;
    long limit = -1;
    long client_count = 0;
protected:
    void initialize() override
    {
        client_count = getSimulation()->getSystemModule()->par("numClients");
        image_resource_manager.init(client_count);

        limit = par("capacity").intValue();
        sendTimer = new cMessage("sendTimer");

        scheduleAt(simTime() + simtime_t{1, SIMTIME_MS}, sendTimer);
    }

    void broadcast_weights(const logistic_data_t& data)
    {
        for (long i = 0; i < client_count; i++)
        {
            const auto msg = new UpdateWeights("update_weights");
            msg->setKind(messages::kind::update_weights());
            for (size_t j = 0; j < data.weights.size(); j++)
                msg->setWeights(j, data.weights[j]);
            msg->setBias(data.bias);
            transmit(msg, static_cast<int>(i));
        }
    }

    void transmit(cMessage* msg, const int client)
    {
        msg->addPar("client") = client;
        msg->addPar("sender") = messages::sender::server();

        if (limit > 0 && pending_messages.size() >= static_cast<size_t>(limit))
        {
            // message is dropped!
            // TODO: stats
            delete msg;
            return;
        }

        pending_messages.push(msg);
    }

    void handleMessage(cMessage* msg) override
    {
        if (msg->isSelfMessage())
        {
            const auto channel = gate("out")->getTransmissionChannel();

            if (channel->getTransmissionFinishTime() <= simTime())
            {
                const auto top = pending_messages.front();
                pending_messages.pop();
                send(top, "out");
            }

            scheduleAt(simTime() + simtime_t{1, SIMTIME_MS}, msg);
            return;
        }

        switch (msg->getKind())
        {
        case messages::kind::update_weights():

            break;
        default:
            BLT_WARN("Unknown message kind '{}'!", msg->getKind());
            break;
        }
    }

    ~BLTBaseStation() override
    {
        cSimpleModule::cancelAndDelete(sendTimer);
    }
};

Define_Module(BLTBaseStation);
