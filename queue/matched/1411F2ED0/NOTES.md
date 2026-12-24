# 0x1411F2ED0 — protobuf packed repeated uint32 serializer (vtable 0x1417EB930 slot 12)

Body: `if (size>0) { *p++=0x0A; p=WriteVarint32ToArray(cached_size,p); } for (i<size) p=WriteVarint32ToArray(e[i],p);
if (metadata.pNode && metadata.pNode->p8) return metadata.Get(p) /*0x1409F2F90*/; return p;`
Layout: +0x08 metadata, +0x18 uint32* elements, +0x20 int count, +0x28 cached byte size.

## Found
- The original keeps `this`/i/offset in volatile r9/r8/r10 across the varint fallback call (0x1409F1CA0): LTCG
  register allocation knew the callee only touches rax/rcx/rdx. Reproduced in a single unit by DEFINING the fallback
  in the unit as `static __declspec(noinline)` with its real body (5-step varint, see best.cpp): MSVC then does the
  same IPRA and every instruction matches up to the end. (The 119-byte body is written to match 0x1409F1CA0; not yet
  confirmed, the compare stops earlier.)
- Only remaining diff: the original ends `call 0x1409F2F90; add rsp,0x28; ret` (146 B), ours `add rsp,0x28; jmp` (145 B).
  109 functions in the image end that way after the 0x1409F2F90 call (none verified); 351 tail-jump. Same-shape
  sibling 0x1411370B0 (no IPRA) also saves rbx/rsi in the r8/r9 home slots (+0x40/+0x48) where our compile uses the
  rcx/rdx homes: something reserves the rcx/rdx homes and blocks the tail call, typical of an address-taken local
  (verified precedents 0x1407D0C60, 0x14084EF30) that LTCG later removed.

## Tried (all still tail-jmp)
4-parameter signature; virtual member; Get returning an 8-byte struct (member: goes via hidden ptr; free function:
still jmp); `const&` alias of the metadata; cursor struct passed by reference to inline writers; `[&]` lambda writer;
an inline helper taking the members by const reference. MSVC scalar-replaces all of them.

## Next ideas
A 16-byte address-taken local in the rcx/rdx homes that survives to frame layout (e.g. a std::min/max const& pair, an
iterator pair); a `{ }`-scoped named local passed to a noinline in-unit helper.
