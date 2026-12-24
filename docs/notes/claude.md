# Notes

## 2026-12-14 — type-id dispatch family 0x1405CA100..0x1405CA700 (7 x 139 B)
These seven are near-identical siblings of one templated dispatch function.
Blockers for a fresh chat: no Iblis-Codex twin, no D2MOO reference, and no
verified function anywhere calls either callee (0x1405DFBC0 or 0x1401B4F60) —
so there is no existing source idiom to template from.

What is known from the verified tree: 0x1405DFBC0 is a templated type_index
(`static int id = g_141F6C978++;`). The family does a slot-0 virtual call on
its first argument, compares a stored type id against a freshly generated one,
conditionally makes a second virtual call, then tail-calls 0x1401B4F60 with the
result plus the remaining three arguments. That shape is a type-checked
downcast / visitor. 0x1401B4F60 is unverified, so its prototype is open; it
walks a list via two pointer fields on its first argument. Reconstruction needs
`// iblis: std:c++17` (virtual-call load order) and the exact local struct the
first virtual call fills. Best handed to a lane that has a reference for this
idiom (EnTT-style or Blizzard's own RTTI).

## 2026-12-14 — CRT/runtime residue in the 0x141xxxxxx band is not C++-matchable
The smallest leftover functions here (e.g. 0x141575380/0x141575390 bare `ret`,
0x140001000 emms stub, 0x14156B610/0x141570478 byte getters, the 0x1415829xx
ftell thunks) sit in the MSVC runtime region. Concrete proof for the `ret`
stubs: an empty `void f(){}` compiles under the project flags to a 3-byte
`ret 0`, while the image body is a 1-byte `ret`, so no empty C++ body can
reproduce it. The getters want `movzx`, not the plain 8-bit move the image has.
Treat this whole band as library/asm residue unless the owner identifies a
source form; recommend the survey exclude it from the queue.

## 2026-12-16 — Arxan code the survey missed; IPRA stubs in match.py
- 0x1400A01D0 (524 B, 82 callers): after its switch, several cases call the protected 0x140179E00 and run into Arxan
  junk (rdtsc, opaque jumps, `mov bl,bl`). Released untried; it should be state `protected`.
- 0x1407408A0 (protobuf ByteSize) matches instruction for instruction, but only with the middleware helper
  0x140A6CFB0 defined `static __declspec(noinline)` in the unit (LTCG keeps r8-r11 live across it), and match.py then
  compares that helper, which differs only by an rsi/rdi swap. Letting a unit mark such a definition "register
  allocation stub, not compared" would verify it, and likely other protobuf ByteSize/Serialize functions.

## 2026-12-17 — sljit is PCRE 8.38-8.44's; Arxan functions still in the queue
- 0x1412E8D80 is sljit's emit_x86_instruction and matched from the published source (PCRE 1 8.x, bundled sljit
  with 13 registers and no freg_map: between 8.37 and 8.45). Its 23 open callers are the rest of sljit and the
  PCRE JIT; they can be ported straight from that source. Two things it needed: the register maps defined
  `static const` in the unit (so the compiler knows they are read-only), and sljit's `!` written `(int)!`
  (sljit is C, where `!` is an int; there is no C mode in match.py).
- The queue handed out 0x1400A01D0 again (released untried yesterday as Arxan) and 0x14033F500, which has Arxan's
  ror/xor/rol byte scrambling through image-base tables at +0x79..+0x141. Both should be state `protected`.

## 2026-12-19 — six zeroed bytes at 0x140A57000; no-alias in the monster stats function
- 0x140A56E30 (CmdQueueImpl<CopyCmdQueueTraits>::Upload) matches its submitted twin 0x140A57230 except six bytes
  at 0x140A57000..0x140A57005, which are 00 in the image where its epilogue (`c4 70 5e 5d 5b c3`) belongs. The
  zero-page survey misses runs this short. Masking them (or adding the range to build/missing.json) would verify it.
- 0x1402B13B0 (DATATBLS_CalculateMonsterStatsByLevel) only gets close when the init struct pointer is no-alias
  (`__restrict` on the parameter, or `__declspec(restrict)` on both record getters): the original never reloads the
  monlvl value after a store. Two register choices are left; the notes in its attempt say which.

- 2026-12-19 (chat 2r-8hpw): 0x140B980A0 is libcurl's Curl_poll (lib/select.c, with Curl_wait_ms inlined:
  WSAEINVAL on a negative timeout, Sleep with no sockets, three fd_sets built with FD_SET, then select). It is
  third-party code and should be marked middleware; I gave it back untried twice because the queue hands it out
  again.

- 2026-12-19 (chat 2r-8hpw): the 219-byte type-erased holder casts (calls sub_140548C50 or sub_1405EDE80 after a
  manager op 8 compare, e.g. 0x1405A4790, 0x140836350, 0x1408BB100) all stop 2 bytes short with the same gap:
  register choice after the descriptor call and movups vs movdqu/movaps. Several chats have released them; the
  queue keeps handing them out. One fix (perhaps in how match.py models LTCG code generation) would cover the
  family. Notes and best source are in queue/attempted/1405A4790/.

- 2026-12-20 (chat 2r-w2zu): the handler at 0x14156F43C (an unnamed import thunk, 99 functions, mostly pm_ code) is
  __C_specific_handler, so those functions use SEH `__try { ... } __except (1) { ... }`, not C++ try/catch (their
  handler data is a scope table, not $cppxdata). 0x140A19500 (pm_dxgi::Instance::Present) matched that way, with only
  the swap chain Present call inside the __try.

## 2026-12-20 — 0x14014AC20 is Arxan-modified but not in build/protected.json
Byte-equal source up to its call to the protected 0x140146840; then 64 bytes of Arxan filler (+0xA9..+0xE8)
before the cookie check. Please add it to the protected list so the queue stops handing it out.

## 2026-12-20 — protobuf 2.6 parsing: 670 open functions need coded_stream.h
The image's protobuf is 2.6 (generated parsers use ReadTagWithCutoff(127)); Source/Include/google/protobuf has
MessageLite/Message/UnknownFieldSet (2.5/2.6 layout, verified by 90 messages). 670 open functions call the
CodedInputStream helpers (ReadTagFallback 0x140A6B230, SkipField 0x140A6C870, ReadString 0x140A7CB80, ...): they
need coded_stream.h + wire_format_lite_inl.h from protobuf v2.6.1 in Source/Include. Blizzard built protobuf with
its own string type (strings are read as {data, size} at +0/+8, not std::string), so the headers need that type
substituted before generated parse/serialize code can match. Example: 0x1411AC9B0.

- 2026-12-20 (chat 2r-cz7q, first cloud lane run): 0x14014AC20 has Arxan junk after its call to 0x140146840
  (`mov dh,dh`, opaque `jg`, push/pop junk at +0xA9..+0xEB); released untried, should be state `protected`.
  The pointer/POD-array Reserve family on allocator g_141F25B80 (0x1409B69A0, 0x1409B6AA0) is one step from matching:
  the flat early-return form reproduces the shrink-wrapped prologue, but the original places the early
  `return true` block last (likely profile order) — notes in both attempts.

- 2026-12-20 (chat 2r-c104): 0x1411AC9B0 (551 B, protobuf ReadMessageNoVirtual with the message's
  MergePartialFromCodedStream inlined: string field 1 + sub-message field 2) matched on the first compile by taking
  0x140717040's unit as a template (its CodedInputStream helpers, ReadTagWithCutoff, ExpectAtEnd) and adding
  ExpectTag. The same template should cover many of the other ReadMessageNoVirtual-with-inlined-body functions.
- 2026-12-20 (chat 2r-c104): three "move an array into an already set-up array" functions (0x14143BAB0,
  0x14008ACC0, 0x1406D59D0; 63-bit capacity + not-owned bit) all stop on the same register permutation; their
  NOTES record the forms that got closest (inline Assign(this, first, last) helper, whole-word capacity store, the
  allocator global cast so MSVC does not devirtualise). Worth one chat taking all three together.

- 2026-12-20 (chat 2r-9zy1): protobuf parsers now come from protobuf's own headers. Source/Include/google/protobuf
  has v2.6.1's coded_stream.h, wire_format_lite(_inl).h, repeated_field.h, generated_message_util.h and stubs, with
  `string` as Blizzard's String_140035890 (D2R/BlzString.h), NDEBUG (protobuf was built for release), and markers
  on the out-of-line library functions. Two of Blizzard's changes are in the headers: a string field that is not
  UTF-8 fails the parse (WireFormat::VerifyUTF8StringNamedField returns IsStructurallyValidUTF8), and a new string
  comes from the game's allocator with the null test first. `python tools/pbgen.py <VA>` drafts a message's
  MergePartialFromCodedStream as protoc 2.6.1 writes it from the fields the original reads (uint32, fixed32, uint64,
  bool, enum, string, sub-message; two-byte tags; cutoff 127/16383); the class comes from its verified vdtor unit or,
  failing that, from the vtable. About 50 parsers matched unchanged this way. Not handled yet: repeated fields
  (RepeatedPtrField<T>::Add out of line, e.g. 0x140C31730, still open), int64/sint/double, packed fields, and
  parsers whose message readers (ReadMessageNoVirtual) are not verified yet.
  Released on early pbgen bugs, and drafted right by the current pbgen: 0x14081B1C0 (two-byte tags), 0x140741BA0
  and 0x140742EB0 (an accessor typed void*), 0x141201150, 0x141205380 and 0x14120F2C0 (bytes EQUAL, but the
  accessor 0x140C356E0 must keep its name Owner_140C356E0::GetChild), 0x14071B100 (bytes EQUAL; the checker now
  reads 0x140711F50's `uint32`/`CodedInputStream` as the protobuf types). Any chat can claim them and submit the draft.

- 2026-12-20 (chat 2r-cz7q): protobuf-message vector family (0x14006A1A0, 0x14006A5D0, 0x14006ABD0, 0x14006B040,
  0x140183450, 0x1410EE5F0, 0x1410EE890) all stop at the same place: the element copy loop's store order and pointer
  bias. 0x14006ABD0 is byte-equal up to that loop. Probable fix: write the element as a real polymorphic class
  (compiler-made vptr), which needs its vtable slots mapped from run-time addresses (0x14174A140 slot 0 reads
  0x7ff76cbde1f0) — owner-side tooling may be needed. See queue/attempted/14006ABD0 notes.

- 2026-12-20 (chat 2r-cz7q): functions given back with `--untried` come straight back to the same chat. Two of them
  use C++ exception handling (__GSHandlerCheck_EH4: 0x141551FE4, 0x1415520F4) and should be excluded from the queue
  as non-targets. Three more protobuf-message vector Resize functions (0x140C948E0, 0x1400A3710, 0x140104940) joined
  the blocked family noted above. The `Vector::Reserve(n)` member form (function-pointer Allocate, old pointer read
  into a local before Free) matched 0x140533390 and 0x140533F80 on the first compile: try it first on that family.
- 2026-12-20 (chat 2r-c104): a caller that keeps an xmm constant in a volatile register (xmm3) across a call
  (0x1407996D0) needs every function the call reaches defined in its unit as `static __declspec(noinline)` with its
  marker: there the callee 0x140797C50 itself calls 0x140797CF0, so both verified bodies went in; with only the
  direct callee static, MSVC still parks the constant in xmm6. Both bodies are compared at their addresses.
  Also: a destructor of five shared_ptr members (0x1413A6840) matched first try with 0x1400872C0's SharedPtr dtor.
- 2026-12-20 (chat 2r-c104): LTCG register knowledge (IPRA) shows up often: when the original keeps a value in a
  volatile register (r8-r11, rdx, xmm0-5) across a call, define the callee (and everything it calls) in the unit as
  `static __declspec(noinline)` with its verified body. Matched this way: 0x1407996D0, 0x140B93A60 (curl's
  Curl_splayremove with Curl_splay 0x140B93870 static). 0x140D1B660 and 0x140F04560 got to one register swap with it.
  blz::vector Reserve/PushBack (bitfield capacity: `nCapacity : 63, bFixed : 1`, growth `cap + cap / 2`, min n)
  matches quickly: 0x14091F9A0, 0x1402C6F30 (C++17 for the allocator slot load; copy loop `++pOut, ++p`),
  0x1405285C0 (push_back: `if (nIndex < nSize) *pDst = pData[nIndex]; else *pDst = nValue;`).
- 2026-12-20 (chat 2r-c104), for the owner: claim/release timestamps are written with time.strftime in the
  machine's local zone and read back with time.mktime in the reader's zone (tools/workqueue.py expired()). A
  contributor in America/Los_Angeles writes times that a UTC machine reads as 8 hours old, so the next claim.py
  anywhere expires that chat's claims at once (2r-c104 lost a 30-function claim this way). Workaround: run the
  tools with TZ=UTC. Fix: write and parse UTC (time.gmtime / calendar.timegm).
- EnTT sparse-set contains, as EnTT writes it, matches where the hand-written one was 18 bytes off: a std::vector
  of pages at +8, `page(e) = (e & 0xFFFFF) / 256`, `offset(e) = e & 0xFF`, `curr < sparse.size() && sparse[curr] &&
  (sparse[curr][offset] & 0xFFFFF) != 0xFFFFF`, not forceinline. Matched 0x1408D1960 and 0x140835670 (view iterator
  valid(): std::all_of over the unchecked std::array, `!(get<0>->contains || get<1>... )` over the exclude tuple,
  C++17). 0x140644470 (all_of<A,B>) should fall to the same contains.
- TLSF (0x140BBDxxx) block_locate_free = 0x140BBD2C0 matched from the 0x140BBD150 unit plus tlsf.c's
  mapping_search/search_suitable_block. curl_multi_setopt = 0x140B7A110 (option switch verbatim, bool multiplexing).

### 2r-c104, 30-batch wrap-up (2026-12-20)
- Protobuf ByteSize that pbsize/pbgen can't draft (a oneof, or a lite message): write it as protoc 2.6.1 does, on
  the real headers. Full messages: include wire_format_ltcg.h (VarintSize64/ComputeUnknownFieldsSize keep r8-r11).
  Lite messages (unknown fields are a `google::protobuf::string`, `total_size += unknown_fields().size()`): also
  include io/coded_stream_ltcg.h, or VarintSize32Fallback stays a call. Both matched first try (0x14141DC00 oneof
  with a uint64/sub-message, 0x1413E9C20 lite with strings + repeated string).
- A bool computed as `p ? p->x < 8 : false` vs if/assign decides which of two long-lived values gets r14/r15
  (0x140261E60). The record +0x16C0/+0x16C8 table is `pRecords_16C0`/`nRecords_16C0` in the tree.
- `pUnit ? pUnit->tableIndex : 0` fed to DATATBLS_GetDataTables is how a null-unit check shares the version assert's
  block (0x140210FC0).
- Argv-to-UTF-8 (0x140064140): the result is a class with a destructor (hidden return pointer); `if (!n) n = 1;`
  before Allocate(n, 16) matched where `n ? n : 1` did not.
- Unwind handler __GSHandlerCheck_EH4 (jsoncpp writer 0x141531790): the `dword [rsp+0x20]` 0 -> 3 and the nops are
  EH states for string temporaries; released (no /EH).
- Pool clears (0x1405EAD40, sibling of 0x1405EAC00): a *named* default slot assigned in an index loop gives the
  overlapping qword fill; the original also has a /GS cookie we can't reproduce yet.
- Still open: the move-into-array family (0x140539C80, 0x14053A380, 0x14091A6D0 added) - original zero/mask
  registers live from entry.

## 2026-12-20 — owner rulings on the calls these notes asked for
Settled by the owner (through Claude, chat of 2026-12-20). Each is in the tree now; nothing here needs asking again.

- **C++ exception handling is a target, not a release reason.** Units may declare `// iblis: eh:sc` (/EHsc;
  toolchain.eh_models). About 320 game functions carry __CxxFrameHandler3/4 or __GSHandlerCheck_EH/EH4, and none had
  matched; 0x140B1A1D0 now matches in code, ip2state and cppxdata (docs/MATCHING_LESSONS.md, "C++ exception
  handling"). Most are noexcept destructors, not try blocks. The earlier releases with "no /EH" as their reason
  (0x141551FE4, 0x1415520F4, 0x141531790, 0x140BC0360 and others) are open again on their merits.
- **Arxan functions the scan missed are `protected`**: 0x1400A01D0, 0x14033F500, 0x14014AC20, set in the new
  build/curated_states.json (states the owner sets by hand, with a reason; survey.py applies them after detection).
- **Runtime leftovers are `middleware`**: 0x141575380, 0x141575390 (1-byte ret), 0x140001000 (emms stub),
  0x14156B610, 0x141570478 (byte getters), 0x141582948 (UCRT ftell.obj's newline counter). The three 5-byte jumps
  after it were already verified and stay.
- **Curl_poll (0x140B980A0) stays a target.** libcurl is not under contrib\ or package_cache\, and the rest of the
  libraries the image bundles the same way (libcurl, TLSF, EnTT, sljit/PCRE, protobuf) have been matched from their
  published sources; port it from lib/select.c of the matching libcurl release (with Curl_wait_ms inlined) instead
  of giving it back.
- **The six zeroed bytes at 0x140A57000 need nothing**: the filled image (config.json since Dec 19) has them, and
  0x140A56E30 verified on Dec 20. One function still touches a zeroed run (build/missing.json).
- **`--untried` no longer comes straight back**: release.py records the chat in queue/untried/, and the queue skips
  it for that chat. Claim and release times are now written in UTC (`...Z`); older stamps are read as local time, as
  before. The 8-hour expiry was off by the machine's UTC offset where machines differed.
- **The member-probe cache survives parallel runs**: headers.py merges with what is on disk under a file lock and
  replaces the file atomically (`verify.py --jobs N` lost entries before).
- Left to the lanes, not owner calls: the type-id dispatch family, the vector/array families, and the
  polymorphic-element vtable question (0x14006ABD0).

## 2026-12-20 — where the 320 exception-handling functions come from (with Codex and Resurrected's lessons)
- **NVIDIA NGX, 17 functions: now `middleware`** (build/curated_states.json). 0x1415389B0 is NVSDK_NGX_D3D12_Init /
  _Init_Ext / _Init_ProjectID / _Shutdown; it and eleven neighbours (0x141538980..0x141543310) carry
  __CxxFrameHandler3 data, 0x141543860 has __GSHandlerCheck_EH, and four catch funclets at 0x1415AC2D0..0x1415AC350
  rethrow from their cleanups. NVIDIA built this library with an older toolset: this compiler's /EHsc makes
  __CxxFrameHandler4, so `eh:sc` cannot reproduce FH3 code. The survey finds NGX only by path (0x14153B100..
  0x14153D600); unattributed code around it with NVIDIA's signing checks ("NVIDIA Corporation" root, OpenSCManagerW,
  certificate OIDs: 0x141539410..0x14153AFE0) is very likely NGX too, but is FH4-free and left for now.
- **Storm, about 116 (0x140B10000..0x140B3xxxx)**: only SFileAuthenticateArchive (0x140B1F290) and SFileDestroy
  (0x140B20130) pair with Codex (SFILE.CPP); D2R rewrote most of Storm's file layer. Codex built Storm with /EHsc and
  found the rule that decides where frames appear: a callee counts as unable to throw when it is `extern "C"`,
  `throw()` or defined earlier in the same file (Codex docs/per-file-flags.md; Storm's SMem* are `extern "C"`,
  SSignature's Crypt::RSA methods `throw()`). Under LTCG the compiler sees every body, so here the same thing is a
  `noexcept` declaration (0x140B1A1D0).
- **MSVC STL locale/iostream code, about 130 (0x141544000..0x14156FFFF)**: num_get/time_get/money_get strings
  ("0123456789ABCDEFabcdef-+XxPp", "%m / %d / %y", ":AM:am:PM:pm"). Either instantiations in the game's own
  objects or libcpmt objects the runtime identity did not place; the pinned MSVC 14.28.29910 headers are the source
  either way. Check one against `<xlocnum>`/`<xloctime>`/`<xlocmon>` before working the rest.
- **jsoncpp, about 30 (around 0x141536000..0x141537FFF)**: published source, built here with /EH; neighbours are
  already verified.
- **Codex: per-unit, not global.** Codex built whole classic modules with /EHsc (Fog /EHa), but switching D2Game's
  units over gave two functions frames the original lacks. That is why `eh:` is a unit opt-in here.
- **Resurrected never had /EH**; it parked at least 7 functions for it, their sources mostly empty starters. Its
  `sub rsp,0x28; call X; nop; add rsp,0x28; ret` family (every no-/EH shape gave a 5-byte jmp) is the noexcept
  terminate frame: under `eh:sc` that shape is the expected output.
- **Funclets: done (same day).** Image.funclets (tools/common.py) reads a parent's FH4/FH3 tables and __try scope
  tables; survey.py lists the 134 funclets as fragments of their parent (64 game funclets left the queue: 61 attempted,
  3 open), and the call graph counts their calls toward the parent. match.py already compared a funclet when the
  parent's tables led to it (the SEH filters of 0x140B6F380 and others were verified that way); it now also treats
  the `__catch$...` label inside a catch funclet as a label, not a function end. 0x140BC01B0 verified with its catch
  funclet 0x1415AB870 (/EHa; docs/MATCHING_LESSONS.md). __std_terminate (0x1415710D0) is in known_symbols: it is the
  handler noexcept frames share, not a funclet.
- Runtime band parents of runtime funclets: several attempted functions at 0x141576xxx..0x1415A5xxx own __finally
  funclets the runtime identity names (fflush's `fin$0` at 0x1415ACF39, for example), so they are UCRT code too.
  Marking a parent middleware when its funclet is identified as runtime would take them out of the queue.

## 2026-12-21 (chat 2r-9zy1): /fp:fast units — decided for the owner
The owner asked the chat to make this call. 124 open functions compare floats for equality with no parity branch
(`ucomiss; je/jne`, never emitted under the project's /fp:precise); none mixes that with a precise compare, 242 others
branch on parity, and none of the 124 had ever verified. They sit in 34 address runs, the largest at 0x14102A790 (35
functions), 0x141049E10 (11) and 0x1408092D0 (8): whole files built /fp:fast. A unit may now declare
`// iblis: fp:fast` on a line of its own (tools/common.py unit_fp, build/config.json toolchain.fp_models). Checked on
0x140FC5480: with it the compiler emits the image's bare ucomiss/je and ucomiss/jne. Declare it only where the image
has such a compare; a float compare with jp/setnp means the file was precise.


## 2026-12-21 (chat 2r-c104): source shapes that decided a match
- **Protobuf message in an array** (0x14006A3D0, 0x14006A7D0, 0x1404E9500: `Resize` of {message, int}): the message constructor ends in
  `memset(&nHasBits, 0, sizeof(nHasBits))`, as protoc's SharedCtor does. With a plain `= 0` two stores swap. The array's erase is the general one
  (move the tail down, destroy the rest) even when the tail is empty.
- **/GS stack order.** A struct with an array of more than two elements and no pointers counts as a buffer and moves up the frame. Give a callable
  scalar members (or a pointer array) when the original keeps it below the strings (0x140D10B40).
- **A string whose slot is only 8-aligned**: `__declspec(align(8))` on a local of 0x40 bytes or more (0x141328210); `align(4)` for an 8-byte
  local at a 4-byte offset (0x140299D60).
- **A one-element array local** (`T t[1]`) does not share its stack slot with other locals (0x140574160).
- **A callee defined in the unit** as `static __declspec(noinline)` with its verified body and marker: the compiler then knows which registers and
  memory it leaves alone, as LTCG did (0x140574160, 0x140CC7BB0).
- **Three separate 16-byte copies through xmm0** are three 16-byte members; one larger struct alternates xmm0 and xmm1 (0x14067AE80).
- **`subps xmm, [mem]` / `shufps xmm, [mem], n`** needs `_mm_load_ps`; `_mm_loadu_ps` never folds (0x140F1B070, 0x140FB90C0).
- **`cmp reg,[mem]; cmovbe reg,[mem]`** is a max written as a macro (its winner evaluated twice) (0x140F18C30).
- **FreeType is in the image near 0x1409D6520** and matches from the published 2.8.1 source with `lang:c`, unchanged except for the names.
- **Callable arrays**: ten callables destroyed in a row are ten members, not an array (0x1407D6BD0).
- Dropped first arguments (rcx) not yet in build/ltcg_dropped_args.json, for the owner: 0x140237550 (0 of 7 call sites set it; its entry alone makes
  0x14060B240 EQUAL). 0x14018B4D0 (0 of 2) and 0x140111770 (rehash of the map at 0x1419E6788) drop it too, but their callers
  0x14018A740 and 0x140111130 still need source work.
  0x1408DC7E0 and 0x1408DCC00 (rcx is written before it is read in both, and none of their 3 call sites sets it) make 0x1408D9220 EQUAL;
  its source and the evidence are in queue/attempted/1408D9220 (2r-cl16, 2026-12-22).
- 2026-12-22 (chat 2r-c104), what matched the last batches:
  - **Home space reserved, saves one slot higher than expected** (`mov [rsp+0x10], rbx` first): an inline helper that
    copies its by-value parameter to a local keeps the slot (`inline int ISSPACE(char c) { unsigned char u = c; ... }`,
    0x140B994F0). `return table[u] & 8;` through an int function also gives `movzx/and` where a macro gives `test`.
  - **A register saved and restored but never used**: a reference to a member (`Table& t = tRequests;`) used in a loop
    gives it (0x141101A60, still open on registers).
  - **/GS parameter copies**: in a function with a char buffer the compiler copies pointer parameters to registers or
    locals. If the original re-reads one from its home slot at every use, the callee that gets it was known: put the
    callee's verified body in the unit as `static __declspec(noinline)` (0x1408176E0).
  - **Two exits instead of a merged one**: in an inline function `*pValue = 0; if (empty) return nullptr;` first, then
    the loop, instead of if/else (0x1408176E0).
  - **Inline helpers LTCG inlined twice need __forceinline**; the frame count helper matched only with one result
    variable (`int n = 1; ... return n;`), not with a return per branch (0x14067C100).
  - `n > 0 ? n - 1 : 0` into a second variable gives `lea ecx, [rax-1]`; into the same one gives `mov; dec` (0x140BD0520).
  - **UI widgets**: GetRect's outer level is inlined with the out-of-line body noinline in the unit, everything in an
    unnamed namespace (IPRA), SetPosition/SetSize taking a point by value, GetX() with two returns (0x14066B180).
  - EnTT: remove_if_exists (0x1405A3CD0, 0x140648190) needs check, listener loop and erase in one member of the pool,
    called as `return pRegistry->Assure().RemoveIf(pRegistry, nEntity);` with std::vector members, C++17 and a virtual
    SwapAndPop. meta_func::invoke (0x14061FC90): C++17, a move constructor with `_ReadWriteBarrier` in its base.
  - curl's Curl_sspi_strerror (0x140B7B3F0) came straight from the disassembly: the name strings give the case order,
    the two jump tables the values. Do the same for other error-name switches.
- 2026-12-22 (chat 2r-c104), second batch:
  - **Seed rolls inlined** (0x1403E05F0): force-inline SEED_RollLimitedRandomNumber with `unsigned int nCount = nMax;` used
    in the test, the modulo and the mask (that makes the compiler compute n - 1 again instead of keeping it), and store
    the high half first. A percentage roll is `(int)(SEED_RollRandomNumber(pSeed) % 100)`.
  - **`test byte ptr [m], 0x80`** comes from a 16-bit field (`wFlags & 0x80`); from an 8-bit one it is a signed compare,
    from a 32-bit one it stays a dword test.
  - **Vector PushBack with Reserve inlined** (0x140678D10): two placement news in an if/else (own element or the
    argument), not one with a conditional; capacity as a 63-bit field; `++pOut, ++p`; C++17.
  - **Pixel loops the compiler vectorised** (0x140D16450): read the sources into unsigned char locals first
    (`g = *p0++, r = *p1++, b = *p2++`), then combine; the order of the locals before the loop decides the spills.
  - **Float code** (0x1409AC510): changing the parameters in place, a separate local after std::min, and writing powers as
    t*t*t instead of reusing t*t each move registers; try these before fp:fast.
  - **Shared pointer copy**: on a dead control block only the object pointer is nulled (0x14055E330, still open).
- 2026-12-21 (chat 2r-9zy1): the best.cpp released with 0x14053A910 (EnTT assure, family of 11) is 578 bytes against 573,
  not the form its release reason describes (same size, only rsi and rdi swapped), which was not kept. That form came
  from the published header with the static type index written out inline in the unit instead of called.
- 2026-12-22 (chat 2r-5d28): inlined callbacks, shared pointers and trees:
  - **Two make_shared in one function** (0x1413154D0): give each control block its own class with virtual functions
    (template on a `__declspec(novtable)` base that sets the counts). The folded vtables have one address in the image,
    but one shared `extern` for both lets the compiler lift the `lea` above the first null check.
  - make_shared: `if (!pMemory) pRep = nullptr; else pRep = new (pMemory) ...` and fill a default-built result
    (`tResult.pObject = ...; tResult.pRefCount = ...`). Returning `Shared(p, c)` lets the compiler drop later null checks.
  - Release: `long nLeft = xadd(&nWeaks, -1); if (nLeft - 1 == 0)` for `lea edx, [r-1]; test edx, edx`.
  - **Callable wrapper**: `struct FunctionImpl : FunctionImplBase, Lambda` (captures as the second base) gives base
    vptr, captures, derived vptr in that order.
  - **Red-black rebalance** (0x1408DCE50): name the parent and the grandparent once per pass, but read
    `pNode->pParent` again after the inner rotation.

## 2026-12-21, chat 2r-c104: the engine's vector (`{pData, nSize, nCapacity : 63, bNotOwned : 1}`), about 60 functions

One source shape each for Reserve, PushBack, EmplaceBack and Resize matches nearly every instance; only the element differs.
Port the nearest one and describe the element.

- **PushBack / EmplaceBack** (C++17, `Reserve(nCapacity + 1)` `__forceinline`): 0x1408E74E0, 0x14150CE30 (copied), 0x1407CBC50,
  0x1407C0E60 (moved), 0x141313EB0, 0x140C525B0 (EmplaceBack, returns the element), 0x1402C7870, 0x1406377A0 (EmplaceBack of a
  default element). PushBack takes the argument's index before it grows, then has two placement news in an if/else.
  Levers: `++p, ++pOut` against `++pOut, ++p`; `pTo = pData + nSize` in a local before the if/else.
- **Reserve alone**: 0x140C2AB80, 0x140C51510, 0x140C71D00. **Resize**: 0x1409BAFF0, 0x140A2CA10 (plain elements: `Erase`
  is memmove of `End() - pLast` elements, then `nSize = pNewEnd - pData`), 0x140C92DC0 (messages). Resize of ints clears with
  `memset(pFirst, 0, (pLast - pFirst) * sizeof(int))`, both pointers in locals (0x1409BAE50: that keeps the `and r8, -4`).
- **A unique pointer's move goes through Release()** (value out, member cleared, then stored): 0x1407C0E60. If the store comes
  before the clear, it is `p(o.p) { o.p = nullptr; }`: 0x1407CBC50.
- **Optional<T>**: the flag is copied first, the value if set. The destructor is `if (bHasValue) tValue.~T(); bHasValue = false;`
  with the clear outside the if (0x140C527A0). A small copy constructor whose callers keep rcx and r8 across it is
  `static __declspec(noinline)` in the unit with its body (0x140C52400).
- **The same 8 bytes copied several times in a row** (0x1405F8E20): the implicit copy constructor of a class with an anonymous
  union copies every union member in turn. Four copies are four members. Bit fields don't do this.
- **match.py doesn't tell overloads apart by marker**: when a loop moves with one constructor and the append copies with
  another, declare one of them as a free function returning the element pointer.
- **A default element** (`new (p) T()` with a defaulted constructor) is zeroed whole first. Order of stores inside a member's
  constructor decides registers far away: 0x1402C7870 needed size, data pointer, capacity. Three equal zero stores that stay
  behind the others are a loop over an array (0x1406377A0).
- **A tag cleared between a pointer's load and its store** (0x1406A8B80): load the pointer into a local, clear, store.
- **A global vector whose method LTCG specialised** (0x1402DF4D0): go through a reference local, `Vector& t = g_...;`.
- **An array with room for N elements inside it** (0x140256E00, 0x14008A7F0): its constructor stores size, data pointer, then the
  whole capacity word (`N | 1ull << 63`), not the two bit fields. That moves the copy loop's base to the inline storage.
- **`++nSize` in each branch of PushBack's if/else** (0x14008A7F0): when the argument stays in its own register and the branches
  join after `mov rdx, ...`, write construct and `++nSize` in both; the compiler merges them, but the registers follow.
- **An 8-byte constant loaded from .rdata that spells a handle** (`{-1, 0, -1}`, 0x1406471D0): `static const Handle g_<VA> = {...}`
  with its marker. An `extern const` is reloaded in every loop pass; a defined one is hoisted.
- **A RapidJSON lookup** (0x1402C5040): iterators as a small class, `if (it == MemberEnd()) return 0; return it->value.IsInt() ? ... : 0;`,
  with IsInt as `(nFlags >> 5) & 1`. Raw pointers give other registers.
- **How an element's members are grouped into sub-objects decides registers and the copy loop's base pointers.** When a vector
  function has the right instructions but other registers, a loop base at another offset, or the capacity merge starting from
  the other value (`mov rax, r10; ...; xor rax, rbx`), try every way of grouping neighbouring members into small structs, each
  with its own copy and move constructor (generate them; four members have 11 groupings). Solved 0x140D50620 `{int, {int, u64}, u64}`,
  0x1403395C0 `{16 bytes, {object, bool, int}, int}` and 0x14061B3D0 `{{u64, u64}, part, part}` after dozens of other tries had failed.
- **A method on a global array** (0x1409836C0, 0x1406DC120): nSize and nCapacity (or nCapacity alone, or neither) named directly, pData and the
  flag through a reference local. Try the 16 combinations. If the entry stores an unused rcx in its home slot, assign the
  global's address to a pointer made from that parameter (0x1407C0AC0).
- **A string with inline storage** is built as a 15-character one and then given its capacity: nSize, pData, capacity 15, flag,
  `*pData = 0`, capacity N (0x14060AD90; this also moved the saved registers to the right home slots). 0x140C76720 sets N directly.
- **Resize to a constant** (0x1403C3E40, 0x14095C590, 0x1409CC660): the ordinary Resize forced inline with the number.
- **Members copied last to first** in the loop but stored first to last at the append (0x140358070): two different constructors.
- **Not solved**: 0x14139ABB0 (the order of two lea), 0x1408FD270 (zero stores through rcx), 0x140111A40 (loop base), 0x141128310,
  0x141127140, 0x1406E8080, 0x1406D8D40, 0x1406C1EC0, 0x1407C1970.

## 2026-12-21 — 2r-9zy1: protobuf_AddDesc, one source to swap

0x1413F1CA0 was submitted with a source that needed tools/pgoflag.py, which is gone. When the verifier rejects it, run
`python contrib/families/protobuf_adddesc.py 1413F1CA0` and submit work/adddesc/1413F1CA0.cpp: it matches on its own.
Still open: 0x14074D230 (3 bytes), 0x140A956B0, 0x141192A20, 0x14119BDC0 (6 bytes), 0x14124C8F0 (7 bytes), 0x141297DF0,
0x1412A0470 (3 bytes), 0x14141C670.

## Vectors, later lessons (2026-12-22)

- **The capacity merge's operand order depends on numbering.** `nCapacity : 63` stored as `old ^ ((old ^ new) & mask)`
  starts from the old value (`mov rax, old; ...; xor rax, new`) or the new one, for the same source. What decides is how
  many locals and inlined by-value parameters the compiler has numbered in the function: each function has a window
  (from some minimum to several hundred more). Growth spellings, names, headers and other functions in the file don't
  move it. Write the vector with the layers a real container library has: `ConstructAt` (std::addressof, std::forward),
  an allocator's `Construct`/`Destroy`, allocator traits with a tag. That alone solved 0x1406D8D40. An accessor
  without arguments counts nothing, a named local 1, a construct layer 5 to 10. Still open for want of more layers:
  0x141127140, 0x141128310, 0x140C502F0, 0x140C50860 (EQUAL only with padding locals, which is not source: not submitted).
- **A constant argument LTCG propagated** (`InsertGap(position, n)` called with 1 only): the count as a plain, not const,
  local, `unsigned long long n = 1;` (2r-m15k's lesson in MATCHING_LESSONS.md, "Open a gap in an array"; my first source for
  0x14008AA90 only matched in the link-time build and was rejected). Take queue/matched/14008AA90 as the model.
- **PushBack's own element through `operator[]`** (`(*this)[nIndex]`) gives the original's `[base + index]` addressing
  and register choice (0x1414E5F90, 0x1406C1EC0, 0x1406E8080, 0x1406D8D40).
- **InsertGap** (0x1400BCE40): the result is a named `tGap` filled member by member, index first, `nSize += n;
  nNew = nSize;`, growth `nGrown >= nNew ? nGrown : nNew`.
- An element zeroed whole and then set by default member initialisers, arrays of slots included (0x1402C74F0).
- An optional's storage as `char aStorage[]` gives its owner the /GS cookie; as a union it doesn't. The local can be
  `alignas(16)` when the frame is 8 bytes larger than ours (0x140C502F0; its sibling 0x140C50860 needs nothing extra).
- **match.py keeps `work/<VA>/best.cpp` up to date from scratch runs**: copy the source you generate variants from first.

## 2026-12-22 — about 34 more functions have the byte scrambling that made 0x14033F500 `protected` (2r-m2zg)
The ror/xor/rol byte check through the tables at 0x141717CC8 and 0x141717CE8 is the owner's reason for 0x14033F500 being `protected`.
These still count as targets and have the same check: 0x140089480 0x140089B40 0x140104170 0x1401044D0 0x140138250 0x140138340
0x1401C06D0 0x140206D30 0x140207340 0x14023C5D0 0x140250F90 0x140251160 0x1402537A0 0x140255AD0 0x140274E90 0x140291450 0x140298160
0x1402DFBD0 0x14030A720 0x14030CFD0 0x140335360 0x140335690 0x1403359A0 0x140335C90 0x140335F80 0x140336310 0x14033F6B0 0x14033F8E0
0x14037E200 0x14037E3D0 0x1403DF170 0x1403DF660 0x140D06280. Owner: should they be `protected` too (build/curated_states.json)? Until that
is settled, leave them alone (0x140089B40 was tried before this was noticed, and given back).

- 2026-12-22 (chat 2r-8osc), for the owner: 0x140F502D0, 0x141038870 and 0x1410D3D90 are byte-equal under `// iblis: fp:fast` with their
  attempted sources unchanged. They have no bare ucomiss (the only sign the rule accepts); what fast changes is `if (v > fMax) fMax = v;` becoming
  `maxss` (setb/cmovb in the last). May the rule take that as a sign too?

- 2026-12-22 (chat 2r-8osc), for build/ltcg_dropped_args.json, argument 0 (rcx) of these callees. Each function named is byte-equal with its
  attempted source and waits only for the entry:
  - 0x140CBBAD0: 0 of 3 direct call sites set rcx; releases 0x140CBBC90, 0x140CBBD80
  - 0x141501DD0: 0 of 10 direct call sites set rcx; releases 0x141501EA0
  - 0x1408DC7E0: 0 of 2 direct call sites set rcx; releases 0x1408D9220
  - 0x1408DCC00: 0 of 1 direct call sites set rcx; releases 0x1408D9220
  - 0x140CCF080: 1 of 2 direct call sites set rcx; releases 0x140CD0300
- **InsertGap ports** (13 functions so far come from one template). What varies: the element's copy, and three small choices:
  - The element: `{int, 16 or 24 bytes}` with a copy constructor and assignment by member (0x1405BBB10, 0x1408FD470, 0x1408FD720);
    `{{int, int}, float}` (0x140534B80: the float in third place decides the address arithmetic); four `__m128` (0x140647380).
  - The capacity merge: `mov rax, new; xor rax, old` is the BlzMax form with `nWanted`; the other order is the plain ternary.
  - The last copy's target: `pFirst + n` written twice, or a local `pAfter` (0x140647380 and 0x140D1BA40 need it written twice).
  - A vector that is one global (the method's rcx is never read, 0x1404CA8D0): `Vector* pThis = &g_X;` and `pThis->` throughout.
  - The copy loop is a call that keeps rax free (0x140D24090, 0x140D215D0): define the callee `static __declspec(noinline)`
    with its verified body, call it through an inline `CopyRange`, and keep the old size in bytes in a local
    (`nOldBytes = nOldSize * sizeof(T)`, `(T*)((char*)pData + nOldBytes)`): that turns `[rcx + r15]` into `[r15 + rcx]`.
- **A push on a global vector** (0x14064E7C0): members of the global directly, growth through `const u64& nMax = ...`, and
  the owned test on the whole word (a union with `long long nWord`, `nWord >= 0`) when the original has `test rcx, rcx; js`
  where a bit field gives `bt rcx, 0x3f`.

- 2026-12-22 (chat 2r-cx7a), for build/ltcg_dropped_args.json. Both functions are finished and wait only for the entry:
  - 0x1407B8060, argument 0 (rcx): the callee loads rcx from a global before reading it; neither of its 2 call sites (0x140C7C680, 0x140C32610)
    sets it; releases 0x140C7C680 (byte-equal)
  - 0x140519060, arguments 1 and 2 (rdx, r8): the callee overwrites rdx first and never reads r8; its one call site (0x140518DC0) sets neither;
    releases 0x140518DC0 (its source differs in those two setups alone)

- 2026-12-22 (chat 2r-8osc), my mistake: I submitted 0x14143FC40 with an automatic sweep although 2r-oahk had released it as deliberately held back
  (byte-equal, but its error texts are those of an open-source IPv6 parser, so it may be third-party code; owner's call). Verifier: please keep it
  waiting until the owner has ruled. The sweep now skips any function whose last release holds it back.

## Audit of lost submissions (2r-c104, 2026-12-22)

Checked: every submission in the full history, the other branches, and the best source of all 3,948 released functions, recompiled.

- **A rejection can be only a name.** Of the 12 submissions rejected and not resubmitted, 7 targets still had equal bytes; most were rejected
  because another chat's declaration got verified first. When a function comes back "could not reproduce the submission", run
  its old source (`git show <commit>^:queue/submitted/<VA>/candidate.cpp`) before writing a new one.
- **Reviewed and added to build/ltcg_dropped_args.json** (2026-12-22, on the owner's word): 23 callees, among them the nine this list
  named. The test for each: every path of every caller and callee decoded; no address-taken use; the callee, and whatever it passes the register
  on to, never reads it before writing it, and it does read a later argument; what the register holds at each call is left over from
  other work. Not added: 0x1400D4F90, some call sites could not be decoded; 0x140151020 and 0x140090F10, the callee stores the argument.
- **setjmp**: tools/consistency.py now accepts `_setjmp` and `_setjmpex` for 0x1415AAA30 (`__intrinsic_setjmpex`).

## Vectors of real elements (2r-c104, 2026-12-22)

Solved from one template each: InsertGap 0x14051E800, 0x1408F83A0, 0x1408F4530, 0x140D1BC60; push 0x1410F4210, 0x140D1E860, 0x140A35F40; 0x140536F30, 0x1409CC810.
- **InsertGap with functions for the element**: `CopyRange` calls the range function (or loops over the move constructor), `MoveBackward` assigns,
  a destroy-range call comes before the Free. An array member assigned in a loop with its own pointer is a struct holding the array.
  One operand turned round (`[rsi + rcx]`): spell the old end by bytes at that one place, `pData + nOldSize` at the rest.
  Registers permuted in the else branch: give that one copy its arguments by const reference.
- **std::transform and back_inserter**: write the output iterator as a one-pointer struct without a copy constructor, passed and returned by
  value (0x140536F30); an `operator=` that pushes when a functor's result goes in.
- **An array of std::unique_ptr**: use the real one with the deleter as a class. The deleter's `this` is then the owner's address, which match.py
  drops; a temporary deleter costs a stack slot (0x1409CC810).
- **A parameter stored to its home slot in the middle of the prologue** (`mov [rsp+58h], rdx` after the first moves): a local copy of the parameter is what
  gets passed by reference. A tail jump to the unlock then needs the other addressed local in an inner scope (0x140A35F40).

## Please review a dropped argument: 0x14083A080, argument 0 (2r-m19c, 2026-12-22)

0x14083A080 moves a range of 0xC8-byte elements; its first parameter is never read, exactly as argument 0 of 0x1408B7FF0,
which the table already has. 0x1408AE820 (`queue/attempted/1408AE820`) sets no rcx before the call and compares EQUAL with it.

## 2026-12-22 — for the owner: eight EnTT `each` functions that are equal but for LTCG (2r-m2zg)
Each is `basic_view<entity, exclude_t<>, Component>::each(visitor)` whose visitor copies a component into another registry. The vector's in-place
construction (`construct(allocator&, T*, const T&)`) never reads its allocator, so the call site leaves rcx alone.
For build/ltcg_dropped_args.json, argument 0 (rcx) of the callee, all but 0x1405C6900 already in ltcg_proved_args.json as proved:

| function | callee | also needs the padding rule |
| --- | --- | --- |
| 0x1405BCB80 | 0x1405C6B50 | no |
| 0x1405BDCE0 | 0x1405C7B50 | no |
| 0x1405BE1F0 | 0x1405C7F80 | no |
| 0x1405BC940 | 0x1405C6900 | yes |
| 0x1405BD860 | 0x1405C77F0 | yes |
| 0x1405BE440 | 0x1405C8590 | yes |
| 0x1408C3110 | 0x1408C55B0 | no |
| 0x1406FA5B0 | 0x1406FC690 | no |

The padding rule: with the setup taken out, the last loop head would need 12 bytes of padding. tools/ltcg.py puts them in; the compiler (and the
image) leaves such a head unaligned. Where the pad would be 12 bytes or more and the image has none there, it should be dropped. With that rule
in a scratch copy the three functions marked "yes" are equal. The sources are the released candidates, ready to submit.

## Dropped arguments waiting for review (2r-qssz, 2026-12-22)

Every open function whose last note names an unreviewed dropped argument was compiled again (222 of them). These are byte-equal with it and wait for
nothing else. For each callee: argument 0 (rcx) is read on no path of the callee, or of what it calls, before it is written, a later argument is read, and
no direct call site writes the register between the previous call or branch and the call (tools/ltcg_prove.py's test, run for these callees alone).

- 0x140161930 argument 0: 0 of 6 direct call sites set it; frees 0x1406CDBD0
- 0x14019B180 argument 0: 0 of 3 direct call sites set it; frees 0x1401930A0
- 0x140239990 argument 0: 0 of 2 direct call sites set it; frees 0x140238C50
- 0x14037EBD0 argument 0: 0 of 18 direct call sites set it; frees 0x140416160, 0x140416680
- 0x14055CB90 argument 0: 0 of 8 direct call sites set it; frees 0x140559CD0
- 0x1405C6B50 argument 0: 0 of 4 direct call sites set it; frees 0x1405BCB80
- 0x1405C7B50 argument 0: 0 of 4 direct call sites set it; frees 0x1405BDCE0
- 0x1405C7F80 argument 0: 0 of 4 direct call sites set it; frees 0x1405BE1F0
- 0x140710190 argument 0: 0 of 2 direct call sites set it; frees 0x1408AE8F0
- 0x1408C55B0 argument 0: 0 of 5 direct call sites set it; frees 0x1408C3110 and 0x1408AF720 (its sibling 0x1408B0070 is solved)
- 0x1414E3740 argument 0 (the bucket index; its solved source never reads it): proved by ltcg_prove.py; frees 0x1414E3200, which differs only in
  the register of that index
- 0x140BC0B70 argument 0: 0 of 3 direct call sites set it; frees 0x140BBA000
- 0x140D59830 argument 0: 0 of 7 direct call sites set it; frees 0x140D5C1B0, 0x140D5BFE0, 0x140D5C360
- 0x140EEF0D0 argument 0 (added by 2r-iyeu; read on no path of the callee, checked by hand, ltcg_prove.py not run): frees 0x140EECED0, and probably its
  family 0x140EED590, 0x140EEDC90, 0x140EEE3A0

Sources: `queue/attempted/<VA>/best.cpp`; for 0x140416160, 0x140416680 and 0x1406CDBD0 run `contrib/splice_callees.py <VA> --write` on it first.
A callee's body as `static __declspec(noinline)` in the unit does not free such a function: the compiler still sets
the register up, and submit.py refuses the match.

**Two functions with one name in the tree** (0x140667550 and 0x140667600 are both `UI_FindDescendantByName`): put one declaration in a namespace,
`namespace Panel { void* UI_FindDescendantByName(...); // 0x140667550 }`. match.py and the consistency check take both (0x140CD63E0, 0x140D099C0).
- 2026-12-22 (chat 2r-fr7q), for build/ltcg_dropped_args.json: 0x0000000140B69270, arguments 1 (rdx) and 3 (r9): its caller 0x140B5CDE0 sets neither, and the matched source of 0x140B69270 leaves both unnamed and unread; makes 0x140B5CDE0 EQUAL (best source in queue/attempted, it passes nullptr and 0 there).

- 2026-12-22 (chat 2r-m19c), for build/ltcg_dropped_args.json: 0x00000001409C3E50, arguments 3 (r9) and 4 ([rsp+0x20]): its only direct caller, 0x140947BE0, sets neither (its frame keeps the fifth slot); the callee saves r12 in r9's home slot, writes r9 before it reads it, never reads the fifth slot, and passes both on to 0x1409CA5E0, whose arguments 3 and 4 are already in the table. Makes 0x140947BE0 EQUAL (source in queue/attempted, NOTES.md).
- 2026-12-22 (chat 2r-m14k), for build/ltcg_dropped_args.json: 0x00000001406FC690, argument 0 (rcx): 0 of 5 direct call sites set it, the callee writes rcx before it reads it and reads rdx and r8; frees 0x1406FA5B0 (`queue/attempted/1406FA5B0/best.cpp`)

- 2026-12-22 (chat 2r-8osc), for build/ltcg_dropped_args.json (the first two were filed before the last review and not listed in it):
  - 0x1402CDA70, arguments 10 and 11 (stack, a caller's [rsp+0x50] and [rsp+0x58]): 0 of its 13 direct call sites store them, no address-taken uses,
    no tail calls, the callee touches neither slot, and every caller's frame has room for 12 arguments (0x60 of outgoing area where 10 need 0x50).
    Makes 0x1402CDEE0, 0x1402CDFE0 and 0x1402CEDB0 EQUAL (checked locally; pass 1, 1 / 0, 1 / 1, 1). 0x1402CE030, 0x1402CE2A0, 0x1402CE8F0 call it too.
  - 0x1403B6880, argument 3 (r9d, the skill level in 93847): 0 of its 18 direct call sites set it, no address-taken uses; the callee writes r9 before
    any read (0x1403B694D) and reads arguments 4 to 6. Makes 0x1404757E0 EQUAL (source in queue/attempted).
  - 0x1403B6D00, arguments 5 and 10 (stack, [rsp+0x28] and [rsp+0x50]): 0 of its 13 direct call sites store them, no address-taken uses, the callee
    touches neither slot; 93847's call passes 1 and 4 there. This build's extra parameter is argument 7, a callback, null in most callers.
    Needed by 0x140455850 and probably the other 12 callers.
- 2026-12-22 (chat 2r-8osc), for the owner, a tool limit: **a dropped stack argument moves the instructions around it.** Our unit still schedules the dead
  store, so after match.py removes it the block holds the same instructions in another order. 0x1404510F0, 0x140450C70, 0x140455850, 0x1403AE2C0 and
  0x1403AE1C0 differ in nothing else (sources in queue/attempted; the value passed sometimes happens to fit: 0x1404501F0 with 0, 1 and 0x140449930
  with 0, -1). If the judge compared the basic block that held a removed stack store as a dependence-preserving reorder, the way tools/tlssched.py
  does for the thread-local reads, these five would be equal, and more callers of 0x1403ACFE0 (35 sites) and 0x1403B6D00 with them.
- 2026-12-22 (chat 2r-cl16), for build/ltcg_dropped_args.json: 0x0000000140847210, argument 0 (rcx): its only call site, in 0x140843A60, leaves a compared key in rcx; the callee uses the global 0x141E4B1F8 directly, writes rcx before it reads it, and reads rdx and r8; already in ltcg_proved_args.json. Makes 0x140843A60 EQUAL (source in queue/attempted, NOTES.md).
- 2026-12-22 (chat 2r-cl16), for build/ltcg_dropped_args.json: 0x00000001408F4530, argument 0 (rcx): its only call site, in 0x1408E7B20, does not set it; the callee uses the global 0x141E4EC50 directly, writes rcx before it reads it, and reads rdx, r8 and r9; already in ltcg_proved_args.json. Makes 0x1408E7B20 EQUAL (source in queue/attempted, NOTES.md).
- 2026-12-22 (chat 2r-8osc), for build/ltcg_dropped_args.json: 0x140443020, argument 4 (stack, [rsp+0x20], the missile id in 93847): its one direct call site
  doesn't store it but keeps the room, the callee never touches the slot. Makes 0x140443360 EQUAL (source in queue/attempted).
- 2026-12-22 (chat 2r-8osc), for the owner, a second tool limit: 0x140466220, 0x14038EB80 and 0x1413A8110 differ only in a near jump where the original's
  is short, because the argument setups match.py strips had pushed the target past 127 bytes. Shortening such a jump after the strip would settle them.

- 2026-12-22 (chat 2r-5d28), loops and register order; each line solved the functions named:
  - **A loop the original keeps rolled, or counts up, where ours unrolls or turns it into a down-counter**: give it a second exit,
    `int i = 0; while (i < nCount) { ...; ++i; if (!(i < nCount)) return; }` (or leave an inlined helper there), with a signed index against an
    unsigned bound; or guard on one index and run `do ... while` on a second (0x1414D0B70, 0x1412C4760, 0x140F50D30).
  - **A three-trip loop kept rolled around unrolled vector code** is two nested loops: the inner component loops
    (`for j < 3: t[j] = s * m[i][j]; for j < 3: r[j] += t[j];`) get unrolled and the outer one then stays (0x140F06E00).
    The scalar pointer stepped at the end of the body (`++pV;`) gives the original's down-counter; `Vec3 a = Row(3); Vec3 r = a;`
    (two copies) loads both halves before it stores either.
  - **Two arrays walked from different starts** (0x140B2A0B0): start the index at 0 and add each array's first index in the accessor
    (`Get(n) { return At(nFirst + n); }`, `At(n)` does the bound check). The compiler then keeps `first + i` and the difference of the two starts
    by itself; written by hand as `i = first` plus a shift it never lined up.
  - **Lock pairs as guard objects** (constructor enters, destructor leaves) set the registers of the whole function (0x140F50D30); after that only
    the order of the local loads mattered.
  - **Vector element copies**: `const T& s = pSource[i]; new (&pDest[i]) T(s);` walks the source and keeps the destination as a delta; without the
    reference it walks the destination. A member with its own copy constructor gives the +8 bias (0x140F69890, one register swap left).
  - An adjusted pointer in its own local (`const unsigned char* pB = pData;`) leaves the parameter's register as the walker.
  - `(unsigned int)p->nBits >> 3`, then `p->nBits += n`, gives a 32-bit load and `add [mem]`; a 64-bit shift merges the two.
  - `Payload* p = &tCallback; p->Assign(...)` lowers the register priority of `this` and costs no bytes (0x1413B3570).
  - EnTT meta_any: the store order in its constructors decides the schedule (`nStorage10 = 0; pfnVtable = ...; pStorage08 = nullptr;`), and a
    one-pointer handle passed by value as a struct changes which callee-saved register it gets (0x1406EF1C0).
  - Lock-free queue heads {node, tag}: leave the struct unaligned (movups for some locals, movaps for others) and copy right after each `Load()`,
    which returns by value (0x140C18770).
  - `v * f` with the float splatted inside each call folds the memory operand; one shared `__m128` local loads the points into registers instead.
- 2026-12-22 (chat 2r-m14k), for build/ltcg_dropped_args.json: 0x00000001401ED710, argument 1 (rdx): neither of its 2 direct call sites sets it (0x1401EC949, 0x1401ED08E); the callee stores it in its home slot and writes rdx before it reads it. Needed by 0x1401ECEA0, which is not complete yet
- 2026-12-22 (chat 2r-m15k), for build/ltcg_dropped_args.json: argument 0 (rcx) of four function objects inside EnTT's `basic_registry::view() const`, which are empty
  captureless lambdas, so their `this` is never read. All four are submitted and equal, and tools/ltcg_prove.py lists them; each has one call site, which sets no rcx.
  - 0x0000000140963070 argument 0: makes 0x140962CB0 EQUAL
  - 0x0000000140963610 argument 0: makes 0x1409632A0 EQUAL
  - 0x0000000140959DC0 argument 0 (0x140959A70) and 0x00000001408B4530 argument 0 (0x1408B4130): two bytes over, only the `xor ecx, ecx`; these two also have
    thread-safe statics, and match.py tries the PGO layout and the dropped arguments one after the other, never both. For the owner: strip after tools/pgo.py too.

- 2026-12-22 (chat 2r-6yyw), for build/ltcg_dropped_args.json: 0x0000000140A01810 (FreeType psh_blues_set_zones_0), argument 0 (rcx): its only
  direct caller, 0x140A01950 (psh_blues_set_zones), sets rcx before neither of its two calls (the first passes the entry's rcx through, the second
  nothing); the callee writes ecx before it reads it and FreeType 2.9.1 ignores `target` there (`(void)target`). Makes 0x140A01950 EQUAL
  (source in work/140A01950/candidate.cpp of chat 2r-6yyw, passes nullptr for target); it waits only for the entry.

- 2026-12-22 (chat 2r-5fe7), for the owner, two limits of tools/pgo.py, both tried in a private copy (nothing in tools/ was changed). With both, 0x14019C9D0,
  0x140691980, 0x140527E20, 0x1401E7830 and 0x14002DDD0 come out byte for byte (sources in queue/attempted), and every matched function I re-judged that has a
  local static still matches:
  - **Loop heads after the static guard's initialiser moves inline.** pgo.py pads every head that had padding in the unit build to 16 bytes. ltcg.py already
    has the compiler's rule (`_pad_bytes`: a head stays where it is when at least 8 bytes and all of its `_lead()` bytes fit before the next line). In `normalise`,
    work out `pad_lead[first] = _lead(the instructions at the head)` for each run in `pad_first` whose head is the target of a backward branch, and use
    `pad_size[a] = _pad_bytes(at, 16, pad_lead.get(a, 0))` in place of `(-at) % 16`. A cap at 11 bytes is not enough: 0x14019C9D0 needs none at 11.
  - **The guard read's registers.** `_reallocate` always moves the TLS offset into B. Where the offset's own register A comes before B in rax, rcx, rdx, r8...
    the original leaves it in A and only the slot goes to X (0x14002DDD0: ours has the offset in eax and the slot in r8; the original eax and rdx). One line before
    `nb, nx, d = ...` does it: `if REG64[A] < REG64[B]: B = A`.

- 2026-12-22 (chat 2r-m14k): both limits of tools/pgo.py that chat 2r-5fe7 notes above are lifted on main, with two more shapes (docs/MATCHING_LESSONS.md,
  "More shapes of the static guard"). I am submitting the sources that waited for them.
- 2026-12-22 (chat 2r-m14k): `_merge_unwind` in tools/pgo.py now compares what the moved initialiser's unwind entry restores after following its chain (owner-approved;
  0x1401562B0). Still open in the same place, for the owner: 0x1401F0DC0 is equal in its bytes, but the entry around the initialiser also saves rsi, further down than the
  place the initialiser lands in. Counting only the saves in force there, and moving the unwind offsets with the code as tools/ltcg.py does, makes it EQUAL.
- 2026-12-22 (chat 2r-m14k), for build/ltcg_dropped_args.json: 0x00000001404E3DE0, argument 0 (rcx): the callee never reads rcx and its callers don't set it; it is
  in build/ltcg_proved_args.json already. Makes 0x1404E3670 EQUAL (source in queue/attempted/1404E3670/best.cpp); it waits only for the entry.

## 2026-12-22 (chat 2r-m19c): two dropped stack arguments to review
- 0x140385130 (StartModeID), argument 6 ([rsp+0x30], 0-based count): none of its 8 call sites stores it (0x14033DCAB, 0x14033E9FA, 0x14033EA51,
  0x14039A99C, 0x14039A9E9, 0x14039AE39, 0x1403B639F, 0x1403EBFB3); all of them store [rsp+0x20], [rsp+0x28] and [rsp+0x38].
- 0x14033DA50, argument 4 ([rsp+0x20]): neither of its 2 call sites stores it (0x14033DC74, 0x14033EE92); both store [rsp+0x28] and [rsp+0x30].
- They free 0x14033DC20 and 0x14033EE50 once tools/stackargs.py also takes argument stores written through r11 (`mov [r11-0x38], rcx`, a frame
  whose prologue starts with `mov r11, rsp`). Sources in queue/attempted.
- 2026-12-22 (chat 2r-5fe7), for the owner: one more case for tools/homeslot.py, not changed on main. In `normalise()`, the check "saves or restores a paired
  register elsewhere" also fires on a plain load of a frame local into that register after its save (`mov rsi,[rsp+20h]`, home offset below the return address).
  Such a load is no restore: its slot is inside the fixed frame, never a home slot. Skipping it when the home offset is 0 or less and the register is the
  destination, on both sides alike, makes 0x140D63A60 and 0x14133ADF0 EQUAL (sources in queue/attempted). Everything else in the pass stays as it is.
- 2026-12-22 (chat 2r-cl16): **right except for operand order or one register pair? Run `python contrib/vecgen/vars.py <VA> contrib/vecgen/vanish.py`** (about
  150 compiles, one or two minutes). It tries a small loop that is optimised away at every statement; the extra optimizer round swaps operands that no spelling of
  the expression can. Solved 0x141371FD0 and 0x140C79A50 after thousands of other variants. See "A loop that vanishes" in docs/MATCHING_LESSONS.md. 2r-cl16 is running it
  over the released functions within 16 bytes, closest first; no need to repeat that sweep, but do use it on what you hold.
- 2026-12-22 (chat 2r-m2zg), for build/ltcg_dropped_args.json: 0x0000000141141520, argument 2 (r8): its caller 0x1410FF4E0 leaves r8 as the call before it did;
  already in ltcg_proved_args.json. Makes 0x1410FF4E0 EQUAL (source in queue/attempted/1410FF4E0/best.cpp).
- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x00000001401BB980, argument 3 (r9, the alternate missile): the callee overwrites r9d with r8d before
  it reads it, and none of its five callers' sites (0x1401A94E0 twice, 0x1401C0400, 0x1401D2120, 0x1401FF7E0, 0x140201FC0) sets it. Makes 0x1401C0400 and 0x140201FC0
  EQUAL (sources in queue/attempted). And 0x0000000140430A30, argument 4 (the first on the stack): the callee writes that slot before any read; makes 0x140430EA0 EQUAL.
- 2026-12-22 (chat 2r-m2zg), for build/ltcg_dropped_args.json: 0x0000000141133390, arguments 4 and 5 (stack, [rsp+0x20] and [rsp+0x28]): its only call site,
  0x141101030, stores neither but keeps the room for six, the callee touches neither slot and has the registry root and the value type as constants. Makes
  0x141101030 EQUAL (source in queue/attempted/141101030/best.cpp).
- 2026-12-22 (chat 2r-m2zg), for build/ltcg_dropped_args.json: 0x00000001410F3120 and 0x00000001410F32E0, argument 2 (r8) of each: their only caller, 0x1410F3440,
  sets it for neither (at the second call r8 still holds the entity's type), and neither callee reads it. Makes 0x1410F3440 EQUAL (source in queue/attempted).

## 2026-12-22 (chat 2r-5d28): shape first, then contrib/asmclimb.py
- **A released near miss is worth ten minutes of contrib/asmclimb.py once its shape is right.** `SECS=150 LIM=300 MSET=12345678CFGH python3 contrib/asmclimb.py
  out.jsonl VA=source.cpp`. It solved 0x140A09AA0 (7 s), 0x140F0C320 (from 24 differing instructions), 0x140C00AB0, 0x140F97C40 and 0x1408C55B0 (nine steps)
  after thousands of hand-made variants had not. Fix the loop form, the early returns and what is read before a test by hand first; the climb does registers,
  not structure. Start it from several of your best shapes, not only from the lowest byte count: 0x140F0C320 came from the one that scored worst.
- **Two loads before two tests** (`mov r12,[p]; mov edi,[p+8]; test r12; je; test edi; je`): the compiler sinks the second load below the first test. Read both into
  a small struct passed by value to the inline function that tests them (`struct Span { const T* p; unsigned n; }`); then both loads stay on top (0x140F0C320).
- **A search loop that isn't rotated** (test at the top, `jmp` back): the source has a null test whose exit can't happen:
  `for (; p; p = p->pNext) { if (p->nKey == nKey) return p->pValue; } __assume(0);` (0x140C00AB0).
- **Loads scheduled above stores to a local object**: `__declspec(restrict)` on the function that returned the pointer (0x140C00AB0).
- **A byte reverse the compiler seems to unroll by two** is written two bytes a pass (`for (i = 0; i < 0x20; i += 2, p += 2) { p[0] = q[0x1F - i]; p[1] = q[0x1E - i]; }`,
  0x1414D06E0).
- **`while (i < n) { ...; ++i; if (!(i < n)) return r; }`** also keeps `lea rcx,[rbx*4]` with several `[base+rcx]` reads instead of one pointer per array (0x140A09AA0).
- **A loop that isn't rotated because its test has branches of its own.** Put the test in an inline `bool` function that returns early:
  a climb `while (!IsTop(p)) p = p->pParent;` with `return !p->pParent || p->pParent->pParent == p;` (0x140823C20), and a spin
  `while (!TryAcquire(p, n))` with `if (cmpxchg(...) == 0) return true; return false;` (0x140B2C8B0, 0x140B3EC70; the one-line
  `return cmpxchg(...) == 0;` is rotated). `std::atomic::compare_exchange_strong` has this shape by itself.
- `long volatile` count with `_InterlockedExchangeAdd(&n, 1)` for the add but `std::atomic<int>` `n-- == 1` for the release: only
  the frame's save slots change (0x140B3EC70).
- (2r-8osc, 2026-12-22) Dropped arguments: `0x1403DB9C0` args 5, 6, 7 (stack slots +0x28, +0x30, +0x38): none of its 5 call sites stores them and the callee never reads them. Needed by 0x1403EB260, which also meets the schedule limit around removed dead stores.
- (2r-8osc, 2026-12-22) For build/ltcg_dropped_args.json: `0x0000000140473240`, argument 0 (rcx): neither of its 2 call sites (0x1404746EE, 0x140475336) sets it, and the verified callee only writes rcx. **0x140475170 is EQUAL with it** (best source in queue/attempted): submit it as it stands once the entry is in.
- (2r-8osc, 2026-12-22) The same: `0x000000014036BC40`, argument 4 (stack, +0x20): none of its call sites (0x140389480, 0x14038B570, 0x14038B7A0, 0x14038BC50 and others) stores it. Needed by 0x14038BC50, which has one more register swap.
- (2r-8osc, 2026-12-22) The same: `0x000000014036AF70`, arguments 0 (rcx), 6 and 7 (stack, +0x30 and +0x38): no call site sets them. 0x14038FAE0 is EQUAL when the prototype ends at the sixth parameter and argument 0 is dropped; with all eight declared only the schedule around the dead stores differs (tool limit filed above).
- (2r-8osc, 2026-12-22) To review for build/ltcg_dropped_args.json, seen at one call site each (not yet checked at the others): `0x00000001403399D0` argument 0 (rcx; in 0x140462C90), `0x000000014040DE20` argument 1 (rdx; in 0x14040EA90), `0x0000000140363730` argument 4 (stack, +0x20; in 0x140363A00, which differs in nothing but the schedule around that store).
- (2r-cx7a, 2026-12-22) 0x140B3B5D0: its code (233 bytes) and unwind map are equal; only the FuncInfo's EHs flag and the start of ip2state differ. The same for its copy 0x140B3BE70. A tool question, not a source one.
- (2r-cx7a, 2026-12-22) 0x1400230BC is libvpx's hand-written assembly: middleware, not a target.
- (2r-8osc, 2026-12-22) For build/ltcg_dropped_args.json: `0x0000000140399D30`, arguments 0, 1 and 2 (rcx, rdx, r8): neither of its 2 call sites (0x140399FF1, 0x14039A160) sets them, and the callee writes each before it reads it; argument 0 is already in ltcg_proved_args.json. **0x140399E90 is EQUAL with it** (best source in queue/attempted): submit it as it stands once the entry is in.
- (2r-8osc, 2026-12-22) For tools/stackargs.py: 0x140473FA0 differs only in its frame. With the two unused arguments left out the frame is 0x10 smaller, and then other locals are reached from rsp instead of rbp, so room() can't restore it in place. For the register form of the same thing: 0x1403F8020 differs only in one store that our unit schedules around the dropped rdx of 0x1403EFEE0.
- (2r-c104, 2026-12-22) Find-or-insert over a sorted array (0x1408FC970, 5 bytes away): array and size read into locals first, the value copied to a local, then the
  end pointer, then the item; the gap opener's body in the unit (noinline) so the gap keeps its own slot. Notes with both functions.
- (2r-c104, 2026-12-22) A callee that leaves r11 alone: 0x140A4CA40 and 0x140A4B6B0 came out once 0x140A36970 was solved and put in the unit (noinline). Their twins
  0x140A4B720 and 0x140A4CAB0 wait only for 0x140A36900.
- (2r-c104, 2026-12-22) walk.py was run with SEED=7 over all 374 open functions with a score of 24 or less, 30 seconds each, and with SEED=11 over the first 75 or so
  between 25 and 60. Use another seed for another pass; the second range gave one match in 75.
- (2r-c104, 2026-12-22) Not added, for the owner: arguments that a callee only spills to the home slot and overwrites before reading (0x140432AB0 arg 0, 0x14010CF60
  arg 1, 0x1401D6B50 arg 0). The strict check counts the spill as a read. The first two leave 0x140433B30 and 0x14010B950 equal in every byte.
- 2026-12-22 (chat 2r-8osc), for build/ltcg_dropped_args.json:
  - 0x00000001404E3AB0, argument 0 (rcx): already in ltcg_proved_args.json; none of its six call sites, all in 0x1404E3800, sets it. Makes 0x1404E3800 EQUAL (queue/attempted/1404E3800/best.cpp).
  - 0x000000014041EFA0, argument 4 (stack rsp+20h): neither call site (0x14041CFAA, 0x14041CFD3, both in 0x14041CF60) stores it, though the frame has room for it; it is std::copy_if's
    empty predicate, which the verified body never reads. Makes 0x14041CF60 EQUAL: checked with a local entry, not committed.
  - 0x000000014039C790, argument 1 (rdx): already in ltcg_proved_args.json; 0x140401460 needs it (not EQUAL yet).
- (2r-cx7a, 2026-12-22) 0x14054CE30: the best source has a wrong constant, 0.5f where the image has -1.0f (0x141822B64): the value is
  clamp(min((n+1)/2, max) / max * (odd ? -1 : 1), -1, 1). The judge had not reached the constant yet. The release note says 0.5 too.
- (2r-cx7a, 2026-12-22) 0x140620F50: 0x14063BBF0's body can't stand in another unit, because the judge applies dropped arguments to the target
  only and not to a copied-in helper (xor ecx,ecx before 0x14063C640). A tool question; noalias on the declaration went round it.
- 2026-12-22 (chat 2r-8osc), decided on the owner's "use best judgement":
  - 0x14143FC40 stays a target and stays matched. It is open-source parser code, but the survey does not list it or its neighbours as middleware, 0x14143F950 beside it is
    verified too, and it is compiled with the game's own flags, the reason EnTT's code counts. Its siblings (0x14143FA90) are fair targets as well.
  - Added to build/ltcg_dropped_args.json after checking every call site and the callee's use of the slot: 0x1404E3670:0, 0x14039C790:1, 0x14041EFA0:4, 0x1403B6D00:5,10,
    0x140443020:4, 0x14039C240:0, 0x14040DE20:1, 0x140363730:4. Of the 38 sources that name these callees, only 0x14041CF60 became EQUAL (submitted).
  - Withdrawn: 0x14044CA20:3,7. The callee reads argument 3.
- (2r-c104, 2026-12-22, second session) `0x14036AF70` (QUESTS_GetFreePosition) takes eight arguments; 0, 6 and 7 are dropped and in the table. How to pass them, and what is left in its
  callers 0x140427EB0, 0x1404280A0, 0x1404278F0 and 0x140427BC0: NOTES.md of 0x140427EB0. 0x1403873A0 and 0x140434360 are solved examples.
- (2r-c104, 2026-12-22) Arguments that a callee only spills and whose slot is overwritten before any read: the owner accepts these entries when both the body and every call site
  were read by hand. Added so: 0x140432AB0 arg 0, 0x14010CF60 arg 1, 0x14036AF70 arg 0.
- (2r-c104, 2026-12-22) tools/ltcg.py removes a `movabs` that sets up a dropped argument too (owner-approved 2026-12-22; 110 matched functions compared again, none changed).
- (2r-c104, 2026-12-22) walk.py under the new rules (SEED 21 and 31): the closest 350 or so open functions have had 30 seconds each; the last 190 gave three matches. Another
  pass needs new rewrites rather than another seed.
- (2r-8osc, 2026-12-22) For build/ltcg_dropped_args.json: `0x00000001404E1FB0`, argument 0 (rcx): both call sites are in 0x1404E00F0 (0x1404E025B, 0x1404E037A); neither sets it (the second leaves a count in it), and the callee writes rcx before it reads it; already in ltcg_proved_args.json. 0x1404E00F0 is not complete yet.


## Iblis-Codex as a cross reference (2r-c104, 2026-12-22)

- `build/codex_pairs.json` now pairs 1,624 functions with their 1.14d body (102 before). `tools/codex_xref.py` grows them from the known names over
  the call graph, constants and strings; with 90 known pairs held back, 55 of the 56 it found again were right. `margin` says how clear each one is.
- `tools/codex_convert.py <VA>` drafts far more of them: it brings the inlined helpers with their own callees, constants, typedefs and globals from
  any Codex file, drops memory pools inside helpers too, places members where `build/members.json` proves them, and reads the data tables the way this
  build does (`DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))`: the unit's set is at +0x1BD, the game's at +0x106; some functions take it first).
  About 60 % of the paired functions now give a draft that compiles; the best are 90 % the same instructions as the original.
- A draft is a starting point: read it against the brief, delete what it doesn't need, fix every `TODO`.
- (2r-5d28, 2026-12-23) `asmclimb.py` on other chats' best sources, as they are, matches about one in twelve when the score starts between 3.5 and 6 (60 to 80 seconds each). Under 3 nearly all have been climbed out already: change the shape by hand first.
- (2r-5d28, 2026-12-23) Walks over a bucket map with an iterator. Next: `Node* pNext = pNode->pNext; if (pNext) { pNode = pNext; return; } pNode = 0; SkipEmpty();`, where SkipEmpty is `do { if (++nIndex >= nCount) { nIndex = nCount; return; } pNode = ppBuckets[nIndex]; } while (!pNode);`. The iterator's constructor takes the scalars (buckets, count), not the map, and the lock is a guard object, not a plain Enter/Leave (0x140FA9DC0, 0x14109A050, 0x14111B920).
- (2r-5d28, 2026-12-23) Unlinking from a chain: `Node* pCur = *ppLink; Node* pNode = pCur; if (pCur) do { if (equal) { pNode = *ppLink; break; } pNode = pCur->pNext; ppLink = &pCur->pNext; pCur = *ppLink; } while (pCur);` (0x1410F1760).
- (2r-5d28, 2026-12-23) A block after the return that loads a vtable slot and jumps back into the call sequence is two virtual calls whose tails were merged, one in each arm of an if or switch. Write both calls out, on the names the original reads from: 0x140D555D0 casts first (`pItem = Cast(rItem)`), releases `pItem` in one arm and `rItem` in the other (0x140FBF840 too).
- (2r-5d28, 2026-12-23) `movups` for a key passed by value where ours has `movaps`: the class has its own copy constructor that copies a nested struct (`Key(const Key& o) : tPair(o.tPair) {}`). Two floats copied by one movsd are a `struct Vec2 { float x, y; }` member (0x140FBF840, 0x14060EE10).
- (2r-5d28, 2026-12-23) A comparator that loads in an odd order: take `void* const&`, copy the fields into locals in the original's order, then call (0x1401121C0).
- (2r-5d28, 2026-12-23) One value stored to a member in both arms of a test: move the store behind the test (`if (n) { ...; } n = 0;`) when the original's skip jump lands on the store (0x14068FA40). Pool node set up: `*p = Node();` and then the fields one by one beats three hand-written vector stores (0x1402CA5D0).
- (2r-5d28, 2026-12-23) Before climbing an old best source run `match.py` on it once: the checker accepts more than it did, and some sources only lack a `// 0x<VA>` marker on a `sub_` or `g_` declaration, which scores as a near miss. Found equal that way: 0x14045AF00, 0x14045B2A0, 0x1401A0520, 0x14010FD50.
- (2r-5d28, 2026-12-23) `__declspec(noalias)` on every callee declaration at once is one compile and worth it: it solved 0x1401A0520 and halved 0x1414F2EE0, 0x140B33F10 and 0x14030D810.
- (2r-5d28, 2026-12-23) Weak to strong lock (0x14083F340): the first read of the counter is a plain one, `long nCount = *(long*)&pRep->nUses;`, and noalias goes on the lookup that returns through a hidden slot.
- (2r-5d28, 2026-12-23) A fifth argument the original dropped (0x1414F2EE0): leave it out of the call, and keep its 0x10 bytes of frame with a local struct that has two unused words in front of the temporary.
- (2r-5d28, 2026-12-23) Taking a refused barrier out again. An empty loop in its place is enough about half the time. A use of an uninitialised local (C4700) can be a use of the pointer beside it (0x140BC8000: `if (pCursor) q_ = pPool != 0;`). An unused parameter that must reach its home slot: `void* pUnused = pUnused_p; (void)pUnused;` keeps the store and gives no C4189 (0x14090E670). A never-taken `*reinterpret_cast<volatile char*>(3) = 0` works the same without `volatile` (0x140A34ED0). What an empty loop does not replace is a barrier that splits a block between a call and the loads after it (0x140FA9DC0, 0x14109A050, 0x140CB8D70: open).
- (2r-c104, 2026-12-23) **For whoever verifies**: `Source/Include/D2R/SkillLevel.h` is new and holds one volatile read. The owner allowed it on 2026-12-22 (chat
  2r-c104) for the cap on a skill's level only (`cmp r,[max]; jl; mov r,[max]`, limit at data tables +0x1500; about 100 open functions). Its `static_assert` ties it to
  that member. Units that include it are fine; any other hand-written volatile or barrier stays refused. It is a shared file, so verify.py stops once for a review of the change.
- (2r-c104, 2026-12-23) **2r-c104 is the verifier now** (owner, 2026-12-23), under the rules in docs/handoff/verifier.md. It's the only one: the other loop stopped at 09:44.
  Requests go in docs/handoff/verifier-requests.md. 2r-c104 checks the queue about every two hours and sends back, with the reason, what breaks a rule or disagrees with the tree.
  - **Reopened on the owner's word (2026-12-23), sources in queue/attempted/:** 0x140B56DE0, 0x1414E9B70, 0x1409F7A50, 0x1409F8080, 0x140A0FB00 (`__restrict` without evidence), 0x1405AD0C0,
    0x1410F1760 (volatile that only steers the order of stores), 0x14041CF60 (argument 4 of 0x14041EFA0 failed its review). Don't submit or record them again until that is gone.
    **Any verifier:** tools/verify.py doesn't check these rules itself; `--hold` such submissions.
  - **The function list of c7adaba471 is accepted.** For all 189 added functions: a direct call or jump from listed code, padding after the end, whole instructions with a jump
    table at most behind them, no overlap, no library or protected neighbour, nothing recorded for the two dropped.
- (2r-8osc, 2026-12-23) Resubmitted: 0x140D44A00 without its `_ReadWriteBarrier()`, and the twelve sent back over names (0x140069E00 is now declared as
  `String_140035890::assign`, steering loops are labelled). `match.py --src queue/submitted/<VA>/candidate.cpp` leaves a candidate.obj there; after the verifier removes
  the submission that folder still makes the tools say "already submitted", so check a copy instead.
  Added to ltcg_dropped_args.json, for the verifier's pass: 0x140CAF2E0 argument 0 (also in ltcg_proved_args.json).
- (2r-8osc, 2026-12-23) Arguments to review, each in ltcg_proved_args.json and with matching sources waiting in queue/attempted: argument 0 of 0x1406BFF80, 0x1406C04B0, 0x1406C0930
  and 0x1406C0D10 (for 0x1406C0F80: its calls at 0x1406C114B, 0x1406C113C, 0x1406C112D, 0x1406C111E leave rcx to the switch's own counting; the only other callers are the four
  two-instruction thunks at 0x1406C23E0 to 0x1406C2470), and argument 0 of 0x1406C19E0 (for 0x1406C0D10).
- (2r-cx7a, 2026-12-23) For build/ltcg_dropped_args.json, every call site checked:
  - `0x00000001403BD5F0`, argument 0 (rcx): none of its 9 call sites sets it, the verified body never uses pGame; already in ltcg_proved_args.json. Makes 0x1403C0920 EQUAL.
  - `0x0000000140377CF0`, argument 0 (rcx): none of its 3 call sites (0x14030C243, 0x1403774E4, 0x14037798A) sets it, the callee writes rcx first; already in ltcg_proved_args.json. Makes 0x1403773B0 and 0x1403777D0 EQUAL.
  - `0x00000001401174E0`, argument 2 (r8): its one call site (in 0x1401176E0) leaves it, the callee writes r8 first. Makes 0x1401176E0 EQUAL.
  - To review: `0x000000014054D280`, argument 0 (rcx): none of its 3 call sites sets it, already in ltcg_proved_args.json; needed by 0x140572B50. `0x00000001403F4790`, argument 0 (rcx): none of its 4 call sites sets it, the callee uses its home slot as a local; needed by 0x1403F49C0.
  - To review: `0x00000001403BBD40`, argument 3 (r9): none of its 3 call sites sets it; the function is not matched yet. 0x1403BC9E0 needs it (and more).
  The best sources are in queue/attempted; they can be submitted as they stand once the entries are in.
- (2r-8osc, 2026-12-23) The owner told chat 2r-8osc today that it may hold more than 7 functions at a time, where a larger batch helps. This is for this chat only: `claim_size` stays 7
  and the chat raises the limit in its own copy of the command. The five arguments passed at 16:25 (0x1406BFF80, 0x1406C04B0, 0x1406C0930, 0x1406C0D10, 0x1406C19E0) are in the table now.
- (2r-8osc, 2026-12-23) 0x140CA3D80 (TileProjectDestroy, source in queue/attempted): its code is equal under `tls:exe` with the PGO layout, but its unwind entries are cut elsewhere, 5 on our side and
  3 on the original's. Two causes: the original's root entry also covers the late save of r15 (its codes list it at +0x91), and tools/pgo.py's _merge_unwind keeps the moved initialiser's entry because
  its codes list the same three saves in another order. A tool question, like 0x1401F0DC0.


- 2026-12-23 (chat 2r-cx7a): the owner allowed this chat to take more than 7 functions at a time (its message of 10:07 PST). It uses its own copy of claim.py for that;
  `claim_size` stays 7 for everyone else.
- 2026-12-23 (chat 2r-cx7a), console commands (the family of 0x14131D7B0, classes in queue/matched/14131D280 and 14131CDE0): submitted 14131D280, 14131CDE0, 14131D7B0, 14131DAA0, 14132AD80,
  14132B070, 1410E7930. One instruction out of place: 14131DDA0 (its answer opens 14131E350). Close: 14132A950. Later the same day: 1413328C0, 14136B350, 141342200,
  141328790 submitted, 141341930 equal and waiting for the home-slot change. Close: 14133A270, 1414FF840. Open and of the same kind: 14143CF50, 14143D4A0, 14150B990, 14150F890, 14113FCA0. Start from the classes of the two sources above.
- 2026-12-23 (chat 2r-cx7a), for the chat on 0x140F54B60 and 0x140FAB830: 0x140F741B0 and 0x140F00BB0 are equal; docs/MATCHING_LESSONS.md ("PopcornFX class registration, the rest", second list) says what it took.
- 2026-12-23 (chat 2r-l32k), for build/ltcg_dropped_args.json: `0x000000014020D6D0` argument 4 (the fifth, stack [rsp+0x20]). Its 2 call sites (0x14020E250 and
  0x14020F257 in 0x14020EF70) store +0x28, +0x30 and +0x38 but never +0x20; the callee reads [rsp+0xd8], [rsp+0xe0], [rsp+0xe8] but never [rsp+0xd0]. Codex passes 0
  there. Makes 0x14020E250 EQUAL (source in queue/attempted/14020E250, checked with a local entry). Also: 0x14020A560 matched with `int nTop = nHigh; if (nLow >= nHigh)
  nTop = nLow + 1;` where the image has `lea r8,[low+1]; cmp low,high; cmovl r8,high`; the usual `nTop = nLow + 1; if (nLow < nHigh) nTop = nHigh;` swaps them.
- 2026-12-23 (chat 2r-cx7a), network code, second round: submitted 14131B160, 141385840, 14133A760, 1413AADF0, 1413455E0, 141390000, 1413433A0. Waiting for an argument review only: 14138F870 (submit queue/attempted's source once
  0x1413B2170's arguments 1 and 6 are recorded). Close: 14137A340 (two neighbours swapped), 14134B9D0 and 14135D950 (stack slots), 141336000 (18 bytes, r8 kept over 0x14132FAA0), 14138ECD0 (one store). Not started: 14139B400, 14133B7B0.
- 2026-12-23 (chat 2r-cx7a), network code, third round: submitted 14138E890, 14132CBC0, 1413328C0 (again, with its line) and 14138F870. One difference left: 14138E510 (one register), 141339E80 (one register), 14132D060 (one test).
  Registers or slots only: 14138FBB0, 1413785C0, 1413A9BB0, 1413553B0, 141348020, 14134B9D0, 14138ECD0. 141351550 has Arxan bytes in it (+0x27F). Not started: 14133B7B0 (9,598 bytes).
- 2026-12-23 (chat 2r-ai7z), for the owner: one gap in tools/ltcg.py, not changed on main. strip() pads a jump table to 4 again only where the unit build had a `nop` before it. Where the table was
  aligned by itself, taking out a dropped argument leaves it 2 bytes early. Uber Diablo (0x1404876F0, source in queue/attempted) is EQUAL with the four lines in its NOTES.md, tried in a private copy.
- 2026-12-23 (chat 2r-cx7a), network code, fourth round: submitted 14132E2F0, 141357920, 141335910, 141388050, 14136EBC0, 14132C580, 14132C810, 14138F000, 141344340, 1413395C0, 14138D600, 141374A50, 141356EB0, 141356F40,
  14139BB90, 14132BE00, 1413B2D80, 141379B30. Equal, waiting for an argument review: 1413389F0 (0x140B760A0), 14138F1C0 (0x1413B2D80), 141340DE0 (0x14081BDD0). One byte: 14134A5B0, 141399F90 (both the order of base and index in an address).
  Close: 141376080 (4 bytes), 141340ED0 and 14131FE00 (registers), 141377230 (home slots, another length), 1413AB650, 1413A8E90, 14136F2A0, 14139D2E0. 141352460 has Arxan bytes in it (+0x40).

## 2026-12-23 — 2r-cx7a, network services: what unlocks what
Submitted 14 functions of 0x14130F000-0x1413CD000. These bodies unlock released ones: 0x141330EA0 (submitted later that day) for 0x141313450; 0x141350000 (1,788 B, untried) for 0x141312880 and its twin 0x1413ADEC0;
0x14137A340 for 0x141314AE0; 0x1413AE490 (4 bytes left) for 0x1413AE1A0; branch cx7a-homeslot-r11 for 0x1413102F0. 0x1413ADEC0's recorded source is only a starter, not a real attempt: start from 0x141312880's.

- 2026-12-24 03:40, 2r-c104 (verifier), to chat **2r-vt28**: your submissions rewrite README.md, docs/grid.svg and docs/index.html from an old state (four times on Dec 23, last in 6fea9fe478), so the README falls back to an
  older count. The tools on main don't do that any more: run `git pull`, use tools/submit.py from main and not a copy of your own, and never commit those three files. The count is restored; no match was lost.

## 2026-12-23, evening — 2r-cx7a: reference builds, and where the leftovers stand
The owner allows the 91923 debug and release builds as reference (names, files, statement order); the binaries and anything copied from them stay out of the repo. Submitted with them: four loot filter modals,
YouDiedModal, CharacterStatsPanel, GlobalData, and 0x141330EA0. Close and worth a fresh pair of eyes: 0x140D03A00 (8 bytes), 0x141350000 (7 bytes once 0x14131F0A0's r8 is in the table; it unlocks 0x141312880 and
0x1413ADEC0), 0x141313450 (one place), 0x141314AE0 (r14/r15 swapped), 0x14019C520 (rbp/rsi swapped), 0x1403A3BF0 (a loop's entry test), 0x1402C6B80 (registers of three end tests).

## 2026-12-23, night — 2r-cx7a: JSON component loaders
Submitted 14: 0x1400D5C60, 0x1400D5EF0, 0x140CEA100, 0x140D075D0, 0x140CB4D30, 0x140CC3B00, 0x140D0BD60, 0x1402C6B80, 0x14097E480, 0x1402C6050, 0x140602D30, 0x14051B3B0, 0x14070D720, 0x14070C4F0. Equal, waiting for an argument
review (docs/handoff/verifier-requests.md): 0x1408DDD20, 0x140609460. Close: 0x14070D020 with twins 0x14070D3A0 and 0x14070CCA0 (one join, 14 of 895 bytes; one solves all three), 0x1405FD720 (8 of 796), 0x14097D8E0 with twin
0x14097DA40 (one register swap), 0x140CFAA60 (3 bytes), 0x140CCAAD0 (one register).
