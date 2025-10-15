# Simple PCAP analysis script using scapy
# Usage: python notebook_analysis.py capture.pcap
import sys
from scapy.all import rdpcap, IP, TCP, UDP
from collections import defaultdict

def analyze(pcapfile):
    pkts = rdpcap(pcapfile)
    stats = defaultdict(int)
    ips = defaultdict(int)
    bytes_per_ip = defaultdict(int)

    for p in pkts:
        stats['total_packets'] += 1
        if IP in p:
            src = p[IP].src
            dst = p[IP].dst
            ips[src] += 1
            ips[dst] += 0
            bytes_per_ip[src] += len(p)
            if TCP in p:
                stats['tcp_packets'] += 1
            elif UDP in p:
                stats['udp_packets'] += 1

    print(f"Total packets: {stats['total_packets']}")
    print(f"TCP packets: {stats.get('tcp_packets',0)}")
    print(f"UDP packets: {stats.get('udp_packets',0)}")
    print("Top IPs by packet count:")
    for ip, cnt in sorted(ips.items(), key=lambda x: -x[1])[:10]:
        print(ip, cnt)
    print("Top IPs by bytes:")
    for ip, b in sorted(bytes_per_ip.items(), key=lambda x: -x[1])[:10]:
        print(ip, b)

if __name__ == '__main__':
    if len(sys.argv) < 2:
        print('Usage: python notebook_analysis.py capture.pcap')
    else:
        analyze(sys.argv[1])
