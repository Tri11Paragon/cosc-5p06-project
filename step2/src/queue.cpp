/*
 *  <Short Description>
 *  Copyright (C) 2025  Brett Terpstra
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <omnetpp.h>
#include <queue>

#include "defines.hh"

using namespace omnetpp;

class GreedyQueue : public cSimpleModule
{
    cMessage *sendTimer = nullptr;
    std::queue<cMessage*> pending_messages;
    long limit = -1;
protected:
    void initialize() override
    {
        limit = par("capacity").intValue();
        sendTimer = new cMessage("sendTimer");
        scheduleAt(simTime() + simtime_t{1, SIMTIME_MS}, sendTimer);
    }

    void handleMessage(cMessage* msg) override
    {
        if (msg->isSelfMessage())
        {
            const auto channel = gate("serverOut")->getTransmissionChannel();

            // is the channel clear?
            if (channel->getTransmissionFinishTime() <= simTime())
            {
                const auto top = pending_messages.front();
                pending_messages.pop();
                send(top, "serverOut");
            }

            scheduleAt(simTime() + simtime_t{1, SIMTIME_MS}, sendTimer);
            return;
        }
        switch (msg->par("sender").longValue())
        {
            // if we receive a message from the server, it's already transmitted along our congested channel.
        case messages::sender::server():
            send(msg, "clientOut", static_cast<int>(msg->par("client").longValue()));
            break;
            // client messages need to be queued. We are a greedy queue so we will just put them in the order they arrive
        case messages::sender::client():
            if (limit > 0 && pending_messages.size() >= static_cast<size_t>(limit))
            {
                // message is dropped!
                // TODO: stats
                delete msg;
                return;
            }
            pending_messages.push(msg);
            break;
        default:
            BLT_ERROR("Unknown Sender. Unable to route");
            break;
        }
    }

    ~GreedyQueue() override
    {
        delete sendTimer;
    }
};

Define_Module(GreedyQueue)
