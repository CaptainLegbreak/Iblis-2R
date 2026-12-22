# Functions that are nearly a solved one

Everything here reads the image and the queue and writes drafts to `work/<VA>/`. Read a draft, copy it to
`candidate.cpp`, match and submit it as usual. Run the scripts from anywhere with `python3`.

**Find work**
- `near.py`: open functions whose code equals a solved one's up to numbers (offsets, sizes, constants).
- `sim.py`: open functions at least 90 % like a solved one, instruction by instruction (522 on 2026-12-21; takes minutes).
  `sim.py <min ratio> <min size> <max size>` changes the limits; 0.76 still gives twins worth editing.
- `callees.py <VA>...`: how verified sources declare each function it calls.
- `neardiff.py <VA> <TWIN> [context]`: what differs between the two.
- `bounced.py`: submissions the verifier sent back whose source is still there; most only need names. `confix.py <VA> <in> <out>` and
  `subm.py <VA> <in> <out>` settle them. Run it first.
- `slice.py <LO> <HI> [-l]`: the ranked functions with their diffs and earlier reasons.
- `rank.py <OUT> <min ratio>` (after `sim.py`): open functions by the number of lines that differ from the closest solved one.
- `grep_code.py <byte regex>`: every function whose code holds a pattern, with its queue state.

**Draft**
- `nport.py <VA> <TWIN>`: the solved source with every address, vtable slot and type name moved (`n0.cpp`). Unlike
  tools/clone_port.py the two may differ in numbers.
- `tweak.py <VA> <TWIN>`: then fits the numbers (constants, paddings) one edit at a time (`n1.cpp`). Correct the offset
  comments afterwards.
- `autofix.py <VA> <in> <out>`: takes the addresses and prototypes match.py names in its message, until it is content.
- `layoutchk.py <VA>:<file>`: types defined here whose name another unit gives other members; the verifier refuses those.

**Generators**
- `mfgen.py <VA> [out]`: a protobuf 2.6 `MergeFrom(const T&)`: scalars, strings, sub-messages, repeated fields, full and lite
  messages. About 145 functions of 330 to 1,200 bytes came out of it. Open: two or more strings and no scalar
  (0x141519AB0, r12/r15), inlined repeated fields (a second CHECK), oneofs, extension sets.
- `ns_mf.py <VA>...` (after `nport.py`): a lite message's MergeFrom with one arena string and an optional repeated field, line and path read from
  the image (0x1413C1C60, 0x1413DB070, 0x1413FEF50, 0x141416570).
- `adgen.py <VA>`: lists what a `protobuf_AddDesc_<file>` does (163 open functions, 185 KB). A hand-written one,
  0x14127AA20, is right but for three instructions of its entry block; see its notes.
- `addfix.py <VA> <in> <out>` (after `nport.py`): a protobuf AddDesc's path, lines, descriptor size and .proto name from the image.
- `gen_prop.py <VA>`: a static property table and its type (0x1401F0850, 0x1401DF130; 114 functions call 0x1406655A0).
- `fmake.py <VA>...` (with `fgen.py`): a UI factory (allocate from 0x141A87F18, base constructor, member stores), read from the
  image, written in several store orders and compiled until one is equal (0x140CD61E0 and about 30 more).
- `climb.py <tries> <VA>...`: searches statement orders of such a constructor for the smallest difference (0x1406BE9A0).
- `growlib.py`: the growable array's code, see "Growing an array" in docs/MATCHING_LESSONS.md.
