/*
 * Disclaimer:  Source code for the simulation is from GitHub repository: ns-3 examples/routing
 * Author:      Samuel Zápražný, Dec 2026
 */

#include "ns3/aodv-module.h"
#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/dsr-module.h"
#include "ns3/internet-module.h"
#include "ns3/mobility-module.h"
#include "ns3/network-module.h"
#include "ns3/wifi-module.h"

#include <iomanip>
#include <iostream>
#include <set>
#include <string>

using namespace ns3;

namespace
{

struct Measurements
{
    uint32_t tx{0};
    uint32_t rx{0};
    double delayMs{0.0};
    std::set<uint32_t> received;
};

void Receive(Measurements* result, Ptr<Socket> socket)
{
    while (Ptr<Packet> packet = socket->Recv())
    {

        if (packet->GetSize() < 12)
        {
            continue;
        }

        SeqTsHeader header;
        packet->RemoveHeader(header);

        if (result->received.insert(header.GetSeq()).second)
        {
            ++result->rx;
            result->delayMs += (Simulator::Now() - header.GetTs()).GetMilliSeconds();
        }

    }
}

void Send(Ptr<Socket> socket, Ipv4Address destination, uint32_t sequence, Measurements* result)
{
    Ptr<Packet> packet = Create<Packet>(116);
    SeqTsHeader header;

    header.SetSeq(sequence);
    packet->AddHeader(header); // 128-byte UDP payload, timestamped at the source

    ++result->tx;
    socket->SendTo(packet, 0, InetSocketAddress(destination, 9000));
}

} // namespace


int main(int argc, char* argv[])
{
    std::string protocol = "AODV";
    uint32_t nodes = 20;
    uint32_t seed = 7;

    // CMD argument parser
    CommandLine cmd(__FILE__);

    cmd.AddValue("protocol", "AODV or DSR", protocol);
    cmd.AddValue("nodes", "20 or 60 vehicles", nodes);
    cmd.AddValue("seed", "Positive ns-3 random seed", seed);

    cmd.Parse(argc, argv);
    if ((protocol != "AODV" && protocol != "DSR") || (nodes != 20 && nodes != 60) || seed == 0)
    {
        std::cerr << "Expected --protocol=AODV|DSR --nodes=20|60 --seed=<positive integer>\n";
        return 2;
    }

    RngSeedManager::SetSeed(seed);
    RngSeedManager::SetRun(1);

    NodeContainer vehicles;
    vehicles.Create(nodes);

    WifiHelper wifi;
    wifi.SetStandard(WIFI_STANDARD_80211b);
    wifi.SetRemoteStationManager("ns3::ConstantRateWifiManager",
                                 "DataMode", StringValue("DsssRate11Mbps"),
                                 "ControlMode", StringValue("DsssRate11Mbps"));

    YansWifiChannelHelper channel;
    channel.SetPropagationDelay("ns3::ConstantSpeedPropagationDelayModel");
    channel.AddPropagationLoss("ns3::FriisPropagationLossModel");

    YansWifiPhyHelper phy;
    phy.SetChannel(channel.Create());
    phy.Set("TxPowerStart", DoubleValue(7.5));
    phy.Set("TxPowerEnd", DoubleValue(7.5));

    WifiMacHelper mac;
    mac.SetType("ns3::AdhocWifiMac");

    NetDeviceContainer devices = wifi.Install(phy, mac, vehicles);

    MobilityHelper mobility;
    mobility.SetMobilityModel("ns3::ConstantVelocityMobilityModel");
    mobility.Install(vehicles);

    // Nastavenie počiatočných pozícií a rýchlostí vozidiel
    // Nastavenie virtuálnych ciest 75 m od seba

    vehicles.Get(0)->GetObject<MobilityModel>()->SetPosition(Vector(0, 0, 0));
    vehicles.Get(1)->GetObject<MobilityModel>()->SetPosition(Vector(400, 0, 0));

    const uint32_t columns = (nodes - 2 + 3) / 4;
    for (uint32_t i = 2; i < nodes; ++i)
    {
        const uint32_t index = i - 2;
        auto model = vehicles.Get(i)->GetObject<ConstantVelocityMobilityModel>();
        model->SetPosition(Vector(20.0 + 360.0 * (index / 4) / (columns - 1),
                                  75.0 * (index % 4), 0));
        model->SetVelocity(Vector((index / 4) % 2 == 0 ? 3.0 : -3.0, 0, 0));
    }

    InternetStackHelper internet;
    if (protocol == "AODV")
    {
        AodvHelper aodv;
        internet.SetRoutingHelper(aodv);
        internet.Install(vehicles);
    }
    else
    {
        internet.Install(vehicles);
        DsrHelper dsr;
        DsrMainHelper dsrMain;
        dsrMain.Install(dsr, vehicles);
    }

    Ipv4AddressHelper addresses;
    addresses.SetBase("10.1.1.0", "255.255.255.0");
    Ipv4InterfaceContainer interfaces = addresses.Assign(devices);

    Measurements result;
    Ptr<Socket> receiver = Socket::CreateSocket(vehicles.Get(1), UdpSocketFactory::GetTypeId());

    receiver->Bind(InetSocketAddress(Ipv4Address::GetAny(), 9000));
    receiver->SetRecvCallback(MakeBoundCallback(&Receive, &result));

    Ptr<Socket> sender = Socket::CreateSocket(vehicles.Get(0), UdpSocketFactory::GetTypeId());
    sender->Bind();

    for (uint32_t sequence = 0; sequence < 20; ++sequence)
    {
        Simulator::Schedule(Seconds(10.0 + sequence), &Send, sender,
                            interfaces.GetAddress(1), sequence, &result);
    }

    Simulator::Stop(Seconds(35));
    Simulator::Run();

    // Výpis výsledkov simulácie v jednoduchom formáte CSV
    std::cout << protocol << ',' << nodes << ',' << seed << ',' << result.tx << ',' << result.rx
              << ',' << std::fixed << std::setprecision(6)
              << (static_cast<double>(result.rx) / result.tx) << ',';

    if (result.rx == 0)
    {
        std::cout << "NA";
    }
    else
    {
        std::cout << result.delayMs / result.rx;
    }
    std::cout << '\n';

    // Final cleanup
    Simulator::Destroy();
    return 0;
}
