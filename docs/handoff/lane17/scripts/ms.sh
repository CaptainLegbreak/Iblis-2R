#!/bin/bash
# ms.sh DIR VA... : scratch-match DIR/VA.cpp for each, three at a time
d=$1; shift; echo "$@" | tr ' ' '\n' | xargs -P3 -I{} sh -c 'mkdir -p /home/claude/iblis-2r/work/{}; r=$(timeout 50 bash /home/user/s/m.sh {} '$d'/{}.cpp 6 2>&1 | grep -v "^ *bodies" | head -4 | cut -c1-330 | tr "\n" "|"); echo "{} $r"' | tr '\\' '/'
