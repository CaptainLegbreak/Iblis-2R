#!/bin/bash
# lbgo.sh LIST : harvest work/VA/ok.cpp of every listed function that is still open, 7 at a time
cd /home/claude/iblis-2r; L=(); for v in $(sort -u $1); do ls -d queue/{matched,submitted}/$v >/dev/null 2>&1 && continue; [ -d queue/submitted/$v -o -d queue/matched/$v -o -f queue/claimed/$v.json ] || L+=($v); done
echo "${#L[@]} open"; i=0; while [ $i -lt ${#L[@]} ]; do /root/s/cyc.sh ok ${L[@]:$i:7} | grep -v "^  0x\|^claimed"; i=$((i+7)); done
