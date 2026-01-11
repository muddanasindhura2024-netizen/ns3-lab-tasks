#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/csma-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main(int argc, char *argv[]) {
    uint32_t type = 1;
    CommandLine cmd;
    cmd.AddValue("type", "1:Bus, 2:Star, 3:Ring, 4:Mesh, 5:Tree", type);
    cmd.Parse(argc, argv);

    NodeContainer nodes;
    std::string fileName;

    if (type == 1) { // BUS (20 nodes)
        nodes.Create(20);
        CsmaHelper csma;
        csma.Install(nodes);
        fileName = "bus.xml";
    } else if (type == 2) { // STAR (21 nodes)
        nodes.Create(21);
        PointToPointHelper p2p;
        for (uint32_t i = 1; i < 21; ++i) p2p.Install(nodes.Get(0), nodes.Get(i));
        fileName = "star.xml";
    } else if (type == 3) { // RING (25 nodes)
        nodes.Create(25);
        PointToPointHelper p2p;
        for (uint32_t i = 0; i < 25; ++i) p2p.Install(nodes.Get(i), nodes.Get((i + 1) % 25));
        fileName = "ring.xml";
    } else if (type == 4) { // MESH (15 nodes)
        nodes.Create(15);
        PointToPointHelper p2p;
        for (uint32_t i = 0; i < 15; ++i)
            for (uint32_t j = i + 1; j < 15; ++j) p2p.Install(nodes.Get(i), nodes.Get(j));
        fileName = "mesh.xml";
    } else { // TREE (21 nodes)
        nodes.Create(21);
        PointToPointHelper p2p;
        for (int i = 1; i <= 4; i++) p2p.Install(nodes.Get(0), nodes.Get(i));
        int child = 5;
        for (int p = 1; p <= 4; p++)
            for (int c = 0; c < 4; c++) p2p.Install(nodes.Get(p), nodes.Get(child++));
        fileName = "tree.xml";
    }

    MobilityHelper mobility;
    mobility.SetPositionAllocator("ns3::GridPositionAllocator", "GridWidth", UintegerValue(5), "DeltaX", DoubleValue(20), "DeltaY", DoubleValue(20));
    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    mobility.Install(nodes);

    AnimationInterface anim(fileName);
    Simulator::Run();
    Simulator::Destroy();
    return 0;
}
