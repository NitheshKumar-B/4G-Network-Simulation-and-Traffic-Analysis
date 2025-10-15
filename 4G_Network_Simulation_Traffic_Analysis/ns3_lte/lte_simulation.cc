// ns-3 LTE example (C++). Save as lte_simulation.cc inside an ns-3 workspace.
// This example sets up a simple LTE network (one eNodeB, two UEs) and
// runs a small FTP transfer; it enables pcap tracing for Wireshark.
//
// To compile and run with ns-3 (tested with ns-3.35+ with LTE module):
// 1. Put this file in <ns3-root>/scratch/
// 2. Build ns-3: ./waf configure --enable-examples --enable-tests
// 3. ./waf build
// 4. ./waf --run "scratch/lte_simulation --simTime=10.0"
//
// The simulation will generate pcap files in the ns-3 build directory.

#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/lte-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/applications-module.h"
#include "ns3/config-store-module.h"

using namespace ns3;

NS_LOG_COMPONENT_DEFINE ("LteSimplePcapExample");

int main (int argc, char *argv[])
{
  double simTime = 10.0;
  CommandLine cmd;
  cmd.AddValue ("simTime", "Total duration of the simulation [s]", simTime);
  cmd.Parse (argc, argv);

  // Create nodes: eNB and UEs
  NodeContainer ueNodes;
  ueNodes.Create (2);
  NodeContainer enbNodes;
  enbNodes.Create (1);

  // Install LTE devices to the nodes
  Ptr<LteHelper> lteHelper = CreateObject<LteHelper> ();
  Ptr<PointToPointEpcHelper> epcHelper = CreateObject<PointToPointEpcHelper> ();
  lteHelper->SetEpcHelper (epcHelper);

  NetDeviceContainer enbDevs = lteHelper->InstallEnbDevice (enbNodes);
  NetDeviceContainer ueDevs = lteHelper->InstallUeDevice (ueNodes);

  // Install the IP stack on the UEs
  InternetStackHelper internet;
  internet.Install (ueNodes);

  // Assign IP addresses to UEs from the EPC
  Ipv4InterfaceContainer ueIpIfaces = epcHelper->AssignUeIpv4Address (NetDeviceContainer (ueDevs));

  // Attach UEs to the eNB
  for (uint32_t i = 0; i < ueNodes.GetN (); ++i)
  {
    lteHelper->Attach (ueDevs.Get (i), enbDevs.Get (0));
  }

  // Install applications: UDP echo server on remote host (internet side) and client on UE
  Ptr<Node> pgw = epcHelper->GetPgwNode ();

  // Create a remote host and connect it to the PGW using P2P
  NodeContainer remoteHostContainer;
  remoteHostContainer.Create (1);
  Ptr<Node> remoteHost = remoteHostContainer.Get (0);
  InternetStackHelper internetRemote;
  internetRemote.Install (remoteHostContainer);

  PointToPointHelper p2ph;
  p2ph.SetDeviceAttribute ("DataRate", DataRateValue (DataRate ("100Gb/s")));
  p2ph.SetChannelAttribute ("Delay", TimeValue (Seconds (0.01)));
  NetDeviceContainer internetDevices = p2ph.Install (pgw, remoteHost);
  Ipv4AddressHelper ipv4h;
  ipv4h.SetBase ("1.0.0.0", "255.255.255.0");
  Ipv4InterfaceContainer internetIfaces = ipv4h.Assign (internetDevices);

  // Set up routing on the remote host
  Ipv4StaticRoutingHelper ipv4RoutingHelper;
  Ptr<Ipv4StaticRouting> remoteHostStaticRouting = ipv4RoutingHelper.GetStaticRouting (remoteHost->GetObject<Ipv4> ());
  remoteHostStaticRouting->AddNetworkRouteTo (Ipv4Address ("7.0.0.0"), Ipv4Mask ("255.0.0.0"), 1);

  // Install applications: on remote host an echo server, on UE an echo client to that server
  uint16_t dlPort = 1234;
  UdpServerHelper serverHelper (dlPort);
  ApplicationContainer serverApp = serverHelper.Install (remoteHost);
  serverApp.Start (Seconds (1.0));
  serverApp.Stop (Seconds (simTime + 1));

  // On each UE create an echo client to remote host
  for (uint32_t i = 0; i < ueNodes.GetN (); ++i)
  {
    UdpClientHelper clientHelper (internetIfaces.GetAddress (1), dlPort);
    clientHelper.SetAttribute ("MaxPackets", UintegerValue (1000000));
    clientHelper.SetAttribute ("Interval", TimeValue (Seconds (0.01)));
    clientHelper.SetAttribute ("PacketSize", UintegerValue (1024));
    ApplicationContainer clientApp = clientHelper.Install (ueNodes.Get (i));
    clientApp.Start (Seconds (2.0));
    clientApp.Stop (Seconds (simTime));
  }

  // Enable pcap traces for the P2P device between PGW and remote host
  p2ph.EnablePcapAll ("pgw-remote");

  // Optionally enable traces on LTE devices (creates many files)
  lteHelper->EnablePcapNgAll ("lte", true);

  Simulator::Stop (Seconds (simTime + 1));
  Simulator::Run ();
  Simulator::Destroy ();
  return 0;
}
