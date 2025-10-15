# ns-3 LTE Simulation

This folder contains `lte_simulation.cc`, a simple ns-3 LTE example that sets up:
- 1 eNodeB
- 2 UEs
- 1 remote host (internet)
It produces pcap (and pcap-ng) files that can be opened in Wireshark.

## Requirements
- ns-3 (version 3.35 or newer recommended) with LTE module enabled.
- Build ns-3 with `./waf configure --enable-examples --enable-tests` then `./waf build`.

## Running
1. Copy `lte_simulation.cc` to `<ns3-root>/scratch/`.
2. From ns-3 root: `./waf --run "scratch/lte_simulation --simTime=10.0"`
3. Look for pcap files in the ns-3 build directory (e.g. `build/pgw-remote-0-0.pcap` and `build/lte-*.pcapng`).

## Opening in Wireshark
- Open the generated `.pcap` or `.pcapng` files in Wireshark.
- Use display filters (e.g., `ip.addr==1.0.0.2` or `udp.port==1234`) to inspect traffic between UEs and remote host.
- Save interesting flows for later analysis.

