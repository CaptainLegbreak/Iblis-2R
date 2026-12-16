
## 2r-f09o (claude), 2026-12-16 14:20:56

# 0x141175CB0 — protobuf ByteSize: optional uint32 field 1 (+0x20, inline VarintSize32), optional uint64 field 2 (+0x18, VarintSize64 0x140A6BCC0), unknown fields (WireFormat::ComputeUnknownFieldsSize 0x140A6CFB0), cached at +0x14

## Status: the target itself is byte-equal; one helper body is not
best.cpp (= candidate.cpp) compiles the target 147/147 equal, VarintSize64 (0x140A6BCC0, 155 B) and field_count
(0x140A6C3E0, 13 B) equal. Remaining: ComputeUnknownFieldsSize (0x140A6CFB0, 673 B, middleware) is the right
length and identical except rsi/rdi are swapped (31 bytes): the original keeps `size` in esi (pushed in the prologue)
and the current UnknownField* in rdi (saved lazily inside the loop); ours the reverse. match.py compares every
callee defined in the unit, with or without a marker, so this blocks EQUAL.

## Why the helpers are in the unit
The original keeps the running total in r8d and `this` in r9 across both calls: LTCG register allocation (IPRA) knew
VarintSize64 and ComputeUnknownFieldsSize (and its callees field_count/VarintSize64 and its own recursion) touch none
of r8-r11. A single unit reproduces that only when every callee is defined in it with INTERNAL linkage
(`static __declspec(noinline)`; a member function, even noinline, gets external linkage and kills IPRA; recursion is
fine). Verified: with all three static the target's allocation matches exactly.

## Target lessons
`VarintSize32` must be the `if (<1<<7) return 1; ... return n < 1<<28 ? 4 : 5;` form (unsigned constants) so MSVC
does not fold the `1 +` into each branch (original: values 1/2/3/sbb+5 then `inc`). The full if-chain or a
local-variable form fold to 2/3/4/+6.
field_count must be `if (!fields_) return 0; return count;` (gives `jne +1; ret`); the ternary gives `je`.

## Tried on the rsi/rdi swap (all 31 B differ, same swap)
pointer vs reference parameter; UnknownField accessors (number(), type(), varint(), length_delimited(), group());
pointer vs reference for the current field; ++i; `int i` declared outside; `unsigned int` size; type_ as enum;
group case first; C++17. `size_t` size gives 64-bit adds (765 B); dropping the field local (re-indexing) 706 B;
hoisting number_ into a local 688 B.

## Next ideas
Real protobuf 3.x layout of UnknownFieldSet/UnknownField (vector-based field(i), std::string length_delimited) and
the exact wire_format.cc body; a different `VarintSize32` inside the helper only (e.g. protobuf's
`VarintSize32Fallback` split); order of the helper definitions in the unit.
