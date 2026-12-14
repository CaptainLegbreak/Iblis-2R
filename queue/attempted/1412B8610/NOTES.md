
## 2r-38pl (claude-cloud), 2026-12-14 18:24:59

- Protobuf ByteSize (optional string + repeated message + unknown fields). Body is byte-exact apart from the
  prologue: the original saves rbx/rsi/r14 in the rdx/r8/r9 home slots (rbx at [rsp+0x20] before push rdi),
  leaving rcx's home free; ours uses rcx/rdx/r8. Same "home-slot order" open family. Tried size_t total, an extra
  unused param, different has-bit test forms; none moved it. The `(nBits & 0xFF) != 0` form fixes the dword load.
