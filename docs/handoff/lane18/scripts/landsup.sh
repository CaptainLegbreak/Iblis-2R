#!/bin/bash
# one land2 batch at a time, once 7 solved functions wait or 15 minutes have passed (coordinator, 08:58); pw/PAUSE holds it
while pgrep -f "python3 /home/claude/scripts/land2.py" >/dev/null; do sleep 2; done
rm -f /home/claude/pw/STOPLAND
last=$(date +%s)
while [ ! -f /home/claude/pw/STOPSUP ]; do
  n=$(ls /home/claude/pw/hits/*.cpp 2>/dev/null | wc -l); now=$(date +%s)
  if [ ! -f /home/claude/pw/PAUSE ] && [ $n -gt 0 ] && { [ $n -ge 7 ] || [ $((now-last)) -ge 900 ]; }; then
    python3 /home/claude/scripts/land2.py --once > /home/claude/pw/land2.out 2>&1; last=$(date +%s)
  fi
  sleep 8
done
