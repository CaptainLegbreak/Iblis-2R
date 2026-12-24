
## 2r-l31k (claude), 2026-12-24 02:48:01Z

0x140177040 is std::vector<entt::meta_any>::_Resize_reallocate<std::_Value_init_tag> (resize's slow path; caller
0x140174EA0). candidate.cpp is the library's own body by explicit instantiation (`template void std::vector<entt::meta_any>
::_Resize_reallocate<std::_Value_init_tag>(...)`, the game's allocator specialised as in 0x1404C0110, _Xlength and
_Destroy_range declared at 0x140177220 / 0x1401743D0): 487 vs 473 bytes, 19 instruction diffs. What is left:
1. Our _Destroy_range calls pass the allocator in r8 (`mov r8, rsi`, three sites); the original never sets r8, so
   0x1401743D0 argument 2 would need an ltcg entry (its recorded definition has two parameters).
2. The original spills r8 (the dropped tag) to [rsp+18h] in the prologue; ours doesn't.
3. The repo's meta_any() leaves storage+8 (offset 0x10) unwritten, the original stores it in the fill loop (as
   0x140174EA0's hand-written Construct does), and the move loop's swaps come out in another order.
A hand-written version (/tmp style, structs as in 0x140174EA0) was further off (41 diffs).
