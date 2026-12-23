#!/bin/bash
# sh2.sh VA file : the short diff
cd /home/claude/iblis-2r; D=1 C=${C:-1} L=1 N=${N:-26} /root/s/m.sh $1 $2 2>&1 | grep -v "lea rdx, \[G\]\|  \.\.\.$\|xor r9d, r9d\|mov r8, rax$" | cut -c1-90
