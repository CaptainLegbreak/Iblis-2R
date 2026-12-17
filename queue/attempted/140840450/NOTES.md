
## 2r-lanes0406-esk (esk), 2026-12-17 02:10:49

Original-image compatibility: mandatory runner against original dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; no game/flags/recovered pages.

201 B target, best201 B/6register-color bytes. Hash/key/find/lock prologue and all epilogues exact. Explicit node cursor loop with if(key==node->key),slot=&node->next,node=*slot fixes first208B pointer-to-pointer while source, including comparator operand order. Remaining native reloadslot node/value in RDX at+86..+10B and refcounterXADD[RDX+E38]; ours uses RCX in same six places. Tried actual Ref::Set, placement constructor, std::atomic<long>::fetch_add(relaxed), Ref copyctor wrapper embedded atNode10: all201 B/6diff, no improvement. One intermediate compile error from Node member ref rename immediatelyfixed; no result evidence from error. Restored minimal plain-ref/volatilelong/_InterlockedExchangeAdd source atrelease, equivalent to known6diff. No invented formal/padding or callee body.

Locked globalbucketdata1D0B5A8/count1D0B5A0; hash64onzeroextended32key with no initial xor (correct native). Pointer slot retains matching node or null, owner value10 published to output before conditionalXADD. Unused atomic result retains native XADD, not INC. Imports established names retained. Source identity game/framework unpinned; prefix labelled inferred. Fresh owner should seek actual lookup/accessor declaration to fix RDX lifetime, not repeat syntactic constructors.
