
## 2r-lanes0709-esk (esk), 2026-12-17 01:43:49

Three compiler probes: ordinary then forceinline packet Send helper, then unused frame-address intrinsic (inert, removed). Body packet construction, branch merge and dispatch exact in shape;213vs220 because compiler pushes RBX rather than native incoming-home save, frame58/packet offsets-28 vsnative50/-20. Native and ours both retain RBP naturally because disjoint packet sizes/lifetimes. No synthetic save/stack padding introduced.
