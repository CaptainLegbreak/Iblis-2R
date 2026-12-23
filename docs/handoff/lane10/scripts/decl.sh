#!/bin/bash
# decl.sh ADDR...: most used declarations in the verified tree
. /home/claude/s/env.sh
for a in "$@"; do echo "-- $a $(ls -d queue/{matched,submitted,claimed,attempted}/$a 2>/dev/null|tr '\n' ' ')"; grep -rhE "^[a-zA-Z_].*0000$a.*[;{)]|0x0*$a$" queue/{matched,submitted}/*/candidate.cpp | grep -vE "^ *//" | sort | uniq -c | sort -rn | head -${N:-2} | cut -c1-220; done
