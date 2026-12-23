#!/bin/bash
# lb.sh VA... : lite ByteSize drafts, scratch match in several modes
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l13k; unset TMPDIR
if [ $# -gt 1 ]; then printf '%s\n' "$@" | xargs -P4 -n1 /root/s/lb.sh; exit; fi
v=$1; best=""
i=0; for o in "" "--force" "--noreload" "--nolocal" "--force --nolocal" "--helpers"; do i=$((i+1))
 r=$(timeout 20 python3 /root/s/pblbs.py $v $o 2>&1 | tail -1 | cut -c1-200); [ -f work/$v/pbdecode_draft.cpp ] || { echo "$v $r"; exit; }
 mv work/$v/pbdecode_draft.cpp work/$v/lb$i.cpp; x=$(/root/s/m.sh $v lb$i | head -2 | tr '\n' ' ' | cut -c1-190)
 case "$x" in *EQUAL*|*INCONS*) cp work/$v/lb$i.cpp work/$v/ok.cpp; echo "$x [$o]"; exit;; esac; best="$best
   $x [$o]"
done; echo "$v MISS$best"
