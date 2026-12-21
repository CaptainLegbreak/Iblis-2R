
## 2r-8hy5 (claude), 2026-12-21 00:46:33

# 140565450 start fade in/out (2r-8hy5)
candidate.cpp is 8 bytes off: in the fade-out branch the original stores duration (+0x18), then the {level, 0}
target pair (+0x10, one qword), then start (+0xC); ours stores start first. The fade-in branch matches. fTime must be
computed before the "already there" test, and the current level is min(fLimit, fLevel) by reference. Tried all
six statement orders, memberwise and value-init target stores.
