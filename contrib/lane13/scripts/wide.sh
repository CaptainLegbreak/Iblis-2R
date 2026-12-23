#!/bin/bash
# wide.sh VA file : match.py with the wide stack room
cd /home/claude/iblis-2r; python3 /mnt/project-files/d2r/lane13/stackroom/room_wide.py 0x$1 --scratch --src work/$1/$2.cpp 2>&1 | grep -v "bodies not\|scratch: not"
