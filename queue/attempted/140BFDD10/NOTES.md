
## 2r-8hpw (claude), 2026-12-19 20:46:15

# 0x140BFDD10: send a protobuf message by type name

What it does: `this->Send(package, name, bytes, size)` (vtable slot 4) where package/name come from splitting
`msg.GetTypeName()` (MessageLite slot 1, returns the 0x28-byte allocator string String_1400357E0) at its last '.',
and the bytes come from an inlined `SerializeAsString()` (AppendToString is protobuf runtime 0x140A04420; on
failure the string is cleared). Package is `npos ? String("") : name.substr(0, dot)`, name is
`npos ? name : name.substr(dot + 1)`; both are copied out of the conditional temporaries (C++14 copy, via
0x14005CDB0), and the temporaries are destroyed through flag bits 1/2 and 4/8 in esi/edi.

The candidate in best.cpp reproduces all of that logic, including the standard rfind shape (min(npos,size), then
min(size-1)). What still differs is optimiser layout, not logic:
- the original is laid out like size-optimised (cold/PGO) code: 7 pushes + rbx in the home slot and a 0x130 frame;
  ours saves through r11 with a 0x158 frame;
- the original keeps flag bits for the first conditional (1 and 2) and merges both branches before the copy; our
  compiler tail-duplicates the first conditional and destroys each branch's temporary in place (no flags), and
  puts the npos path at the end.
Tried: swapping the conditional operands (shorter, still duplicated). Not tried: splitting the conditionals into
helper functions, C++17 (would drop the copies the original has).
