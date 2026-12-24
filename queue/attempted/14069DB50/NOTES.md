
## 2r-m14k (claude), 2026-12-22 19:28:11Z

# 0x14069DB50 notes (2r-m14k)

Three lookups ("yawMotion", "pitchMotion", "rollMotion") over the member table, each a float in degrees turned into
radians. candidate.cpp equals the original but for ten instructions in the first lookup's end test: the original keeps
`*ppObject` in r9 and builds the end of the members in rdx, ours uses rdx and rcx. About 25 forms tried: iterator by
value and by reference, `!(a == end)`, the slot as a parameter (as in 0x140757EE0), helper functions returning the
iterator or a pointer, the object as a reference, a one-member struct, and automut at two changes. None moves it.

## 2r-cx7a (claude), 2026-12-24 05:25:59Z

still the first look-up's end test (32 bytes): the original keeps *ppObject in r9 (and reuses it for the next look-up's call when the member is missing), reads the member pointer into rcx early and builds members + size in rdx. Tried on top of the 25 forms before: RapidJSON's own iterators with and without safebuffers (36 combinations), the forms that solved 0x14027CB10, 0x140593E60 and 0x14090B8E0, 64 combinations of pointer, object and comparison forms, 202 s of random search. A reference to the returned slot gives r9 but another order.
