. /root/env.sh; cd /home/claude/iblis-2r; export TZ=UTC IBLIS_CHAT=2r-l16f
v=$1; f=$2; mkdir -p work/$v; [ -f work/$v/candidate.cpp ] && [ "$(readlink -f $f)" != "$(readlink -f work/$v/candidate.cpp)" ] && cp work/$v/candidate.cpp /tmp/keep_$v.cpp; [ "$(readlink -f $f)" = "$(readlink -f work/$v/candidate.cpp)" ] || cp $f work/$v/candidate.cpp
t match --scratch 0x$v 2>&1 | grep -v '^  *"\?ours' | tail -45
