#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/csma-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main(int argc, char *argv[]) {
    NodeContainer nodes;
    nodes.Create(30);

    // 1. BUS BACKBONE (Nodes 0-4)
    NodeContainer busNodes;
    for (int i = 0; i <= 4; ++i) busNodes.Add(nodes.Get(i));
    CsmaHelper csma;
    csma.SetChannelAttribute("DataRate", StringValue("100Mbps"));
    csma.SetChannelAttribute("Delay", TimeValue(NanoSeconds(6560)));
    csma.Install(busNodes);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute("DataRate", StringValue("10Mbps"));
    p2p.SetChannelAttribute("Delay", StringValue("2ms"));

    // 2. STAR (Nodes 5-10) - Hub at Node 5, connected to Bus Node 1
    p2p.Install(nodes.Get(1), nodes.Get(5));
    for (int i = 6; i <= 10; ++i) p2p.Install(nodes.Get(5), nodes.Get(i));

    // 3. RING (Nodes 11-16) - Connected to Bus Node 2
    p2p.Install(nodes.Get(2), nodes.Get(11));
    for (int i = 11; i <= 16; ++i) 
        p2p.Install(nodes.Get(i), nodes.Get(11 + (i - 11 + 1) % 6));

    // 4. MESH (Nodes 17-22) - Connected to Bus Node 3
    p2p.Install(nodes.Get(3), nodes.Get(17));
    for (int i = 17; i <= 22; ++i)
        for (int j = i + 1; j <= 22; ++j) p2p.Install(nodes.Get(i), nodes.Get(j));

    // 5. TREE (Nodes 23-29) - Root at Node 23, connected to Bus Node 4
    p2p.Install(nodes.Get(4), nodes.Get(23));
    p2p.Install(nodes.Get(23), nodes.Get(24)); // Level 1
    p2p.Install(nodes.Get(23), nodes.Get(25)); // Level 1
    p2p.Install(nodes.Get(24), nodes.Get(26)); // Level 2
    p2p.Install(nodes.Get(24), nodes.Get(27)); // Level 2
    p2p.Install(nodes.Get(25), nodes.Get(28)); // Level 2
    p2p.Install(nodes.Get(25), nodes.Get(29)); // Level 2

    // MOBILITY (Visual Layout)
    MobilityHelper mobility;
    mobility.SetPositionAllocator("ns3::GridPositionAllocator",
                                  "MinX", DoubleValue(0.0), "MinY", DoubleValue(0.0),
                                  "DeltaX", DoubleValue(25.0), "DeltaY", DoubleValue(25.0),
                                  "GridWidth", UintegerValue(6),
                                  "LayoutType", StringValue("RowFirst"));
    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    mobility.Install(nodes);

    // ANIMATION
    AnimationInterface anim("hybrid_topology.xml");
    anim.UpdateNodeDescription(0, "Backbone-Start");
    anim.UpdateNodeColor(nodes.Get(5), 255, 0, 0);   // Star Hub: Red
    anim.UpdateNodeColor(nodes.Get(23), 0, 255, 0);  // Tree Root: Green

    Simulator::Run();
    Simulator::Destroy();
    return 0;
}
