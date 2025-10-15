# Wireshark Capture & Analysis Guide

## Capturing traffic
- On Linux, you can use `tcpdump` to capture traffic:
  - `sudo tcpdump -i any -w capture.pcap`
  - Use `-s 0` to capture full packets.
- On Windows, use Wireshark's capture interface list.

## Useful Wireshark display filters
- `ip.addr == <IP>` — packets to/from IP
- `tcp.port == 80` or `udp.port == 1234`
- `http` — HTTP traffic
- `lte-rrc` / `lte-s1ap` — (note: these appear only if traces contain LTE protocol details)

## Basic analysis steps
1. Open the pcap file.
2. Use `Statistics -> Conversations` to find top talkers.
3. `Follow -> TCP Stream` or `Follow -> UDP Stream` to see session contents.
4. Export selected packets or entire flows as new pcaps.

## Automating analysis (see ../analysis/notebook_analysis.py)
- Use `scapy` or `pyshark` in Python to parse pcaps and extract metrics like throughput, packet loss, RTT.

