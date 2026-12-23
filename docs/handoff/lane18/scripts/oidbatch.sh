#!/bin/bash
# For each VA: brief; if it is the 2-string OID shape, generate, match, submit. Prints status per VA.
cd /home/claude/iblis-2r
for VA in "$@"; do
  v=$(echo ${VA#0x} | sed 's/^0*//'); full=$(printf '%016X' 0x$v)
  python3 tools/brief.py 0x$full >/dev/null 2>&1
  b=work/$v/BRIEF.md
  mapfile -t S < <(grep -oP '; string "\K[^"]*' $b)
  nc=$(grep -c 'call 0x1407c3660' $b); ninsn=$(sed -n '/## Disassembly/,/## References/p' $b | grep -c '^0000')
  if [ ${#S[@]} -eq 2 ] && [ $nc -eq 2 ] && [ $ninsn -eq 20 ]; then
    /home/claude/scripts/mkoid.sh $full "${S[0]}" "${S[1]}" > work/$v/candidate.cpp
    r=$(python3 tools/match.py 0x$full 2>&1 | grep -E "^EQUAL|^DIFF|^INCONSISTENT" | head -1)
    if [ "$r" = "EQUAL" ]; then python3 tools/submit.py 0x$full >/dev/null 2>&1 && echo "$full SUBMITTED ${S[1]}"; else echo "$full $r"; fi
  else echo "$full OTHER strings=${#S[@]} calls=$nc insns=$ninsn"; fi
done
