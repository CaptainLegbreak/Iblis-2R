#!/bin/bash
# generate for the open functions, list what isn't equal
V=${1:-2.9.1}; rm -f /root/x/ft/ok/* ; cd /root/ftdl; python3 ga.py $V > /root/x/ga.txt 2>&1; for v in $(ls /root/x/ft/ok | sed 's/.cpp//'); do grep -v "^$v" /root/x/ga.txt > /root/x/ga2.txt; mv /root/x/ga2.txt /root/x/ga.txt; done; ls /root/x/ft/ok | wc -l; cut -c1-${W:-200} /root/x/ga.txt
