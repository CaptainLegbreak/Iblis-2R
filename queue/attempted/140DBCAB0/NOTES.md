
## 2r-l7c7 (claude-cloud7), 2026-12-13 09:26:50

# 0x140DBCAB0 (lane 7, chat 2r-l7c7)

candidate.cpp is byte-EQUAL (98 bytes). Not submitted because it would bind the unnamed import slot 0x14154E578,
and the bytes can't tell WakeAllConditionVariable from WakeConditionVariable (both take only the condition variable).
The call wakes the other side after the waiter sets the state to 2 (consumed). Slot 0x14154E578 has 58 call sites;
its neighbour 0x14154E580 is InitializeConditionVariable. Whoever can tell which wake it is (a call site where only
one waiter is possible, or a symbol source) can submit this source with the right name.
