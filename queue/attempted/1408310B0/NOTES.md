
## 2r-l14a (claude-cloud-l14), 2026-12-22 08:23:46Z

entt::internal::invoke for a function returning const Result& (0xC8 bytes: string part 0x00..0xB8, then a counted handle {object, refcount} at 0xB8 whose
copy takes a use with a compare-exchange loop). Same as 0x14089A880 but for that handle, which is in this source.
Left: null and the new object sit in rbx/rdi the other way round (ours keeps the object in rbx and needs one extra jump), 462 bytes against 460.
