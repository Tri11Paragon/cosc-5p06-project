package ned_defs;

channel LimitedChannel extends ned.DatarateChannel
{
    delay = 10ms;
    datarate = 1Mbps;
}

simple GreedyQueue {
    parameters:
        @display("i=device/accesspoint");

        int capacity = -1;
    gates:
        input clientIn[];
        output clientOut[];

        input serverIn;
        output serverOut;
}

simple BLTBaseStation {
    parameters:
        @display("i=device/server");

        int capacity = -1;
    gates:
        input in;
        output out;
}

simple BLTClient {
    parameters:
        @display("i=device/cellphone");
        double minProcessTime @unit(ms) = 1ms;
        double maxProcessTime @unit(ms) = 50ms;
        double processTime @unit(ms) = uniform(minProcessTime, maxProcessTime);

        double acceptanceRate = 1
    gates:
        input in;
        output out;
}

network TheNetwork {
    parameters:
        int numClients = 10;
    submodules:
        base: BLTBaseStation;
        medium: GreedyQueue;
        clients[numClients]: BLTClient;
    connections:
        base.out --> LimitedChannel --> medium.serverIn;
        medium.serverOut --> LimitedChannel --> base.in;

        for i=0..numClients-1 {
            clients[i].out --> medium.clientIn++;
            medium.clientOut++ --> clients[i].in;
        }
}