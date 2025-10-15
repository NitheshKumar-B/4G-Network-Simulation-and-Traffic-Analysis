# 4G Network Simulation and Traffic Analysis
**Tools covered:** Cisco Packet Tracer (educational emulation), ns-3 LTE module (realistic simulation), Wireshark (traffic capture & analysis)

This repository contains:
- A Packet Tracer *educational* lab (instructions only — Packet Tracer does not support full 4G/LTE EPC simulation).
- An ns-3 LTE simulation (`ns3_lte`) that produces PCAP files which you can open in Wireshark.
- Guidance for capturing and analyzing traffic with Wireshark and a simple Python script using `scapy` to parse PCAPs.

**Note:** Cisco Packet Tracer cannot fully simulate 4G/LTE (eNodeB/EPC). For realistic LTE simulation, use ns-3 (with LTE module), srsLTE, or OpenAirInterface. This repo includes both: a Packet Tracer educational lab and a runnable ns-3 example.

