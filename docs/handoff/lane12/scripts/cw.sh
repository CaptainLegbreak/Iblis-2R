# claim old drafts by address and load the improved draft
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l12x TZ=UTC; unset TMPDIR
timeout 100 python3 tools/claim.py --chat 2r-l12x --va $(for v in "$@"; do echo 0x$v; done) 2>&1 | grep "0x\|claimed\|refus\|hold" | cut -c1-160
for v in "$@"; do python3 tools/brief.py 0x$v >/dev/null 2>&1; [ -f work/$v/BRIEF.md ] || continue; if [ -f /root/x/nm/win_$v.cpp ]; then cp /root/x/nm/win_$v.cpp work/$v/candidate.cpp; else cp queue/attempted/$v/best.cpp work/$v/candidate.cpp; fi; done
