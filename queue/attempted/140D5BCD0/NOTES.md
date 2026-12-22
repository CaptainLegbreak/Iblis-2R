
## 2r-8hy5 (claude), 2026-12-22 11:17:37Z

# 140D5BCD0 (2r-8hy5)
Player::GetProgress(const VoiceRef&, float* pOut) -> bool: ref p null or expired (p+8 counter null or its +8 == 0) -> false;
sound = p->+0x20->+0x10, channel = p->+0x10, both must be set. If !this->vtable[0x1B0/8]() (playing?): *pOut = channel+0x18, true.
Else float position (sub_140D7FAF0(channel->[0], &pos) must return 0), sound open state +0x1C0 must be 0 or 7,
sound->vtable[10](&len, 0, 0, 0) must return 0; ratio = pos / len (floats, no conversion) stored to channel+0x18 and *pOut.
best.cpp 266 vs 279. Left: the original keeps the expired test's bool in cl (this moved to r9), re-reads p from the ref after the
test, copies the cached ratio with movss (ours with eax), and inits len before pos. A validity helper, float local and init
order did not move the first two.
