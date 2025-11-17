package ned_defs;

import inet.node.inet.StandardHost;
import inet.visualizer.canvas.integrated.IntegratedCanvasVisualizer;

network WifiCellD
{
    parameters:
        int numHosts = 10;
        @display("bgb=400,400");
    submodules:
        host[numHosts]: StandardHost {
            @display("i=misc/smartphone");
        }
        visualizer: IntegratedCanvasVisualizer {
            @display("p=50,50");
        }
}