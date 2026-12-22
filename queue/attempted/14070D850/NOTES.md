
## 2r-m14k (claude), 2026-12-22 19:28:11Z

# 0x14070D850 notes (2r-m14k)

Three lookups ("yawMotion", "pitchMotion", "rollMotion") over the member table, each a float in degrees turned into
radians. candidate.cpp equals the original but for ten instructions in the first lookup's end test: the original keeps
`*ppObject` in r9 and builds the end of the members in rdx, ours uses rdx and rcx. About 25 forms tried: iterator by
value and by reference, `!(a == end)`, the slot as a parameter (as in 0x1407C8C20), helper functions returning the
iterator or a pointer, the object as a reference, a one-member struct, and automut at two changes. None moves it.
