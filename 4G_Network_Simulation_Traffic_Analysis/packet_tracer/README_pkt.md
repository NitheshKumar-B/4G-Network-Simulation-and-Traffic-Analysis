# Packet Tracer — Educational 4G-like Emulation (instructions)

**Important:** Cisco Packet Tracer does not implement LTE/eNodeB/EPC. The following lab *emulates* user equipment, core network routing, and internet access using routers, switches and traffic generators so you can create and capture mobile-like traffic with Wireshark.

## Topology (conceptual)
- Several "UE" PCs (simulate mobile devices) connected to Access Router (representing eNodeB).
- Access Router connects to Core Router -> NAT -> Internet (web server).
- Traffic generator (iperf or HTTP clients) on UEs to generate traffic.
- Capture points: on Access Router interfaces and on the Core Router.

## Steps
1. Open Packet Tracer and create:
   - 3 Generic PCs (PC-UE1, PC-UE2, PC-UE3).
   - One Router (Access-Router) connected to a Switch with the PCs.
   - One Core Router connected to Access-Router; Core Router connects to a Cloud/Server hosting a simple HTTP server.
2. Configure IP addressing (use private IPv4 ranges).
3. On each PC, start traffic using the built-in `HTTP` and `Traffic Generator` apps.
4. Export packet captures:
   - Packet Tracer supports "Simulation Mode" where you can capture PDUs. Use the Event List -> right-click PDU -> "Save PDU as Packet Trace" to export. These exported PDUs can be opened in Wireshark (limited fidelity).
   - Alternatively, run the same topology in GNS3/VirtualBox with real OS images to get full PCAPs.

## What you learn
- How mobile UEs generate traffic and how traffic traverses access/core routers.
- Basic packet capture, filtering in Wireshark (filter by IP, TCP/UDP ports).
- Limitations of Packet Tracer for mobile network protocols.

