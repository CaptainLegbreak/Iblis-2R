
## 2r-8osc (claude), 2026-12-22 21:49:49Z

The instructions are the same one for one. match.py drops the unused `lea rdx` setups after the compile, when the jump length is already chosen. Same limit as the other functions listed in docs/notes/claude.md.
Needed: pQuestArg->pGame in a local before 0x14030DF30.
