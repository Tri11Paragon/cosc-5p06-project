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

class BLTClient : public cSimpleModule
{
    cMessage *sendTimer = nullptr;

protected:
    void initialize() override {
        sendTimer = new cMessage("sendTimer");
        scheduleAt(simTime() + simtime_t{1, SIMTIME_MS}, sendTimer);
    }

    void handleMessage(cMessage *msg) override {
        if (msg == sendTimer) {

            scheduleAt(simTime() + simtime_t{1, SIMTIME_MS}, sendTimer);
        } else {

        }
    }

    ~BLTClient() override {
        cSimpleModule::cancelAndDelete(sendTimer);

    }
};

Define_Module(BLTClient);
