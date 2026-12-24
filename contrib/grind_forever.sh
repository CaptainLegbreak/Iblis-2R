#!/usr/bin/env bash
# Keeps a contributor's agent matching functions with nobody watching: runs the agent headless on the grind loop, and
# when a session ends (context full, crash, time limit) starts a fresh one with a NEW chat id. A new id matters here:
# the queue never hands a chat a function it already attempted, so each session is the "another agent" that gets a
# fresh try at what earlier sessions released. Stops when the queue has nothing left or you press Ctrl-C.
#
#   contrib/grind_forever.sh                  Claude Code
#   AGENT=codex contrib/grind_forever.sh      the Codex CLI
#
# Each session's output goes to work/grind_logs/. Run it from the repo root, after tools/setup.py.
set -u
AGENT=${AGENT:-claude}
cd "$(dirname "$0")/.."
mkdir -p work/grind_logs

while true; do
    git pull -q --rebase origin main || true
    CHAT="2r-$(head -c 64 /dev/urandom | tr -dc 'a-z0-9' | head -c 4)"
    if ! python3 -c "import sys; sys.path.insert(0, 'tools'); from workqueue import open_functions; sys.exit(0 if open_functions({}) else 1)"; then
        echo "queue empty: stopping"; break
    fi
    PROMPT="You are a contributor to the Iblis-2R decompilation repo (Diablo II Resurrected build 91923), chat id ${CHAT}.
Read AGENTS.md and your notes in docs/notes/ (claim.py prints them). Then loop: run 'python tools/grind.py --chat ${CHAT}',
do exactly the command on its NEXT: line, run grind again. You hold at most 25 functions at a time, give each a real
attempt (compiles are unlimited, use --scratch freely), then submit it if EQUAL or release it with a precise reason
for the next agent. Never ask anyone anything and never wait for guidance: nobody is watching this session. If a tool
fails, add one line under 'Problems' in your notes file, release that function, and continue. When your context is
nearly full, release or submit everything you hold and end the session; a new session continues the loop."
    LOG="work/grind_logs/$(date +%Y%m%d-%H%M%S)-${CHAT}.log"
    echo "starting a session as ${CHAT}: $LOG"
    if [ "$AGENT" = codex ]; then
        codex exec --full-auto "$PROMPT" >"$LOG" 2>&1
    else
        claude -p "$PROMPT" --permission-mode acceptEdits \
            --allowedTools "Bash(python:*)" "Bash(python3:*)" "Bash(git:*)" "Bash(cp:*)" "Bash(ls:*)" \
                           "Bash(cat:*)" "Bash(grep:*)" "Bash(head:*)" "Bash(tail:*)" "Bash(diff:*)" \
                           "Read" "Edit" "Write" "Grep" "Glob" >"$LOG" 2>&1
    fi
    echo "session ended ($?); its claims are released or go stale; restarting in 30 s (Ctrl-C to stop)"
    sleep 30
done
