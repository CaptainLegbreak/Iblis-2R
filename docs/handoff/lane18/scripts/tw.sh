#!/bin/bash
# tw.sh solved open : what differs between two functions' code
c(){ sed 's/ |  /\n/g' <(bash /home/claude/scripts/k.sh $1|grep -v "^- ") | sed 's/^ *[0-9a-f]\{3\} //'; }
diff <(c $1) <(c $2) | wc -l; diff <(c $1) <(c $2) | head -${3:-60} | tr '\n' ';' | cut -c1-${4:-1200}; echo
