package ned_defs;

//
// Very basic Client <-> Server Architecture because I don't really know how to use NED *yet*
//
simple Client
{
    gates:
        inout connection;
}

//
// TODO documentation
//
simple BaseStation
{
    gates:
        inout cons[];
}

network TheNetwork
{
    parameters:
        int client_count = 10 @prompt("Please provide the number of clients to use for this example.");
    submodules:
        baseStation: BaseStation {
            @display("p=54,46");
        }
        clients[client_count]: Client {
            @display("p=184,103");
        }
    connections:
        for i=0..sizeof(clients)-1 {
            baseStation.cons++ <--> LowSpeedConnection <--> clients[i].connection;
        }
}

channel LowSpeedConnection extends ned.DatarateChannel
{
    double minDistance @unit(m) = 10m @prompt("Min distance (m):");
    double maxDistance @unit(m) = 1000m @prompt("Max distance (m):");

    double distance @unit(m) = uniform(minDistance, maxDistance);
    datarate = 0.1Mbps;
    delay = this.distance / maxDistance * 1s;
    ber = 1e-10;
}


