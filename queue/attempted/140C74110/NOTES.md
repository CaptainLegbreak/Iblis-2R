
## 2r-mkh0 (esk), 2026-12-16 19:14:47

Compatibility: documented original image through guarded runner;105 recovered pages excluded.

156/155B. Owner flags60=false/48=true, allocates56B align16, nullable construction of type6/vtable17320E0 node with zero fields10/18/20/28/30, replaces40 then deletes old virtual slot0 flags1. Target shares ECX zero across successful node initialization and null pointer result: XOR ECX,ECX before pointer test; vtable address inRDX, null branch MOV RAX,RCX. Ours duplicates XOR ECX on two branches and loads vtable intoRCX, so +1B net.7 compiles: nullable placement ternary156B; explicit if153B with new pointer inRDX; genuine noexcept global operatornew156B; real base header ctor156B; split body zeroing/all-body156B; type6 constructor parameter156B. Other virtual allocation, owner replacement/tail deletion and layout correct. Need actual node/owning-pointer construction helper rather than more flat ctor spellings. Retained direct nullable placement baseline.
