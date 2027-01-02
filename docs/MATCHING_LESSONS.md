# Matching lessons

What contributors have learned about reproducing the image's bytes, newest first within each section, with the VAs
that showed it. Add yours through your submission's or release's NOTES.md.

## Build 95032 (this repo)

- **Allocate-and-construct with the null tail `xor ecx,ecx; mov eax,ecx` (229 functions, ~24.8 KB).** The object
  stays in rax and the failed-allocation path zeroes ecx and copies it only when the source is
  `return new (GetAllocator()->Allocate(N, A)) T;` (a noexcept placement `operator new`, an inline constructor that
  stores in the original order) AND the object has at least one member written as single bytes. With only dword and
  qword members MSVC keeps the object in rcx and adds `mov rax,rcx`. The verifier ruled the byte member true to source
  (most likely a bool or flag bytes). Which member: each dword store (and an unaligned qword) as four or eight
  `unsigned char`s (0x1411A3210, 0x1406E78A0); or dwords as bytes and unaligned qwords as two `unsigned int`s
  (0x1411FD260); with only qword stores, the last qword as `unsigned char[8]` cleared in a loop (0x1406AE590) or as four
  `unsigned char`s and an `unsigned int` (0x141138400, 0x20-byte objects). `contrib/families/alloc_null.py` generates
  every form and `contrib/families/run.sh` tries them in turn. Six members also store a non-zero immediate. 0x14119F5C0 matched
  with form b and the value split across the byte members. The other five (0x1411620D0, 0x14116E810, 0x1411E3F80,
  0x1411EF760, 0x141236280) are open: in every form we tried, MSVC hoists the immediate store above the vtable store,
  where the original keeps it last.
- **No `__report_rangecheckfailure` in the original** (0x141063220): writing `buf[n] = 0` into a local array
  makes ours range-check it. Writing the characters through a pointer parameter of an inline helper removes the
  check, and an `int` counter there gives the original's 64-bit write index plus 32-bit count.
- **Member arrays with destructors** (0x1407EE570): the end-pointer, 64-bit countdown loop comes from the
  compiler destroying a member array (`Buffer a[3];` with a `__forceinline` destructor calling the verified free
  function) in a real `~Class()`; a hand-written reverse loop gives `dec`/`test`.
- **Heaps** (0x140ADE460): not MSVC's `std::push_heap` (it compares counts, ours bytes): a hand-written
  promote with the comparator as a by-value function object and the value by `const&` matched.
- **Dropped stack arguments** (0x14046C960, 0x1404663C0): a frame 0x10 larger than ours with locals shifted up one
  slot, and no store to `[rsp+0x20]`, means a callee's fifth argument was dropped by LTCG. PLAYERPETS_IteratePets
  (0x140365260) takes 93847's fifth `bool` (12 of 13 sites never store it); declare and pass it, and match.py removes
  the store (manual entry in build/ltcg_dropped_args.json). Check a callee's sites for `[rsp+0x20]` stores before
  adding another entry.
- **Assert message strip vs branch size** (0x1403437B0, tool limit): when our two extra `lea rdx, ""` push a branch
  target past 127 bytes, our jump is near where the original's is short; stripping the leas does not re-encode it,
  so a later alignment nop differs. Source correct; needs a match.py fix.
- **The engine string returned through a ternary** (`return p ? String(p->GetName()) : String();`, 0x140751760):
  use the tree's `String_00000001407529B0` with `Assign` marked at 0x140752A90 and inline constructors, move
  (memcpy then reset to empty) and destructor. The destructor must also reset nSize/nCapacity/aBuffer[0] after the
  free, as the STL's `_Tidy_deallocate` does: without those dead stores MSVC keeps the two temporaries' destroy flags
  in one bitmask (271 bytes); with them it keeps two flag registers like the original (EQUAL).
- **Path tests written as an inline strncmp loop** (0x1408933F0): compare `int`s from `unsigned char`, and set the
  flag before the search and change it on a hit (`b = 0; for (...) if (!cmp) { b = 1; break; }`); a `Contains()`
  helper returning bool is 8 bytes short.
- **Toolchain.** Same compiler as Iblis-Resurrected's 93847: the Rich header names cl 19.28.29914 (VS2019 16.9);
  cl 19.28.29924 (the 16.9 toolset Microsoft still ships) reproduces it. Flags `/O2 /Gy /GS`, compiled per unit with
  `/c` (no /GL), and still byte-equal. 0x140237CA0.
- **LTCG.** 3,238 of the image's C++ objects are LTCG objects (Rich prodid 265, Utc1900_LTCG_CPP): Blizzard compiled
  with /GL and linked with /LTCG, so the code was generated at link time with the whole program in view. What that
  changes for a candidate:
  - **Cross-file inlining.** A small callee from another file is inlined. Where Codex calls a function and the
    original has no call, define that callee `inline` in the unit with its real body and say so in a comment.
    `UNITS_GetRoom` 0x140237CA0: `PATH_GetRoom` (Path.cpp) inlined into Units.cpp, EQUAL with an `inline` definition.
    `tools/codex_convert.py` brings such bodies along from any Codex file.
  - Expect, and record here when seen: constants propagated from another file's globals, callees known not to return
    or not to throw, functions specialised for one caller. A release reason that names one of these helps the next
    agent more than "scheduling".
- **Retail asserts.** `D2_ASSERT(expr)` is `if (!(expr)) { FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0);
  exit(-1); }` (`Source/Include/D2Assert.h`): 1.14d's assert with an error category added and the line dropped (0).
  `FOG_GetReturnAddress` (0x14074FF70) is a real function, `mov rax,[rsp]; ret`, called first; `exit` (0x1414E7F88) is
  the C runtime's, noreturn, so an `int3` follows the call. No `#line`, no lambda. 0x140237CA0.
- **Pointers at the runtime base.** The image's absolute pointers (.rdata vtables and tables, the TLS directory) hold
  `0x7FF76C4C0000 + RVA` (the base it was loaded at), not `0x140000000 + RVA`; `match.py` translates them
  (`image.runtime_base` in build/config.json). Code is RIP-relative and unaffected.
- **Thread-safe statics.** `_Init_thread_header/footer` at 0x1414DFC8C/0x1414DFC2C; `_Init_thread_epoch` is TLS
  offset 0x18 (known_symbols). The stack cookie is `__security_cookie` 0x14189C178.
- **Thread-safe statics were profile-optimised (PGO).** In the retail exe LTCG folded `_tls_index` to 0
  (`mov rcx, [rax]`, no `mov ecx, [_tls_index]`), and the profile put each guard's initialiser inline on the
  fall-through (`cmp [$TSS0], eax ; jle skip`), where a unit puts it at the end (`jg init ... jmp back`). When the
  initialiser ends the function, the original also copies the epilogue and tail-calls `_Init_thread_footer`.
  `match.py` makes those changes to our object itself after a plain compare fails (`tools/pgo.py`) and says so
  (`PGO: ...`): write the static as Blizzard did (`static int s_nId = g_Counter++;`). Verified on the 96-byte type-id
  family (0x140685A50, 402 of 402), on 0x1405EC990 (a static object with a constructor and destructor) and on
  0x140CD1E70 (`static Panel s; return &s;`, where the initialiser returns through `mov rax, rbx`: the compiler
  makes that itself).
- **Open family: type-erased value casts** (50 open, 219 bytes each; 0x140848840 tried by lane 1, best 1 byte short
  in a 0x60 frame). `if (!v->pInfo) return 0;` then the target type's descriptor (0x140818AF0 and kin), and if the held
  type's id equals the target's: zero a {int, int, {ptr, size}} info, `v->pfnManager(8, v, &info)`, compare its id with
  the type id function's second call, and return `v->pfnManager(4, v, 0)` or 0; otherwise copy the target info by
  value into 0x1404DA400, and tail-call the found link's converter (+0x18) on `v->pfnManager(4, v, 0)`. The original
  reads the descriptor's first qword and shifts it for the id, stores only the info's last qword early, shares one
  stack slot between the early copy, the zeroed info and the by-value copy, and loads the manager into rax before the
  op-4 calls. Tried: separate locals, one reused local, a by-value inline helper for the search, a split TypeId
  member, user copy constructors (these drop the early store entirely).
- **A construct loop's pointer bias follows the element constructor's second store** (0x140B94D40): the loop keeps
  `rcx = element + B` and stores at `[rcx - B]`, `[rcx - B + 8]`... MSVC picks B from the member written right
  after the vtable. `lea rcx,[rax+0x14]` came from `{q08; int n10; int n14; ...}` with the constructor writing
  `n08`, then `n14`, then `n10` (the two ints still merge into one qword store).
- **A tagged callable's "on the heap" bit tested as `test byte ptr [rcx], 1`** (0x1410A3260): a one-bit bitfield in
  a union with the tagged word (`unsigned char bOnHeap : 1`), and `p = this; if (bOnHeap) p = word & ~1`. Testing
  the word itself loads it first and gives `and al,1; cmove`.
- **A comparison helper returning a small struct copies it once more** (`mov rax,[rsp]; mov [rsp],rax`) unless the
  struct has a constructor and the helper returns `Mask(x, y)` (0x140789E60).
- **A protobuf 2.x sub-message built by a mutable getter** (0x1411A1CF0): copy 0x14005FFF0's shape (vtable, an
  UnknownFieldSet with a ctor at +8, `aHasBits[1]` at +0x10, cached size at +0x14, then the fields) with
  `SharedCtor()` doing the empty-string call, a local for the empty string, the field zeroing and last a
  `memset(aHasBits, 0, sizeof(aHasBits))`. That memset is the late `xor eax,eax; mov [rbx+0x10],eax`; fields at
  +0x18/+0x1C zeroed separately merge into the original's `mov qword ptr [rbx+0x14],0` with the cached size.
- **A protobuf message's ByteSize** (vtable slot 8): `python tools/pbsize.py <VA> --try` drafts it as protoc 2.6.1
  writes it, from the class in the verified parser's unit (slot 7), and compares it. Include
  `google/protobuf/wire_format_ltcg.h`: ComputeUnknownFieldsSize, VarintSize64 and UnknownFieldSet::field_count stay
  out of line in the image, but LTCG knew they leave r8-r11 alone (a ByteSize keeps its total in r8 across them),
  which our compiler knows only of a function with internal linkage defined in the unit; the header defines them so,
  with their addresses, and each compares equal. A message field is sized by its type's ByteSize, called directly
  (or by an out-of-line `MessageSizeNoVirtual<T>`, declared as an explicit specialization with its address), and
  read through `default_instance_`. With two
  or more message fields the image reads `default_instance_` once ahead of the has-bit tests (LTCG knew no ByteSize
  writes it): read it into a local there and pass it to the accessors (0x1406C75F0; pbsize does it). A type sized
  inline at two sites needs a `__forceinline` specialization of MessageSizeNoVirtual, or our inliner keeps one site
  a call. A value kept in r9-r11 across an out-of-line MessageSizeNoVirtual: define that specialization's body in an
  unnamed namespace as `__declspec(noinline)` and call it from an inline specialization (0x141192370; see "A value
  kept in r8-r11 across a call"). A sub-message ByteSize LTCG inlined whole: a `__forceinline` ByteSize on the
  sub-message class and `LengthDelimitedSize(field().Sub::ByteSize())` (0x1411A92F0, 0x1406A6760).
- **A 4x4 float loop that keeps the outer loop** (0x140F88D00, matrix subtract): nested `for` loops with `unsigned
  int` counters unroll only the inner one, with the original's base/index order; `int` counters swap the SIB
  operands, and a flat 16-float loop is vectorised with an alias check.
- **A callee-saved register saved but never used** (0x14147EE30, the map node copy): the original saves rbx and
  restores it without touching it, and the other values sit one register later (rsi, rdi, r14). An inlined member
  call made the difference: copying the node's key and value through `pNode->tPair.CopyFrom(pSource->tPair)`
  (a `__forceinline` member) gives that this-pointer its own register, which is folded away after allocation. Plain
  statements, or placement new (which adds a null test), do not.
- **A switch's jump table after the PGO move** (owner-approved matcher change, 2026-12-22): when tools/pgo.py moves a
  static's initialiser inline, the function gets shorter and the jump table that follows the code (a static `$LNnn`
  label) used to land wherever the code ended (0xFF instead of 0x100). The pass now treats the table as data and puts
  it at the next 4-byte boundary, padded with 0x90 as the image has it (`ret; nop` then the table). Every code,
  padding and table byte is still compared. 0x1407CAEE0, 0x140858840, 0x14085A210, 0x140855DA0, 0x1407CA2A0 (EnTT
  `basic_any` managers with an inline type index).
- **Loop padding and unwind entries after the PGO move** (owner-approved matcher change, 2026-12-22): two effects of moving a
  static's initialiser inline that tools/pgo.py now follows. (1) A loop head with no padding in the unit build (it landed on 16
  bytes, or needed too many) is padded to 16 bytes at its new place when that takes at most 11 bytes; match.py tries this only after
  the plain layout differs. (2) An initialiser that had its own `.pdata` entry only because it stood away from the code whose saves it
  shares loses that entry when it lands inside a region with the same saved registers. Code and padding bytes are still all
  compared, and so are the remaining unwind entries. 0x140660030, 0x1405E6730.
- **More shapes of the static guard** (owner-approved matcher change, 2026-12-22, chat 2r-m14k; the first two were also worked out by chat 2r-5fe7): after the
  plain PGO layout differs, match.py also tries (1) loop heads padded by the compiler's own rule (`_pad_bytes` in tools/ltcg.py: a head stays when at least 8
  bytes and its first instructions fit before the next line; 0x140161690, 0x140621DF0, 0x1404B9540, 0x1401A53C0); (2) the guard read's scratch registers as
  the original has them (`mov edx, 18h ; mov rcx, [rax]` where ours comes out as ecx and rdx, or the epoch in edx), only where each register is free there
  (0x14075BE60, 0x14002DC50, the typed lookup 0x140F42A60 and seven copies); (3) `jg INIT ; jmp L ; C:` as `jle L ; INIT ; C:` (0x14075BF80); (4)
  tools/tlssched.py also puts saved parameters that stand between the TLS read and the epoch load in the image's order (0x140ADE520, 0x1405E0E30). The
  profile build of the sources (tools/pgodiag.py) shows the same shapes. An initialiser also shares the unwind entry around it when both restore the same
  registers, however their chains are cut (0x1401562B0). If your note says "waits for pgo.py", judge your source again.
- **`lea rdi, [__ImageBase]` shared by two table reads** (0x140138180): write the element's address at each use (`f(&g_aTable[n]); g(&g_aTable[n]);`). A local pointer to
  the element gives `imul ; lea rax, [table] ; add` and no image base.
- **Counted references are `std::atomic<int>`, not `volatile long` with `_Interlocked...`** (0x140F3F290, 0x140E7B850): `++p->nRefs` and
  `p->nRefs-- == 1` give the same `lock inc` and `lock xadd`, but the operands own home slots, so the register saves and locals move to
  where the image has them (pushes instead of home-slot saves, a larger frame). Try it wherever only saves and home slots differ
  around an inlined AddRef or Release.
- **An all-zero static whose zeroing the compiler drops** (0x140076910, 0x140660030): the image stores the zeros inside the guard, ours
  turns them into constant initialisation. Declare the object `extern` and use a static `Init` struct whose constructor clears it and
  calls `atexit` with the teardown. A loop over the qwords keeps separate 8-byte stores.
- **Split unwind data from PGO shrink-wrapping** (owner-approved matcher change, 2026-12-19): where the profile moved a
  static's initialiser inline and the initialiser saves a register (`mov [rsp+0x30], rbx` inside the block), the
  retail build gives the function a root `.pdata` entry plus chained ones (the save's block, then a code-less tail);
  our compile has one entry whose prolog reaches the save. `match.py` accepts that (`split unwind accepted`) when the
  root's codes equal ours inside its prolog, the chained entries chain to the root, and the remaining codes agree.
  First used on the type-descriptor accessors (0x1404D6870; `static Object s; return &s;` with an inline type-info
  getter calling 0x1404D9B70 twice).
- **A handle built as `movsx eax,word [entry]; movzx ebp,ax; shl ebx,16; or ebp,ebx`** (a short serial and an index):
  a union of two 16-bit bitfields (`unsigned nSerial:16; unsigned nIndex:16;` over an `int`), serial set first.
  MAKELONG, masks, casts and inline helpers all give a single `movzx` (0x14075E7B0, the entry-pool allocator).
- **Leaf functions** (no `.pdata`) are in `build/functions.json` as found from call sites (1,521): their length is
  decoded, not recorded, so a leaf that ends in a jump table or padding may be measured short. Tell the owner.

### C++ exception handling: `// iblis: eh:sc` (0x140AA0320)

Functions whose unwind data names `__CxxFrameHandler3/4` or `__GSHandlerCheck_EH/EH4` were compiled with /EH. A unit
that declares `// iblis: eh:sc` on a line of its own is compiled with /EHsc (toolchain.eh_models in
build/config.json), and match.py compares the `$ip2state$` and `$cppxdata$` tables it makes against the image's.

- Most of these have no try at all. A destructor is implicitly noexcept, so under /EH it gets a frame that calls
  std::terminate if anything it calls throws: that frame is the handler, and the `nop` after the last call is its
  ip-to-state boundary. Write the destructor plainly.
- The ip2state table starts at the first call the compiler thinks may throw. LTCG knew across modules which callees
  cannot throw, so when ours starts earlier than the original's (0x20 against 0x3c in 0x140AA0320: the allocator
  getter's call against the virtual Free), declare the earlier callee `noexcept`.
- 0x140AA0320 (`if (nCapacity >= 0) GetAllocator_140B3AC60()->Free(pData);` in a destructor, pData read into a local
  before the call) matched all 41 bytes and both tables this way on the third compile.

### /EHa, and catch funclets (0x140B45EA0)

- **The model is in the tables.** The first byte of a function's FH4 FuncInfo has an EHs bit (built with /EHs or
  /EHsc) and a NoExcept bit. 290 game functions have EHs set (Storm, the STL locale code, jsoncpp): `eh:sc`. 13 have
  it clear (the C++/WinRT code around 0x140B30000..0x1414B0000): `eh:a`, the model Codex found for classic Fog. 55
  have NoExcept. brief.py reads both and says which to declare. Under the wrong model the handler map's flags differ
  (with /EHsc a `catch (...)` gets an adjectives field /EHa does not write), and the compare then reads a funclet
  address from the wrong bytes ("would sit at ..., outside the image").
- **Funclets are compared through the parent.** The catch block's code is a funclet (`?catch$0@?0??Parent...`) the
  linker puts in .text$x (0x14151AF70..0x1415AD27x); the handler map holds its RVA, so match.py compares it there and
  lists it in functions_verified. Write the try/catch as it was; there is nothing to mark.
- 0x140B45EA0 is the C++/WinRT ABI wrapper: `try { call(); return 0; } catch (...) { return to_hresult().value; }`.
  winrt::hresult has a constructor, so it comes back through a hidden pointer (`lea rcx, [rbp+0x48]` in the
  funclet); a plain struct comes back in eax. The three unused parameters put the result in the fourth home slot
  (`[rsp+0x48]`), where the original keeps it. Not noexcept (its tables say so): declaring it noexcept gives the
  catch funclet a terminate frame of its own. 0x140B46050 shares the same funclet (identical code folding).

## Inherited from Iblis-Resurrected (build 93847)

Everything below was learned on Iblis-Resurrected's D2RLoader image of build 93847: the same compiler and mostly the
same code, but a different build (no LTCG, full asserts with file and line), so **its VAs do not apply here** and its
D2RLoader and assert-lambda notes are moot. The compiler lessons (stack cookies, jump tables, switch slots, C++17 for
game code, operators, EnTT) still hold.


## Toolchain and flags

- The image is MSVC 19.28.29914 (VS2019 16.9) x64, linker 14.28, **no LTCG** (Rich header: ~3,000 plain C++
  objects, none built with /GL). Each source file compiles on its own, so function-by-function matching works.
  The retail 3.4 `D2R.exe` is a different build with LTCG.
- cl 19.28.29924 (the 16.9 toolset Microsoft still ships) has reproduced every function tried.
- Flags: `/O2 /Gy /GS`. /GS is on: about 13,700 functions carry the stack cookie prologue
  (`mov rax,[__security_cookie]; xor rax,rsp`). `__security_cookie` is pre-marked in `build/config.json`.

## The Microsoft runtime

- 995 functions of the statically linked C/C++ runtime (`libucrt`, `libcpmt`, `libvcruntime`, `libcmt`,
  `libconcrt` of the v14.28 toolset) were found by identity (`tools/library_identity.py`,
  `build/library_functions.json`). They are library code, grey on the grid, never claimed. A call to one of them
  (`memset`, `__security_check_cookie`, `std::` helpers) needs no marker: match.py resolves it by symbol name, and
  the brief says "runtime ... (no marker needed)".
- The identification is conservative (unique matches between runtime neighbours only), so some runtime functions
  are still in the queue. If a brief looks like library code (no game structs, CRT-style names in the hints), say so
  in a park reason and move on.

## Constructs the matcher handles (each verified on a real function)

- **Stack cookie (/GS)**, about 13,700 functions: write the function normally (a local struct or buffer with an
  array is what triggers it). `__security_cookie`, `__security_check_cookie` and the unwind handler
  `__GSHandlerCheck` are pre-marked in `build/config.json`. 0x14012D1F0 (a 17-byte packet copied to the stack).
- **Imports**: declare the API yourself, e.g. `extern "C" __declspec(dllimport) short __stdcall GetKeyState(int);`
  (no marker); match.py checks the import by name. 0x14120A100.
- **Jump tables**: write the `switch`; the table after the code and its targets are compared automatically. MSVC
  builds the table even when every case does the same thing, if the source lists them as separate cases.
  0x1403741C0 (six item qualities, all `return 1`).
- **Globals addressed through `__ImageBase`** (`[rax + rcx + 0x2A8D010]` with rcx = image base): declare the array
  with its marker as usual. A loop writing it gets a compiler-made bounds check calling `__report_rangecheckfailure`
  (pre-marked). 0x14016BB80.
- **Float and double constants** are the compiler's own `__real@` literals: write the number (`1.0f`), no marker.
  The brief shows the value. 0x1401E6750.
- **Split unwind data**: MSVC often describes one function with a root unwind entry plus chained continuations
  (`UNW_FLAG_CHAININFO`), e.g. when it saves a register only on one path. match.py follows the chain: the length is
  the whole span and every entry must sit at the same offset as the original's. 0x1404B0B70 (three entries; first
  parked by Esk because the matcher stopped at the root entry, which was a tool bug, fixed).
- **C++ exception handling** is not used by game code; the ~500 functions with a C++ handler are third-party
  libraries and a few Storm functions. The brief says so; park them.
- **Bit tests**: `(GetKeyState(k) & 0x8000) != 0` gives `shr eax,15; and eax,1` with no extension of the 16-bit
  result; `>> 15` forms add a `movzx`. 0x14120A100.
- **Frame too large in a long loader (DATATBLS_*)**: when the original reuses the same stack slots for every table's
  rows vector, result and callback, give the inline expansions two shared POD vectors and one shared callback declared
  at the top of the function (no constructors; clear them with a forceinline helper), and call out-of-line loaders
  through an explicit hidden result pointer. Per-table locals or by-value returns each got their own slot (0x60 too
  big). 0x14030D600 (parked on scheduling only).
- **Stack slots of switch-case temporaries**: MSVC gives temporaries (and case-scoped locals) of different cases one
  shared slot, and then tail-merges the cases. When the original gives every case's argument its own slot (and its own
  call), declare one named local per case at the top of the enclosing block, fill it in its case, and pass it.
  0x141530100 (ladder row, parked on SIB order only). In the same function a 16-byte view passed by pointer is
  built in place only when it is a constructor-made temporary bound to a `const&` helper parameter; a by-value
  helper parameter adds a movaps copy.
- **Noreturn callees**: declare them `[[noreturn]] void f(...);   // 0x...`. With `__declspec(noreturn)` in front,
  match.py does not see the trailing marker. The std length/position errors (`std::_Xlength_error` 0x1412ACD8C,
  `std::_Xout_of_range` 0x1412ACDB0) match as `void f() { X("vector too long"); }` (0x1401D5020, 0x14125B130).
- **A leaf's listed size can stop at its first ret**: `test rcx,rcx; jne +8; xor eax,eax; ret` is the head of one
  function whose body follows (0x1402EFD00). Disassemble past the listed size before writing it.
- **`call X; nop; add rsp,0x28; ret` with no argument set up** (0x14114FF40, parked): every C++ shape compiles to a
  tail `jmp` under the fixed flags, so these are likely compiler-generated thunks; park them.
- **Dear ImGui small functions**: copy imgui's own source (MIT) and give `ImVec2`/`ImRect` their real constexpr
  constructors (`ImRect(x1,y1,x2,y2) : Min(x1,y1), Max(x2,y2)`); member-wise assignment instead changes the float
  register allocation. ImGuiWindow::MenuBarRect 0x140CD7220, CalcTypematicRepeatAmount 0x140CE6880.
- **Dynamic initializers** of a global from one call (`g = f();`) match as a plain function storing the global
  (0x14003E5A0); say in a comment that it stands for the compiler's `??__E` symbol.
- **An out-parameter local in rcx's home slot** (`lea rcx,[rsp+0x30]; call; mov rax,[rsp+0x30]`) means the function has
  no parameters (QueryPerformanceCounter 0x140A575F0, GetSystemTimeAsFileTime 0x141A60030); with one parameter the
  local lands in rdx's home (+0x38), two parameters put it at +0x40 (0x141079AA0).
  A parameter that is dead by the time the local is needed gives up its home too: `p->pSource->Get(&v)` puts `v`
  in rcx's home with one parameter (0x1410EA810).
  When the parameter is only dereferenced into the call's first argument (`SetFilePointerEx(*phFile, 0, &n, 1)`), load
  it into a named local first; written inline the out-local stays in rdx's home (0x14122B8E0).
  With all four register parameters (even unused) there is no free home slot and the local goes into the frame
  (`sub rsp,0x38; lea rcx,[rsp+0x20]`): the debug-break checks 0x1410C9B80 and 0x14141CD20 take four unused
  parameters. A bigger local record does not do it: an address-taken struct draws a /GS cookie.
- **`mov word ptr [rax+O], 0` with an immediate** is two adjacent byte stores merged (`p->bA = false; p->bB = false;`):
  a 16-bit field set to 0 compiles to `xor ecx,ecx; mov [rax+O],cx` instead (0x1400A4400). For `cond ? g : 0` done
  with `cmove`, load the global into a local after the call and zero it in an `if` (0x1400B0520).
- **Compiler-made functions with no source line** (a scalar deleting destructor `test dl,1; je; mov edx,N; call
  operator delete; mov rax,rbx`, an atexit destructor that deletes a global lock) are written as plain functions
  with the same body and a comment saying what they stand for, like the dynamic initializers (0x14007B220,
  0x141C7D180).
- **A by-value result read back through rax** (`lea rdx,[rsp+0x20]; call; mov rcx,[rax+8]; add rcx,[rax]`) is an
  explicit out-pointer call whose return value is used (`T t; T* p = Get(&t); return p->a + p->b;`); a real
  by-value return reads the local instead (0x14126DA90).
- **A large address-taken local with no /GS cookie** is a class with a user-provided constructor (even an empty
  inline one) and no array members: a plain struct or array there draws the cookie (0x140B81020).
- **A code address passed as an argument that is `mov rax,[rcx]; jmp [rax+N]`** is a vcall thunk: pass a pointer
  to the virtual member (`&Iface::VirtualK`, slot K = N/8); match.py follows the compiler's `??_9` thunk to that
  address (0x141A09260).
- **A 16-byte copy stored with `movups` to the frame and passed by address** is a named local copy of a class
  with a user constructor (`T t = p->tValue; F(&t, ...)`): a plain struct draws a /GS cookie and a by-value
  argument stores with `movaps` (0x1407CA6A0, 0x140EAE9E0).
- **A 32-bit value compared as 64 bits** (`mov edx,eax; mov eax,[rbx+8]; cmp rdx,rax`): a cast in the compare folds back to `cmp eax,[mem]`; a named `unsigned long long` local for the 32-bit result keeps the widening (0x141B515F0).
- **Register choice for a byte result is not a source lever we found**: `setne dl; add dl,0x77` versus our `al` resisted ternary, bool and char locals and an inline setter (0x141706940, parked). Likewise `__stosd` with an `int` value gives `mov eax,edx`, not the original's `movsxd rax,edx` (0x14163BDF0, parked).
- **A zeroed 16-byte local as `xor eax,eax` + two qword stores** (not `xorps` + `movdqu`): make the second member an integer, not a pointer (`void* pFirst; unsigned long long nSecond;` with a ctor zeroing both). Two pointers, or `= {}`, are merged into one SSE store (0x140C32CC0 and its siblings).
- **`X(f(), 0)` as a tail call whose original sets the constant first** (`xor edx,edx; mov rcx,rax`): name the call result in a local first (0x140677310).
- **A pointer walk over a global table that ends with `jl`** (signed) is an `int` index loop the compiler strength-reduced; a pointer loop gives `jb` (0x14011DFF0). `cmp ecx,[rax]` (3B) rather than `cmp [rax],ecx` (39) wants the parameter on the left of `==`.
- **A by-value local initialised from a 16-byte aligned constant** (`movaps xmm0,[rip+K]; movups [rsp+0x20],xmm0`) is a literal built in place (`ImVec4 c(1.0f, 0.0f, 0.0f, 1.0f)` with an inline ctor); copying from an extern constant gives `movups` (0x140037D20).
- **Thread-locals**: a zero-initialised `__declspec(thread)` definition with `_tls_index` marked compiles to the original's shape, but match.py rejects SECREL relocations (0x14123D4B0, parked); an extern thread_local adds a TLS init guard.
- **A global flag read with `mov eax,[g]; test eax,eax`** instead of `cmp dword [g],0` is a volatile/atomic read; plain `int` folds to `cmp` (0x1409FC2B0, `volatile` standing in for a likely `std::atomic<int>`).
- **Two zero stores sharing `xor eax,eax` are not always in source order**: two pointers came out reversed (`p->a = 0; p->b8 = 0;` gave `[rbx+8]` first, 0x1412120B0), a pointer and an int kept source order (0x141124060). Try both orders.
- **`if (!X(p)) return false; return Y(p);`** with a bool Y gives the bare early `ret` (al is already 0) and Y as a tail jump; a void body with the call inside the `if` lays the tail call out first (0x140AB3800).
- **Argument register order after a call** (`lea rdx,[tbl]; mov rcx,rax; movzx edx,[rbx+rdx]`): name both the call result and the table byte as locals, in that order, then call; any inline form hoists the table address or loads into rcx (0x1400DCB30).
- **`xor edx,edx; test; sete dl`** before a call means the callee's parameter is `int`, not `bool`: a `bool` parameter drops the `xor` (0x140119E90).
- **A bit-test membership check** (`cmp eax,0xb; ja; mov ecx,0xb20; bt ecx,eax`) comes from `n == 5 || n == 8 || n == 9 || n == 11`; a `switch` with those cases gives a chain of `sub`/`je` (0x1408A7000).
- **`mov rax,rcx; mov edx,K; add rcx,K-B; test rax,rax; cmove rcx,rdx`** is a downcast from a base at offset B to the derived object, then the address of the derived member at K: `&static_cast<Derived*>(pBase)->tMember` with the base second in the derived's base list (0x1415C3B00, B=0x38, K=0x1E0). An explicit `p ? p + (K-B) : (char*)K` branches.
- **An address-taken value and still a tail call afterwards** (`mov [rsp+0x38],eax; lea rdx,[rsp+0x38]; call; ...; jmp next`): it is a temporary passed to a `const T&` parameter, built with a converting ctor (`Key(p->n14)`), so its lifetime ends before the last call. A named local keeps the frame alive and the last call becomes `call` + `ret`; `(int)p->n` binds the member directly (0x140A816D0).
- **`{ &gTable, 1 }` built on the stack and passed by address** is a one-element span or initializer list: a pointer and an `int` count (0x140B7D450).
- **A tail call through a register** (`mov rdx,[rax]; mov r8,[rdx+0x18]; mov rdx,rbx; jmp r8`) rather than `jmp [r8+0x18]`: load the slot into a named function-pointer local through an explicit vtable struct, then call it (0x141B08DE0). A plain virtual call, or the explicit struct called inline, gives the memory-indirect jump.
- **A 16-byte literal local stored with `movaps`** (aligned) rather than `movups` is a 16-byte aligned type: `struct alignas(16) Color { Color(float, float, float, float); ... }` (0x1407F3890).
- **An int-to-float bit cast with `movd xmm0,eax`** (no store and reload) is `_mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(n)))`; a union or `*(float*)&n` goes through the stack. With no system headers, declare `__m128`/`__m128i` as `union __declspec(intrin_type) __declspec(align(16))` and the three intrinsics `extern "C"` (0x140ACBBD0).
- **A byte read from a home slot nothing stored to** (`movzx eax, byte ptr [rsp+0x40]` = rcx's home, then passed on the stack) is an empty tag object passed by value: `Callee(..., Tag())` with `struct Tag {};`. The compiler copies the uninitialised byte (0x141BC2570).
- **A dead `mov eax,1` that also feeds a store** (`mov eax,1; mov word [g],ax`, the zero for other stores in rcx) means the function returns 1: `g16 = 1; ...; return 1;` (0x1404049A0).
- **An assert closure byte stored from a register known to be zero** (`test rcx,rcx; jne ok; mov [rsp+0x30],cl`) is `bool b = pUnit != nullptr;` inside the null branch, not `false` (0x14034E390).
- **A function that adds 0.5 and truncates** (`addsd xmm0,[__real@3fe0...]; cvttsd2si rax`) is
  `(long long)(f() + 0.5)`; the constant needs no marker (0x14163A160).
- **A value kept in r8-r11 across a call** (`mov r10,rcx; call X; mov rax,r10`): LTCG knew X leaves that register
  alone. Reproduce it by giving X internal linkage in your unit: define X's verified body there as a
  `__declspec(noinline)` function in an unnamed namespace (or `static`), with X's address marker, and route the
  public name to it inline (a `template<>` specialization or wrapper that calls it). MSVC then uses X's real
  register usage at the call, as `wire_format_ltcg.h` does for ComputeUnknownFieldsSize. Matched this way:
  0x141192370 and 0x14119A280 (out-of-line MessageSizeNoVirtual 0x14110AD10), 0x1403D3260 (static 0x14032BC10, as
  0x1403CACC0 does), 0x1411FC530 (use the protobuf headers with wire_format_ltcg.h, not a hand declaration of
  0x1409F32A0). The verifier's rules for every unit that uses it: copy only X's verified body, with its address
  marker, so the matcher compares the copy with the game; never use it on library code; and never change the copy
  to make the caller fit.
- **Store merging**: two adjacent zero ints become one 8-byte store from a zeroed register only in the order the
  original wrote them (0x140382E30: n0, n8, nC, n4).
- **Argument move order after a getter call** (`call Get; mov edx,ebx; mov rcx,rax; jmp Set`, edx before rcx):
  keep the getter's result in a named local, `T* p = Get(); Set(p, n);`. Passing `Set(Get(), n)` directly
  emits rcx first. 0x1413800A0, the settings setters 0x1400DC730 family, 0x14079B870.
- **A struct copy whose source is loaded completely before the destination pointer** (`movups xmm1,[rax-0x28]; movups
  xmm2,[rax-0x18]; movsd xmm0,[rax-8]` and only then `mov rax,[rcx+0x38]`): copy into a named local first,
  `Entry t = pEnd[-1]; pBegin[i] = t;`. The direct assignment interleaves loads and stores (0x140508680).
- **A float's bits read with `movd eax,xmm0`** for each compare (no store to the home slot): use
  `_mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f)))` in a small inline helper, declared as in the int-to-float lesson.
  A final `ja` to a shared `xor al,al` (not `setbe`) wants `if (bits > limit) return false; return true;` (0x140776F10).
- **An unsigned index** (`mov eax,[rcx+off]` before `lea r8,[rax+rax*2]`) is an `unsigned int` member; `int` gives
  `movsxd` (0x14084F900, parked on register choice).
- **A mask picked per mode with the loads repeated in each branch** (`test; je` to its own `and; shr; ret`, the other
  branch `cmp eax,2; cmovne`): a `switch` with `case 0`, `case 2` and `default` setting a local; if/else and ternaries
  hoist the loads (0x140A68460).
- **`mov eax,K; lea ecx,[rdx+K]; cmovge eax,ecx`** (default in eax, the computed value moved in on the condition):
  write the ternary with the constant first, `v < -32 ? 32 : v + 32`; the `>=` form puts the constant in the cmov
  (0x14099ACA0).
- **`cmp r9w,cx` with the constant in the first register** (`66 44 3b c9`): put the constant on the left,
  `0x54C == nVendorId`, for every compare written that way (0x1414B1550).
- **A cookie the original lacks** on a function with a 16-byte struct local: /GS protects a local struct that holds
  no pointers. Give the struct a pointer member where the disassembly allows it (0x1401AC920: `{ void*; int; int; }`
  returned by value, then read `.nValue` from the local).
- **A 16-byte by-value argument copied as two qword moves** (not `movups`/`movaps`) has a user copy constructor
  that copies member by member (0x140AA86A0).
- **An array global's dynamic initializer** with a 4-byte element and a ctor: line 919 applies (0x140057580, 16
  elements). Hand loops never give `rdi` the pointer and `rbx` the count.
- **`add rcx,-0x20` with no null check, then members read through the old `this`** is a virtual override of a
  function that the derived class's second base declares: MSVC passes that base's address as `this`. Write the
  derived class with both bases (the first one 0x20 bytes with its vptr) and define the override (0x1409DA9F0 and
  five siblings).
- **`obj->vf1(0); call; tail jmp obj->vf2()` with the object in rbx and `this` in rdi** is an RAII guard: a small
  struct whose constructor calls the first virtual and whose destructor calls the second, around the call. A local
  pointer with explicit calls swaps rbx and rdi (0x1412F8270, 0x1412ACFA0).
- **`mov eax,[rcx+X]; shr eax,N; test al,1`** is an inline `bool HasFlag(int n) const { return (nFlags >> n) & 1; }`
  on a plain `unsigned int`; a bitfield or a literal mask gives `test byte ptr [rcx+X],mask` (0x14121ED80,
  0x1411F3C60).
- A tagged word tested in memory and then loaded (`test byte [rcx],1; je ...; mov rcx,[rcx]; and rcx,-2`): a plain
  `(w & 1) ? (T*)(w & ~1) : self` loads once and tests the register. Put a 1-bit `unsigned char` bitfield in a union
  with the word and test that (0x14074FF80).
- A frame of 0x30 around a 4-argument tail call means the callee takes a fifth argument the caller passes through
  from its own fifth parameter: declare it on both, and the jump reuses the slot (0x1407964F0).
  A member array of objects with destructors, destroyed by count with `sub rbx,size` in a loop, is the class's
  empty destructor: mark the element's destructor inside its class (0x1407EE8C0).
- `lea rbx,[rcx-20h]` used for both a call and member loads is a member object finding its owner by address
  (reinterpret_cast of `this` minus the member offset); an override through a second base or a CRTP `static_cast`
  keeps rcx or adds a null check (0x1409B9100).
- Calls through a function object with inline or heap storage (`test byte [rcx],1` on the holder, then `call [rax+8]`
  with pointers to stack copies of the arguments): write the holder's `operator()` inline with by-value parameters
  that it forwards as rvalue references, so the copies land in the home slots in the original's order; a reference
  parameter is passed as the plain address (0x1412B14A0, 0x14131D910).
- A parameter's home slot reused as an int local whose address is passed, with the whole 64-bit register spilled
  first: the parameter is an 8-byte struct passed by value and the function writes a member of it (0x1412A2180).
- A throw written out as `_CxxThrowException` loses the /GS cookie when the function itself is `[[noreturn]]`; leave
  the function unmarked (the call is already `__declspec(noreturn)`) and the cookie comes back (0x1413C4210).
- Zero stores followed by a re-read of the same flags, each store using a fresh `xor eax,eax`: the source zeroed
  members with `memset` (declare it and `#pragma intrinsic(memset)`) rather than assignments (0x141357180).
- A store that must stay before the next load (zeroing a moved-from member): give the member struct a user-defined
  move `operator=`, and its owner a user `operator=`, rather than assigning fields (0x1412C4580).
- Four `movups` loads before four stores: the source copied through a local temporary (0x140F22D30).
- `__C_specific_handler` in the brief is structured exception handling (`__try`/`__except`), which the flags compile:
  the scope table names the filter funclet (often far away in .text). Read the filter to recover the `__except`
  expression; locals it touches stay in memory in the parent frame, and a comma expression such as
  `pInfo = (_EXCEPTION_POINTERS*)_exception_info(), Filter(pInfo, ...)` gives the extra stack slot. match.py
  compares the filter too (0x140AF5410: a retry loop with `++nAttempts` in the filter and `Sleep(500)` in the body).
- A pointer loop that ends with `jl` (signed) was written as an index loop (`for (int i = 0; i < 4; ++i)` over
  `&g_Array[i]`); a pointer loop gives `jb` (0x1414B0D10).
- An unsigned bit test that reloads the flags and shifts (`mov eax,[x]; shr eax,2; test al,1`) instead of
  `test byte [x],4`: `static_cast<bool>((nFlags >> 2) & 1)` (0x14137EFF0).
- A switch that maps 0..3 to themselves with an explicit `test ecx,ecx; je` before the subtractions has a real
  `case 0:` (0x140B871B0).
- **A struct result with a /GS cookie** (`lea rcx,[rsp+0x20]; call; movups xmm0,[rax]` then a copy to an out pointer):
  declare the callee as filling an out pointer and returning it (`T* Get(T* pOut, float f)`), and write
  `T tValue; *pResult = *Get(&tValue, f);`. A by-value return copied into a named local gives no cookie
  (0x140FD1480, 0x140FBB310).
- Two ints copied as `mov edx,[b]; mov eax,[a]; mov [x],eax; mov [y],edx` (both loads first, second one first): an inline
  setter taking both values (`SetCoord(p, nX, nY)`) or a local for the second (0x140F22CD0).
- Try ideas with `match.py <VA> --scratch`: the same compile and comparison, not logged as an attempt.

## Asserts

- Two asserts in one function work the same way: one `#line` before each. 0x1403741C0 (Items.cpp 455 and 462).

- `D2_ASSERT(expr)` in `Source/Include/D2Assert.h` reproduces D2R's assert exactly: on failure it calls a per-site
  lambda declared with `(...)`, which passes a static record `{file, line, "", "Assertion Failed"}` to the shared
  reporter at 0x140075FF0 and returns whether to break. Recognise it in disassembly as
  `mov byte [rsp+..], cl; lea rcx,[rsp+..]; call <lambda>; test al,al; je; int3`.
- The record's file and line are the original `__FILE__` and `__LINE__`: the brief decodes them. Reproduce them with
  `#line <line> "<file>"` right before the `D2_ASSERT`. Matched: 0x14048FF00 (SUnit.cpp 2520), 0x14034B440
  (Units.cpp 2179).
- The lambda and the record get their own addresses; `match.py` compares them automatically, and a verified match
  turns the lambda green too.

## Starting from Iblis-Codex

- Iblis-Codex's sources are verified against 1.14d's bytes, so they carry the statement order, temporaries and
  loop shapes the compiler was given; D2MOO's carry the meaning. Prefer Codex's body when the brief shows one.
- Converting a body: Codex writes `D2_ASSERT(expr, line)` with the 1.14d line; here it is
  `#line <D2R line> "<file>"` (from the brief's Asserts) then `D2_ASSERT(expr)`. D2R usually has more asserts than
  1.14d: add the ones the brief lists. Drop `__stdcall`/`__fastcall`/`__thiscall`. Re-derive every struct offset
  from the disassembly; Codex's headers are x86. Replace each Codex callee marker with the D2R address (the brief
  lists the callees already paired).
- `tools/codex_convert.py <VA>` does that conversion mechanically. It turns asserts into `#line` + `D2_ASSERT`,
  adds the parameter null checks D2R added (read from the disassembly), and declares callees and globals with their
  D2R addresses. It brings along same-file helpers D2R inlined, copies Codex's structs made x64 (pointers widen, the
  memory pool is gone), and moves struct members to the offsets the disassembly shows. A draft that is not EQUAL
  usually fails on something specific (a renamed callee, an argument D2R added such as the data-table flag), and
  that is where to look.
- What D2R changed in the classic code, as the converter now applies it:
  - **No memory pools.** Pool parameters and the arguments passed to them are gone (`SKILLS_AllocSkillList(pGame->
    pMemoryPool)` has no argument).
  - **Two data-table sets.** D2R keeps a client set and a server set. Record getters take the set first:
    `ITEMS_GetItemStatCostTxtRecord(nDataFlag, nStatId)` at 0x1402D9730 passes it on to the data-table getter
    0x140300A90. The set comes from the unit, through 0x14034A0E0 (it reads unit +0x1BD), or from the game,
    `D2GameStrc` +0x106. D2R reads the unit's set into a local first:
    `const unsigned char nDataFlag = ...;`. Passing the call straight in as an argument swaps two instructions
    (0x1402F48C0 and 0x1402F5020 matched only with the local).
  - **Accessors.** Some unit members are read through functions, e.g. `UNITS_GetStatListEx(pUnit)` at 0x14034B870
    where 1.14d read `pUnit->pStatListEx`.
  - **Asserts on guards.** Where 1.14d had `if (!p) return 0;`, D2R often has `D2_ASSERT(p);` right before it. The
    compiler folds the two into the shape the brief shows.
- D2R removed the memory-pool pointer from most structs: with it gone, Codex's `D2UnitStrc` lands `pDynamicPath` at
  +0x38, which is D2R's offset.
- The pairing (`build/codex_pairs.json`, made by `tools/codex_pairs.py`) is automatic: string pairs are reliable;
  call-graph pairs are usually right but check the callees before trusting one. Function order inside a file is
  not kept between 1.14d and D2R, so neighbours are no evidence.

## Starting from D2MOO

- D2MOO's 1.14d-era source often matches D2R as is, once the struct offsets are made x64 (pointers are 8 bytes) and
  the asserts get their `#line`. `UNITS_GetRoom` (0x14034B440) matched on the first compile from D2MOO's body.
- `__stdcall` and `__fastcall` are ignored on x64; leave them out.

## Functions D2RLoader changed

- The image carries D2RLoader's changes (`build/loader_patches.json`, rebuilt by `tools/loader_patches.py`). Most
  are D2RCore's "wide stats" (97 of the 103 entry hooks are `Wide*` functions), its string table
  (`ResolveNamespacedStringKey` takes 1,217 redirected calls) and its Excel loader. Inline patches often widen a
  byte field to a word (`cmp byte [..]` became `cmp word [..]` in a code cave).
- `STATLIST_SetStatIfListIsValid` (0x1402F7C00): D2RLoader overwrote the first 10 bytes with a jump to
  `SetWideListStat`. D2MOO's body with D2R's extra 16-bit argument compiled to `test rcx,rcx; je; movzx eax, word
  [rsp+28h]`, exactly 10 bytes, and the remaining 11 matched; the `je` lands on the function's `ret` only if every
  byte before it has the right length. Restored and verified.
- In-place width patches (`prefix_nop`, suspected, 487 sites): D2RLoader overwrote a 16-bit operand-size prefix
  `66` with `90`, widening a store or compare to 32 bits. 0x14051EDE0: Esk's source gave `66 89 5C 24 20`
  (`mov word [rsp+20h], bx`), the image has `90 89 5C 24 20`; everything else equal. Found by shape (a lone nop
  before a 32-bit operation, not at a loop-head alignment), so match.py accepts only exactly `66` there.
- Leaf functions (no unwind entry) have estimated lengths in `build/functions.json`; the match decides. `match.py`
  checks that the original has padding or another function right after your last byte.

## What the parks so far have in common

Fourteen parks, all from SkillWar.cpp (the Warlock), as of 2026-11-27. They fall into four groups:

- **Register allocation and statement order** (most of them: 0x14051E310, 0x14051FDA0, 0x140521750, 0x1405227B0,
  0x140522E70 and others). The function's size matches or is within a few bytes, and a few bytes differ in which
  register holds what, or which of two loads comes first. Levers that have worked elsewhere: the order of
  independent statements, a temporary that dies before a call rather than after, `int` versus `unsigned` on the
  value that differs, and early return versus `if/else`.
- **Callables and type erasure** (0x14051EF90, 0x140522530 and the pet-registration ones). D2R's Warlock code passes
  lambdas through a small type-erased callable. The capture order, whether the empty state is elided and where the
  callable lives on the stack all change the bytes. Write the capture list in the order the stack slots fill.
- **Stack slots swapped** (two argument records in opposite slots): declaration order of the locals decides it.
- **"Matcher stops at the first unwind range"**: outdated. `match.py` follows chained unwind entries now.
  0x14051E380 (297 vs 292 bytes) and 0x14051E830 (458 vs 464) show their real differences today.

## D2R-only code (the new content), first batch

What came up while matching the loot filter, pets, the advanced stash, Terror Zones and the client-side Warlock
(2026-11-28):

- **`D2_VERIFY(expr, ret)`** (in D2Assert.h) is D2R's assert-and-return. Its record says "Verification Failed", and
  the function returns `ret` when the check fails (0x1401BF7C0).
- **blz's message assert** (`package_cache\blz\...\array.h`) uses a capturing lambda. The lambda passes the values
  by reference to a reporter, 0x140075BF0, that takes the record and the values. Put the `#line` on the record's own
  line inside the lambda, or `__LINE__` comes out a few lines late (0x1405D2480, 0x1405D2440).
- **A result returned by value and thrown away** (a signal's `Emit`, a set's `Insert`) shows as `lea rdx, [rsp+N]`
  before the call. Give the result type pointer members, not a `char` array: an array gets a /GS cookie the original
  doesn't have.
- **/GS:** a local struct made only of `int`s whose address is taken gets a cookie too (0x1404FEB00, 0x1402B4F40).
  With a pointer member it doesn't. A lambda closure doesn't either, but then the compiler may reorder the stores.
- **A parameter passed on by reference** is stored to its home slot (`mov [rsp+0x10], edx`) and that slot's address
  is passed. Declaring the callee with `const int&` gives exactly that.
- **No system headers** in the build. For `va_list`, declare `typedef char* va_list;` and the compiler's
  `__va_start` yourself (0x1403591E0).
- **A struct handed to a call and then a tail call:** a named local blocks the tail call while it is alive. Scope it
  in braces, or pass a temporary by `const&` (0x1402B6750).
- **The logger** 0x14123B050 is variadic: `(channel, level, file, line, format, ...)`.
- **Briefs used to cut instructions at 36 characters,** which turned `0xffffffff` into `0xffffff`. Fixed; if a
  constant looks one byte short in an old brief, regenerate the brief.
- **Register-only misses** (three parks): the same code with two callee-saved registers swapped. Declaration order,
  early returns and member functions didn't move them. Treat these as open questions, not as solved.
- Two inlined helpers that end in the same log call share one tail, and MSVC puts it in the block laid out last.
  When the original keeps it in the first block, calling the helpers does not reproduce it. Write both bodies out in
  the caller, with the shared argument read into a local first (0x1401BEFE0).
- Two copies from the same string, under a compare (the source may lie inside the buffer), are a `memmove` and a
  `memcpy`. Both resolve to 0x1412D3660, but `memmove` needs a marker. Put the `if (nLength)` inside each branch:
  with it outside, MSVC hoists the destination add into one `lea`. An inlined `strlen` behind `if (*sz) ... else 0`
  is the `or rbx,-1` loop with a `jmp` over `xor ebx,ebx` (0x1401E8B50).
- A data-table getter declared with an `int` argument makes the caller zero-extend a byte it already holds. Declare
  0x140300A90 as taking `unsigned char` (0x1405013F0).
- Fog's NarrowCast, written as `template <typename T> inline T NarrowCast(unsigned long long)`, matches every
  pet-type count check so far (0x1404FF0E0, 0x1405013F0). match.py notes its out-of-line copy as not compared.
  With two parameters, `template <T, U> T NarrowCast(U)` checking `(U)r == v && (r < T()) == (v < U())`: a signed
  source keeps the sign compare, an unsigned one (`mov ecx,ebx; cmp rcx,rbx` alone) needs the running id declared
  `unsigned long long` (0x14040CD10 signed, 0x14040C840 unsigned).
- A bc vector push with the aliasing check (the value may be in the buffer) matched once the vector's address was
  taken into a local before the call that makes the value (0x14059C890).
- A message assert (`D2_ASSERT_MSG`, reporter 0x140078E50) shows as a second `lea rdx` in the lambda. If our
  lambda is shorter than the original, look for that (0x1402CE910).
- The loot filter's int hash sets hash with MurmurHash3's fmix64. For an unsigned key, the first xor-shift folds
  away. Register choice around these sets is still open (parks 0x1401C09F0, 0x1401C0920).
- When the original sets up a call's stack arguments separately in each branch and then jumps to a shared call,
  the source made the call in each branch (two `return f(...)`). MSVC merged only the tail (0x1402B5F40).
- An inline-buffer string on the stack (bc's 0x100-byte small buffer) without a /GS cookie: write the buffer as
  `void* aBuffer[0x20]`. A char or integer array gets a cookie. Scope the string in braces so the function's last
  call can be a tail call (0x14026DA60).
- A function that seems to take no arguments, but whose assert closure byte sits in rdx's home slot: give it an
  unused first parameter. Its home slot moves the closure (0x14026DA60).
- Argument evaluation order: to get `mov r8d, 1; mov edx, ebx; mov ecx, eax` before a tail call, compute both
  values into named locals first (0x14026DA60). To call 0x1403C4860 before the skill calc it is added to, split
  `a + b` into two statements (0x1402B6300).
- A "Verification Failed" record whose failure path goes on with a null value instead of returning: the verify sits
  in a small inline helper, as `D2_VERIFY(p, nullptr)`, and the helper's null is what the caller sees (0x1402CF680).
- A closure that captures a pointer by reference shows as one more dereference (`mov rax,[rcx+0x10]; mov r14,[rax]`).
  Declare that member one pointer level deeper. The order the captures are read in decides their registers
  (0x1405D2170).
- PlayerPets' per-type loops (`for (type = 1; type < NarrowCast<int>(count); ++type)`) match as soon as each data
  set read sits where the original reads it: once into a local, or fresh on every pass (0x1404FF3B0, 0x1404FF2D0,
  0x1404FF000, 0x1404FF990).
- Tie-break comparators whose `setb` is shared: nest the equal cases (`if (a == b) { if (c == d) return k1 < k2;
  return c < d; } return a < b;`) rather than chaining `!=` tests (0x14151E5F0).
- A message assert whose lambda captures by reference and passes a value to the reporter 0x14013F820: a `[&](...)`
  lambda calling `D2_ReportAssertMessageArgs(&site, msg, value)`, with `#msg` in the record (0x1413B01A0). Its
  capture's constructor shows in match.py as an uncompared body.
- An inlined callee's `bool` result variable (`bool bResult = false; ... bResult = true; return bResult;`) shows as a
  byte register set to 1 on success. It also brings back a dead store the destructor makes (0x1401C0E00).
- When the original's argument copy sits 8 bytes lower than ours, the source built it as a named local struct
  passed by pointer. A temporary passed by value is aligned to 16 (0x1401C0E00).
- When a load and a store are in the wrong order around a flag test, writing the store into both branches can put
  them back in the original's order (0x1405D2710).
- A call to a shared header lambda (blz's vector.h:421 reserve check at 0x1402FD9F0) can't be declared as an
  outside function: the compiler then can't see that the lambda keeps no pointer to the count, and re-reads the count
  from memory. Write the lambda in source (`[&n, this](...)`, in the capture order the closure fills).
  match.py compares it at the shared address, and the count stays in a register (0x14059A210).
- blz's max is `b >= a ? b : a`. The other spellings swap the cmp or the operands of the bit-field store's xor
  (0x14059A210).
- A switch's case blocks are laid out in source order, not value order. Order the cases as the original's blocks
  run, and the jump table follows (0x1405D5AE0).
- A function that computes a value, then calls two setters with `value == 0`: the value came from an inline helper
  with early returns, and its shared `return 1` sits at the helper's end (0x14013B0C0).
- To free several arrays in a row, each behind a call to 0x140A20BB0: the helper takes the array by `const&` and reads
  it once, after the call. By value, the read moves before the call; read twice, it repeats after the next call
  (0x1404FEEC0).
- `movsx eax, word; sub eax, K; je; cmp eax, 1; jne` is a two-case `switch` on a short. A field loaded into a
  register and then compared (`mov eax, [rax+0xC]; cmp eax, 1`) is a one-case switch (0x14013AF70, 0x1413B1100).
- blz vector push_back out of line (0x1405D2E00): the reserve is inlined (`__forceinline` on the 0x14059A210
  source), the destination is taken before the in-place test, and the file's own copy of the vector.h:421 lambda
  sits at its own address.
- A "Verification Failed" whose failure path goes on to other work, without returning: the verify sits in an
  inline `bool` helper (`D2_VERIFY(cond, false); return true;`), and the caller branches on its result (0x140500FB0).
- When an inline accessor's flag test shows as `and eax, [mask]; je` instead of `test`, the accessor returns the
  masked int, not a bool (0x140500FB0).
- A call's result passed as the last argument is loaded last; when the original loads it after the other arguments
  (`mov rdx, ...` before `mov r8, rax`), put the result in a named local first (0x14030E480).
- Storm's x64 SStrPrintf: assert both pointers, `va_start`, call InternalVPrintf, `va_end` (the `mov [rsp+..], 0`),
  then assert the size_t result is `<= 0x7FFFFFFF` before returning it as int (0x14123E050).
- D2R's waypoint helpers assert an out-of-range field and then return early: `if (wField >= 112) { D2_ASSERT(wField
  < 112); return ...; }` (0x1403D6930, 0x1403D6890).
- D2R's quest active filters take the NPC id as a short (`cmp dx, ax`); Codex's int gives `cmp edx, imm` (0x14056A380).
- A medium-confidence Codex pairing can be the wrong function: 0x140349890 paired with UNITS_GetClientCoords by assert line but is D2MOO's UNITS_GetCollisionMask. Check the body's shape before adapting.
- D2R's CRT is the UCRT: `_vsnprintf` and `vsprintf` are inline wrappers that call `__local_stdio_printf_options`
  (0x140083930) and `__stdio_common_vsprintf` (0x1412DE650) with options `| 1`, returning `r < 0 ? -1 : r`. Write
  the wrapper as `__forceinline`; plain `inline` leaves one call out of line (0x14123D8F0).
- A variadic `sprintf_s`-style function that keeps the format pointer in a saved register (`mov rsi, r8`) instead of
  reloading it from its home slot routes the call through an inline `_vsprintf_s_l`-style helper that takes the
  format as a parameter and returns `r < 0 ? -1 : r`. Calling `common_vsprintf_s` (0x1414F179C, the tree's name)
  directly from the variadic body reloads the format (0x1413C0EA0).
- A clone-into (`return new (pOut) T(*this)`) that keeps `lea rbx, [rcx + 0x10]` and reads a later field as
  `[rbx + 0x48]` copies a member struct: put the copied object and the fields after it in one struct with an implicit
  copy constructor (0x140C04E50, 0x140C05090). `__assume(pOut != 0)` drops the placement-new null test.
- A field compared after a lock call as `mov eax, [..]; cmp eax, 4` (not `cmp dword ptr [..], 4`) is `volatile`;
  it also moves the object pointer into rdi and the result into rbx (0x140BB4DA0).
- An intrinsic `strlen` (declared `extern "C"`, no header) gives the `rax = -1; inc; cmp byte` loop (0x1409E8060).
- Two branches that both clear the same field: write the clear once after the if/else. Two copies make the compiler share a zero register; the original stores the known-null pointer in one branch and an immediate in the other (0x140343E30).
- An index clamp `[0, count - 1]` matches with the upper bound computed first: `nMax = count - 1; n = i > 0 ? i : 0;
  n = n < nMax ? n : nMax;` (or a `Clamp` helper in that order). Computing the bound second costs `cdqe` for
  `movsxd` (0x140373000).
- Several medium-confidence Codex pairings in Items.cpp, Dungeon.cpp and Units.cpp name the wrong function: 0x1402EF8B0
  is D2MOO's DUNGEON_FindActSpawnLocationEx, with a message assert ("Unable to find spawn location for act start").
- A 16-byte all-int struct local (a rect) draws a /GS cookie; the original had none. Returned by value from a member
  (`this` in rcx, the hidden return in rdx) and given a constructor, it gets no cookie, and the two int out-params
  land in the unused home slots as the original has them (0x140901300).
- A global the original loads once into a saved register for two calls: read it into a local at that point
  (0x140901300).
- An early return that the original keeps apart (its own `xor al; jmp`), with a callee-saved register saved only after
  it (shrink-wrapped into a home slot), means the rest of the body is an inline helper: `if (!check) return false;
  return Helper(...);`. Written flat, every `return false` merges and the register is pushed in the prologue
  (0x1403470B0). Locals read from a struct load in declaration order.
- A by-reference argument the original builds in the caller's own home slot (rcx home, `[rsp+0x30]` after
  `push; sub 0x20`) is a temporary: pass `T()` to a `const T&` parameter, with a constructor that sets only the
  fields the original stores. A named local lands in a different home slot (0x1405DA1C0, an empty optional flag).
- D2R's stat arrays are vectors. Erasing one element is an inline helper that takes the element pointer, recomputes
  its index, memcpy's the tail down (`(end - next) * sizeof` gives the `and ~7`), drops the count, and returns the
  position. Without the unused return value the registers come out permuted, with a callee-saved register pushed but
  never used (0x1402F3030). A vector insert that opens a gap returns a 24-byte result by hidden pointer
  (0x1402F9BB0).
- A loop over a fixed-size list array that the original walks with a pointer and a 32-bit counter
  (`add rsi, 8; inc ebp; cmp ebp, 0x80`): write `for (int i = 0; i < 128; ++ppList, ++i)`, pointer first. An index
  `ppList[i]` widens the counter to 64 bits (0x140490DE0, SUNIT_IterateUnitsOfType, which D2R also runs for missiles
  at list 4).
- A blz::vector indexed after a NarrowCast range check: bind `auto& v = pTables->vec;` before `v[n]` so the vector
  pointer gets its own saved register (0x14032C4A0).
- An allocation through FOG_GetAllocator's vtable compiles as the original's (mov rcx,[rax]; mov r9,[rcx+8]; mov rcx,rax; call r9) with the function loaded into a local first: `auto pfAlloc = pAllocator->pVTable->pfAlloc; pfAlloc(pAllocator, n, 16)` (0x1405D2E00, 0x1405D2260).
- **Locals in source order decide argument setup.** At 0x140217B90 the class id and the data set were each read
  into a named local (`const int nClassId = ...; const unsigned char nDataSet = ...;`) before the getter call;
  only that form put `mov edx, ebx` ahead of `movzx ecx, al`.
- **A tail call after a call that takes locals' addresses:** put the locals in their own `{ }` scope that ends before
  the tail call (0x1401B50F0); while they are in scope MSVC will not turn the last call into a `jmp`.
- **Argument order through a named local:** at 0x1401AE780 `pOwner` read into a local first put `r8` (the target)
  ahead of `rdx` (the owner).
- **Clamps written with std::min/std::max:** `Min(3, Max(1, v))` (Max as `(a < b) ? b : a`, Min as `(b < a) ? b : a`)
  gave `ecx=1; cmp; cmovg; eax=3; cmp; cmovl` at 0x140571700; the other argument orders swap registers or add a byte.
- **A push_back that returns the new element:** when the original computes `lea rax, [data + size*4]` and stores the
  value through it after the grow, the function returns `T&` (rax is the element), as at 0x14051D630.
- **A short field compared before conversion:** `test ax, ax; jle` on a `movsx` from a short means the source tested
  the short itself (`const short n = rec->w[i]; if (n > 0)`), 0x14045DF50.
- **An inlined copy of a verified function:** to reproduce an inlined call of a function verified elsewhere (here
  STATLIST_UnitGetStatValue inside STATLIST_SetUnitStat, 0x1402F7D10), copy its source as a `static __forceinline`
  helper with another name; defining the real one in the unit would duplicate its definition in the tree.
- **Position reads with the switch on the unit type:** at 0x1402AF700 the Y read (written first) took
  `switch (static_cast<int>(pTarget->dwUnitType))` and the X read `switch (pTarget->dwUnitType)` with `int nX = 0`;
  the cast decides which register holds the type. A path read into a local before PATH_FacePoint put the argument
  moves in the original order.
- **Two calls into one stat-list allocation:** `STATLIST_AllocStatList(nFlags, dwTimeout, nUnitType, nUnitGUID)`
  (no memory pool); the unit type read into a local first gives the original `mov r9d, ebx; mov r8d, eax`
  (0x1401CFF90, 0x14055EC60).
- **Locals spilled as a block (three ints stored together before a range test):** an immediately invoked lambda
  with an explicit capture list, in the order the original stores them (`[pUnit, nY, nX, nRange]() -> bool {...}()`),
  reproduced the copies at 0x140521EC0 (Death Mark); `[=]` captured them in another order.
- **`test eax, eax; je; cmp eax, 1; jne` for "player or monster":** `type == 0 || type == 1` compiles to an
  unsigned `ja`; a `switch` with `case 0: case 1: return true;` in a `__forceinline` helper keeps the two
  compares (0x140521EC0).
- **A target that is cleared when it fails the checks, and a null target that skips the clear:**
  `if (pTarget && (!ok1 || !ok2)) pTarget = nullptr;` then `if (pTarget) {...} else id = -1;` (0x140521EC0).
- **`if (call(...)) result = 1;` repeated in both arms of an if/else:** when each branch of the original tests its
  own call's result (one `cmovne`, one `je`), write the test in each branch, not once after (0x140216D20, parked on
  register allocation).
- **The ApplyRatio helper with a constant divisor:** at 0x14026CC70 the first branch is `divisor > value >> 4`
  (64-bit multiply first); the verified 0x14051EAD0 form (`<=` first) inverts the jump.
- **CmnAccess record accessors (lines 154, 169, 990) are real D2_ASSERTs:** write
  `D2_ASSERT(n >= 0 && n < pTables->tVec.size()); if (...) return nullptr; return &pTables->tVec[n];` with a
  `BlzVector<Row>::operator[]` whose index check is the `[&n, this]` lambda of line 459 (0x14026CC70, parked on
  register allocation). MonStats -> MonStats2 is one inline accessor: the MonStats row is not null-tested.
- **A dead `mov r8, rax` after a call:** the value is the third argument of a later call that needs no `mov r8`
  because the register still holds it; at 0x140501830 the closing call was `sub_140501AC0(pGame, pPlayer, pEntry)`,
  not two arguments (check the callee's prologue for an r8 read).
- **`n = a + b; if (n < 0) n = 0` as `lea; test; cmovs`:** write `Max(a + b, 0)` with `Max(a, b) = (b > a) ? b : a`;
  the same helper as `Max(pGroup->nMax, pEntry->nMax)` gave `mov eax, [group]; cmp ecx, eax; cmovg` (0x140501BC0).
- **CmnAccess position accessors as inline functions:** in an argument list `dist(GetX(a), GetY(a), GetX(b), GetY(b))`
  (evaluated right to left) the Y accessor switches on `static_cast<int>(type)`, the X accessor on the plain type, to
  match the scratch registers (0x140501920).
- **Heap build / sift loops (bc sort):** the child-equals-bottom block indexes through the child
  (`first[hole] = first[child - 1]; hole = child - 1`), the push loop tests `hole > top` and steps the parent from the
  parent (`idx = (idx - 1) / 2`), and the sift's child variable is reused for the push (0x140563490).
- **D2UI input actions compared by hash:** an InputMessage carries its action as a second D2UiMessage at +0x88;
  the original compares `nHash` against compile-time FNV-1a constants. A `D2UiMessage("...")` temporary is not
  folded here; a `constexpr` hash of the action name is (0x1401E71C0: 'RightMouseButtonDown',
  'LeftMouseButtonDown'). Unknown 64-bit constants next to a message: hash every string of the image.
- **A scope guard whose destructor calls a verified function:** give the guard struct an inline destructor that
  calls the marked function (`~AiPetCallbackContext() { sub_1405D2170_ApplyTarget(this); }`); the guard then runs
  on every return, before the earlier locals' destructors (0x1405D2F70).
- **Arguments read into locals before a call that computes another argument:** when the original loads struct
  fields into callee-saved registers before a call in the argument list (0x1404FFF00, the 0x81 packet), read them
  into named locals before the statement; written in the argument list, MSVC stores them straight to the stack.
- **A char array in a local struct turns on /GS:** pad a stack struct without `unsigned char pad[n]` at its end
  (alignment pads it), or the function gains a security cookie (0x1405D5680).

### D2UI widget casts (hireables panel, 0x1401E78B0)
- The D2UI "cast to widget type" pattern (static type getter such as 0x140859070 / 0x14086D960 / 0x1402AC560, then
  walk virtual +0x58's node and its +0x10 parent chain) matches as a template inline with the body nested under
  `if (pWidget) { ... }` and a single `return nullptr;` at the end. The early-return form (`if (!pWidget) return
  nullptr;`) and a result-variable form change register allocation across the whole function (37-136 diff lines).
- `if (!pPet) return false;` deep in the function matched only with the cast form above; the epilogue sharing
  followed from it.
- A frame-pointer prologue (`lea rbp, [rsp-0x68]`, cookie addressed from rbp) in a /GS function is a compiler
  heuristic we have not reproduced yet (0x1401E8750 parked on it).

### blz unordered_map operator[] inlined (0x14059C5E0)
- The key is taken by value (a `const short&` parameter makes MSVC re-read it after the rehash call).
- The murmur3 finalizer matches only when written inline in operator[] on one variable
  (`nHash = (nHash ^ (nHash >> 33)) * C1; ... nHash = nHash ^ (nHash >> 33);`); the same steps in a
  __forceinline helper schedule the second constant differently.
- The node allocation reads the allocator's vtable slot into a local function pointer before the call.

### /GS and local structs without arrays (0x14052BEC0)
- A local struct passed by address turns on /GS even with only scalar members (all 64-bit and 32-bit ints); giving
  it a pointer member (D2MonsterModeEvent's +0x10 pOwner) turns it off again. Match the original: when it has no
  cookie, model the struct with its pointer fields as pointers.
- The CmnAccess position accessors' D2_ASSERT(pUnit) folds away in the original when the unit was null-checked
  earlier, but MSVC keeps it in our compile when the unit is a phi of two sources (`ai->pTarget` or a search);
  `if (!t) t = Search(); if (!t) { ...; return; }` is the form that lays out like the original.

### Small fixes from the Terror Zones / Heralds batch
- A lone `// 0x<VA>` on the file's first line is read as the marker of the next definition (a typedef gets
  "not defined in the object"): put text after the address on the header line.
- `mov word ptr [mem], imm16` comes from two adjacent byte stores (`p.nId = 0x15; p.nSub = 1;`), not a 16-bit field
  (that goes through eax). A `T t = {}` followed by a store to its first field shrinks the memset past it.
- Clamp ternaries pick the cmov form: `r = r <= f ? f : r` gives `cmp r, f; cmovle r, f`; `f > r ? f : r` gives
  `cmp f, r; cmovg`.
- Declaration order of locals decides which value the allocator spills (0x1405CBA10: the order that matched
  the frame was right level, left level, right rank, left rank).
- A 12-byte result returned through rcx whose assert closure the original puts in r8's home (rbx/rsi saved at
  `[rsp+8]`/`[rsp+0x10]`): written as a by-value return, the hidden pointer's home takes the closure and the saves
  move one slot up. Take the result as an explicit first pointer parameter and return it (0x140090C70).
- Coordinates read once before calls (`movzx esi, word [rcx+2]` kept across them): unsigned short locals, not int.
  Int locals permute the registers and drop a zero-extension (0x140342670).
- Placement new without a null check: declare it exactly as vcruntime does, `[[nodiscard]] inline void* __cdecl
  operator new(size_t, void* _Where) noexcept { (void)_Size; return _Where; }` with `typedef unsigned long long
  size_t`. A plain inline or non-noexcept declaration keeps a `test rdi, rdi` (park 0x1413AE800).
- Zero-initialised locals whose stores the original splits at member boundaries (`mov dword [+0x1C]`, then an aligned
  `movups [+0x20]`): MSVC merges NSDMI stores of neighbouring members of the same width. Two shorts at +0x1C before
  an `int[6] = {}` at +0x20 kept them apart; an int there merged into one unaligned `movups` (0x14048FF40). A flat
  struct of integers and an array keeps the /GS cookie; floats or long longs in it lose it.
- The engine allocator's alloc entry (vtable +8 of 0x1412063C0's object) is called as `mov rcx,[rax]; mov r9,[rcx+8];
  mov rcx,rax; call r9`: read the function pointer into a local first (`auto pfnAlloc = pAllocator->pVtbl->pAlloc;`).
  A virtual call or a direct `pVtbl->pAlloc(...)` gives `call [r9+8]` (0x1413AE440, 0x1413B3300).
- blz::vector growth: SOLVED as 0x14059A210 writes it: `Size nNewCapacity = n; if (nNewCapacity > nCapacity) { nGrowth =
  nCapacity + nCapacity / 2; nNewCapacity = BlzMax(nNewCapacity, nGrowth); ... }` with `BlzMax(a, b) { return b >= a ? b : a; }`
  by const reference. That fixes the capacity store's xor order too (0x1413AE440, 0x1413B3300 matched). Older notes:
  write the new capacity as its own local, `nGrowth >= n ? nGrowth : n`. The other spellings of
  that max (`nGrowth < n ? n : nGrowth`, `D2_Max(nGrowth, n)`, assigning back to n) keep n in its home slot (it is
  captured by the size assert's lambda) and move the saves. push_back that returns the new element's reference gives
  the `lea` of the slot before the value load. The capacity is a 63-bit bitfield with the not-owned flag on top; its
  store still xors the other way round (2 bytes, parks 0x1413AE440, 0x1413B3300).
- A u16 returned through an `int` function re-extends it (`movzx eax, cx`) where the original returns straight from
  the load (`movzx eax, word ...; test ax, ax; jne`): make the return type `unsigned short` (0x140447070).
- Two consecutive calls to the same data getter that the original makes with the data set zero-extended twice
  (`movzx ebx, al` ... `movzx ecx, bl`): an `unsigned char` local plus the established `// iblis: differs` on
  DATATBLS_GetMissilesTxtRecord's prototype, as 0x1401AE780 has it (0x1401BBEA0).
- D2R's formula evaluators (0x1403B4A90 missiles, 0x1403B5160 skills) hand the expression VM (0x140A234B0) a context
  object with a vtable: declare the class with its virtuals and define them in the unit with their own markers,
  and the vtable is compared at its address like any other data (a one-entry vtable may sit right before another).
  The context's members are stored in the order the source assigns them, so assign them in the original's store
  order. The callback reads the context's fields into locals before the call; reading them in the argument list
  reorders the loads.
- Dear ImGui is linked (0x140CE7F00 is ImGui::End, GImGui at 0x1434F0E50, a version with a CurrentWindowStack of
  window pointers). ImRect's constexpr constructor from ImVec4 gives the original's scalar ClipRect copy; plain
  assignments in ImVec2's constructor make a temporary.
- Argument order around a data getter: `movzx ecx, [data set]; mov r8d, N; mov edx, eax` (the class id last)
  comes from putting UNITS_GetUnitClassId's result in a named local first (0x1405CD060). The same function's
  `nMax ? nMax : 30` is `if (!nMax) nMax = 30;` (cmove), and `n >= 100 ? n - 100 : 0` must be `n < 100 ? 0 : n - 100`.
- The client X/Y getters of CmnAccess.h (assert 1706, static path for types 2/4/5, else the dynamic path) as two
  inline helpers each with the assert: the second assert folds away and the registers match (0x1401A9690).
- A blz small vector (inline buffer, capacity `0x8000000000000000 | N`) of 32-byte nodes on the stack is 16-aligned:
  `struct alignas(16)` gets the frame size and the cookie slot right (0x1413AFBE0).
- A switch whose cases each test the same stack argument loads it per case: copy it into a local inside each case.
  One copy before the switch keeps it in a register throughout (park 0x14035F010).
- 0x140075FF0 is D2_ReportDetailedAssert (a jump to the reporter with an argument list holding gszEmptyAssertText).
- `cmp cx, ax` with the constant in cx (a 16-bit class id test): a short local, compared as `0x92 == nClassId`
  (0x14016BAE0, 0x14016BAA0).
- D2UI widgets: the fitToParent asserts are D2_ASSERT_MSG with the message text; a rectangle returned by value
  without a /GS cookie is a struct of two points with constructors, built as `D2UIRectStrc(0, 0, w, h)` (0x1408562A0).
- A predicate copied as 8 then 16 bytes (instead of 16 then 8) has a user copy constructor; a std::sort-style entry
  divides by the element size: check the magic and shift (0x14151D3F0).
- blz::list: the end node is a two-pointer base node at the list's start, the size right after (+0x10); erase
  asserts `p != &m_end` at list.h 987 (0x1401933D0).
- blz::func_poly: the implementation pointer is tagged (bit 0: on the heap); its Impl() assert is func_poly.h 197;
  freeing it reads the allocator's free entry into a local before Impl() is recomputed (0x141508940).
- A property id passed as `struct { short nIndex; unsigned short nLayer; }` by value gives the original's
  `shr eax,16; test ax,ax` and the 32-bit index test; an int parameter cast to short tests 16 bits (0x14036A630).
- AI tactics wrappers around 0x1404A8A10: its seventh argument is an `unsigned char` flags byte (`n ? n : (unsigned
  char)1` keeps the cmov), the eighth an unsigned short step count, the fifth and sixth a target point.
- A function pointer called as `mov rax,[rcx]; ... call rax` comes from an inline operator() that reads it into a
  local first (bc::sort's checked compare, 0x14151BEA0).
- Overloaded tail calls through an argument list: put a call's result in a named local before the call that
  takes it, when the original keeps it in rax while loading stack arguments into r10 (0x14041F770).
- A function that ends `jmp memcpy` (0x1412D3660) returns void: returning memcpy's result makes MSVC keep the
  destination in a callee-saved register and return it itself. Declare `memcpy` with `#pragma intrinsic(memcpy)`.
  A pool-owned pointer swapped in before the old one is freed is a reset helper (`Reset(Alloc(...))`), so the old
  value is read after the allocation (0x14084BBC0).
- A candidate's first line must be `// 0x<VA>  <description>`: with nothing after the address, the marker parser
  takes the next declaration as the target (REJECTED "memcpy is not defined").
- A load the original makes after an unrelated store to the same object: take the member's address into a local
  first (`D2ImageWidgetStrc* pImage = &pButton->tImage; pImage->SetFrame(...)`, 0x14086EEC0).
- A blz::string built from a view and returned by value: the inline-buffer terminator is written through `pData[0]`,
  not `aBuffer[0]`; take the view by reference (its loads stay after the stores) and hoist the loop end into a local
  (0x1401BE900).
- A detailed verify (`BC_VERIFY: ...`, "Verification Failed") is the D2DetailedAssertSite lambda with that title;
  the empty rectangle after it is `D2UIRectStrc(0, 0, 0, 0)` with the point constructors (0x1408CE5E0).
- A placement new declared `noexcept` adds a null test; declare it without (0x1400E56C0, parked).
- PlrMsgCheats handlers are `int (game, player, const char* args)` returning 1. Patterns that matched as written:
  `g = atoi(args)`, `g = atoi(args) != 0` (setne to memory), `if (args[0] == '1') f(1), return 1; if '0' f(0)...`,
  a call result passed on after another call needs a named local (`pRoom = UNITS_GetRoom(...)`, `pClient = ...`)
  to get the original's argument order (0x140411200, 0x140410910).
- A short string literal copied into a local char array becomes a 4-byte immediate store (`"e4\n"` is 0xA3465,
  0x140410820).
- CmnAccess.h's monster-data accessor (asserts 290/297, or 312/319): `D2_ASSERT(pUnit && type == 1); if (pUnit &&
  type == 1) { D2_ASSERT(pUnit->pMonsterData); return pUnit->pMonsterData; } return nullptr;`, and a field read
  after it re-reads `pUnit->pMonsterData` (0x140417910).
- A blz::list passed by value is destroyed by the callee: its inline destructor calling the list's clear
  (0x140142230) becomes the tail call; copy the 8-byte element by value to get the single qword load (0x140417D00).
- A blz::vector of owning pointers relocated (move each, destroy the old range, free unless inline): the range loops
  as inline helpers taking (first, last), and `pData = nullptr` inside the free branch (0x140A1F800).
- A branchy `x = 1; if (...) x = 0` byte store the compiler turns into cmov/sete could not be reproduced
  (park 0x1403B7E30); neither could ten nops with no D2RLoader patch listed (park 0x140410840).
- A verification with a message (`BC_VERIFY: ...`, "Verification Failed", reporter 0x14013F820) uses the detailed
  five-field site with the quoted message as the expression; the captured argument reaches the reporter as an
  address (`mov r8, [rcx]` in the lambda): pass `&value` (0x140144520).
- A value computed by a call between two inline bounds-checked array accesses needs its own local, or the second
  index check moves before the call (0x140149DE0).
- A loop over a blz::array whose bounds assert survives (`cmp rax, 8` kept): the counter is `unsigned int`, cast to
  int for the index (`tSlots[(int)nSlot]`), so the compiler cannot prove it in range (0x14014A0E0).
- A local initialised before an assert is set before it: move `int nMode = 15;` above the D2_ASSERT
  (0x1404A7810).
- rapidjson 1.1 accessors match as the library writes them (GenericValue::GetDouble with RAPIDJSON_ASSERT as
  D2_ASSERT at document.h 1746/1751, GetFloat a cast) on a minimal Data/Flag/Number union (0x140149EA0).
- A cheat's switch on a letter (jump table) keeps the case order of the code: write the cases in the order the
  blocks appear, and the client in a named local before the call (0x14040F1C0).
- A copy of a 16-byte id made right before a call that takes it by pointer is a separate `const` local
  (`movdqa` to a second slot) (0x1403BA9A0).
- An out-parameter struct with a char array gets the /GS cookie the original has; a by-value return into a temporary
  does not (0x1401C1E50 parked on one register choice).
- rapidjson's HasMember: the iterator from FindMember in a named local before comparing with MemberEnd(), and the
  const string reference's length (an intrinsic strlen) taken when it is stored, after the pointer (0x140A0DF30).
- An "excluded types" loop skips unset (<= 0) entries while the "included types" loop stops at the first one;
  `int j = 0;` declared before a pointer walk keeps the counter's xor ahead of the lea (0x1404189B0).
- CmnAccess position accessors when Y is read first: Y's switch takes `static_cast<int>` and carries the
  assert (line 1738 in TargetingController), X's assert folds away (0x140190D40).
- A slot passed as `int` where a verified declaration says `unsigned char`: `lea r8d, [r9 + 1]` means a 32-bit
  argument; keep int with an `iblis: differs` note (0x14018D5B0).
- Two returned Vec2s by value: the original may reuse one home slot for both; copying the direction by value
  (`const D2Vec2Strc tVector = *pDirection;`) gets the rotation's register order (park 0x14018AA80).
- A member function returning a struct by value takes the hidden pointer in rdx (this in rcx); a free function in
  rcx: check which register the original zero-initialises (0x14018BAD0).
- CmnAccess's Skills.txt getter inlined (asserts at CmnAccess.h 1012 and vector.h 459): the 0x140097790 body works
  as an inline helper when the record is taken through a vector reference (`const D2SkillsVector& skills =
  dataTable->skills; return &skills[nSkill];`), which puts the lea before the index spill (0x14018B600, 0x14018B7A0).
- A zeroed packet with a constructor `: nLength(0), nType(0), aData()` gives the original's word + byte stores and a
  memset of the array only; an aggregate `{}` memsets the whole struct (0x14087EED0).
- A byte array in a stack struct (even padding) adds a /GS cookie: pad with typed fields (0x1404A7BC0).
- Read the code after an early `jne` before building the if: in 0x140412FA0 only the allocation sat inside it.
- D2R's profiler scope (begin event 0xD with `rdtsc` and a static site record, end event 0xF when the context frame
  is unchanged; context 0x1412A5A20, buffer 0x1412A5D30, flush 0x140078490) is an RAII struct with an inline
  constructor and destructor. The context's enabled flag (+0x118) and frame (+0x120) must be `volatile`: the original
  loads them (`movzx edx` / `mov rcx`) instead of folding them into a `cmp`. Write the constructor as `if (enabled)
  { bActive = true; ... } else bActive = false;`, compare `ctx->nFrame == nFrame`, and declare `__rdtsc` with
  `#pragma intrinsic` (no system headers). The site record `{ __FUNCSIG__, __FUNCTION__, file, line }` can be a
  static with literals; match.py compares it (0x14018DB60).
- A clamp whose upper bound (`min - 1 + size`) is computed before the `cmp value, min` branch takes its arguments by
  const reference (`const unsigned& Clamp(const unsigned& v, const unsigned& lo, const unsigned& hi)`, written as
  `v < lo ? lo : (v > hi ? hi : v)`); by value, MSVC sinks the bound into the else branch (0x14040D170).
- A coordinate passed to a callee that may move it, and otherwise used straight from the globals: read it into int
  locals, build the struct from them, and after the call reassign the locals from the struct (y first, as the
  original reloads it). A struct read alone is reloaded from the stack on both paths (0x14040D170).
- Cheat handlers that print one of two messages through a shared call: `if (!tok) { Print(usage); return 0; }`,
  then `if (id != -1) { ...; return 1; }` and the error print last gives the original's layout and cross-jump
  (0x140409990). Storm's SStrCopy (SStr.inl line 101) is an inline template on the buffer size: assert the source,
  `strlen`, cap at N - 1, `memcpy`, terminate.
- A switch on a letter (upper and lower case pairs) with a byte index table: the case blocks' order is the source
  order, and a case that only keeps the default value can come last with no store (0x14040F430).
- A bc hash map erase that returns the stepped iterator through a stack copy (movups/movsd into the hidden return):
  return `End()` from a member function on the not-found path; a braced local there lets MSVC build both results in
  place (park 0x1401C1AC0).
- bc::function's default constructor (tagged pointer 1, then 0x20 bytes of inline storage zeroed as two `movdqu`
  from two zeroed xmm registers) is an `int aStorage[8]` cleared by a `for` loop; `aStorage()`, memset, a char or
  qword loop and a value-initialised storage struct give `movups` from one register. Its move constructor is
  `nTaggedPointer(1) { MoveFrom(o); }` (0x14013FBB0, no self test), its move assignment tests `&o != this`; the
  destructor destroys the implementation (vtable slot 0, argument 0) and frees heap storage with the allocator's
  free read into a local first (0x14014AD80).
- A packet whose id sits at +2 needs `#pragma pack(1)`; zero its tail with a member struct value-initialised in the
  constructor (`: nHeader(0x27), tPayload() {}`) (0x1404A6B90).
- A function whose only check is an assert-and-return laid out at the end (`test; je` to the assert, then the
  epilogue) is `if (x) { body } else { D2_ASSERT(x); }` (0x1404A6B90).
- A hand-rolled decimal parse (length and 10^length first, then digit by digit dividing the scale) that returns 0
  on a bad digit, inside a handler whose result is a variable set to 1 at the end: keep `int bResult = 0` and an
  `if (szArgs) { ... }` body so the zero register is shared (0x140410500).
- **Two verifications that share one tail** (`test al, al / je exit / int3 / exit`, with the callee-saved registers
  saved before the first check): store each verification lambda's result in one `bool bBreak` and test it once at the
  end (`if (bBreak) __debugbreak();`); with the usual macro each failure keeps its own tail. The achievement
  table's checks are message verifications ("Achievement table hasn't been registered. Cannot <Name>.", detailed
  site with "BC_VERIFY: s_IsRegistered", reporter 0x140078E50), and an inlined SetProgress-style helper brings its
  own (line 121) (0x1400A0BD0; register swap left in park 0x1400A1040).
- A `!p ? 0 : f(p)` ternary lays out the call first (`test; jne call; xor; jmp`); `p ? f(p) : 0` puts the zero
  first (0x140409810).
- Inline seed rolls: D2MOO's `SEED_RollLimitedRandomNumber(pSeed, int nMax)` (`nMax > 0`, power-of-two mask else
  `%`) keeps the limit in ecx; an unsigned version moves it to another register (park 0x1404A7650).
- A cheat that needs a skill name and a level, each required: nest `if (name) { if (level) { ... success return 1;
  error print; return 0; } } usage print; return 0;` to get the original's two separate print calls laid out at the
  end (0x140409690).
- A coordinate built in the player's home slot and passed by value (8 bytes, `mov r8, [rsp+..]`) with CmnAccess X/Y
  computed in source order: both accessors switch on `static_cast<int>(type)` there; the client getter's result in a
  named local gives the original's argument order (0x14040F2A0).
- A helper inlined twice that sends a chat packet: when the original has one packet on the stack, declare the packet
  (and the text buffer, here 0x80 bytes) once in the caller and pass it to the inline helper by reference (0x14040C050).
- The controller manager's slot array (+0x1950, `lea rbp, [rcx+0x1950]` before the index call) and its skill
  vector are taken by reference before indexing; a value read before a call that feeds the call after it needs a
  named local (`nCalc = record->dwCalc84`, then the data set in its own local) (0x1401493A0).
- A forced-inline per-field helper (`if (name[0]) { sprintf; if (!exists) log; }`) needs `__forceinline` to be
  inlined four times; plain `inline` is called (0x140419130).
- bc::function's heap tag read as `test byte ptr [mem], 1` with branches (not a cmov): put a 1-bit `bHeap` bit-field
  in a union with the tagged pointer and test it; the destructor (force it inline) destroys the implementation,
  frees heap storage and sets the tagged pointer back to 1. A vector reserve of such entries copies them
  (`Function(const Function&) : nTaggedPointer(1) { CopyFrom(o); }`, 0x140140F40) and destroys the old range through
  static (first, last) range helpers (0x14014D0A0).
- Chronicle cheats' packet 0x87: the header and the next byte are two byte fields (an immediate word store), and the
  fields are assigned after the unit id call in the original's store order (parks 0x140414D70, 0x140414BB0).
- Two CmnAccess getters in a row (skills.txt record, then its skilldesc row): write each check as an early `continue`
  rather than nested ifs; nested ifs gave a second index slot and a `jmp`/`xor eax,eax` merge (0x140418AA0).
- A chat helper defined in the same unit with its own marker (0x140418EC0) is inlined by the compiler at its first
  two call sites and called at the later ones, as the original does (0x140418460): define it, don't hand-inline it.
- Owner-state text: `if (m == 3 || m == 5 || m == 6) copy(a) else copy(b)` gives `lea eax,[rdi-3]; test eax,~3;
  cmp edi,4`; a switch gives a sub/je chain (park 0x14040ACB0, which is still off by registers).
- STATLIST_SetUnitStat (0x1402F7D10) takes its layer as `unsigned short`: declared `int`, the caller sets up r9 and
  the value in another order (0x1404653A0).
- An item-format dispatch whose two branches call the same function folds into one call; write both branches anyway,
  it is what gives the original's register order (0x14058A5A0, its twin 0x14058A5D0).
- Codex quest callbacks: D2R keeps the quest's extra data inline at +0x20 of the quest object
  (`&pQuestData->tQuestDataEx`), and some D2R item/missile/object release paths clear `pInventory` before freeing it
  (`p = pUnit->pInventory; pUnit->pInventory = nullptr; if (p) free(p)`) (0x1405490F0, 0x14043DEC0, 0x1401C33A0).
- A helper whose result is the first argument of a many-argument call: a named local for it gives the original's
  argument setup order (0x140518620).
- QUESTS_SpawnMonster (0x1405182E0): the original reads the position into locals (y, then x) before UNITS_GetRoom
  and keeps the unit's room in its own local, then reloads the position for the spawn call after the room lookup.
- Codex's `&pAiControl->pMapAi` on a possibly-null AI control returns the field offset (`xor eax,eax; mov eax,0x78`)
  on the null path; keep the address-of on the getter's result (0x1404A5AF0, with 0x140417910's accessors).
- A pointer the original asserts and then walks (`pGame->hParty`, a quest control) is a named local first: assert the
  local, walk from it (0x140506ED0, 0x140514FD0, 0x1405181C0).
- Home-slot order (owner-approved matcher change, 2026-12-20; tools/homeslot.py): functions whose only residue is
  which caller home slot holds a saved callee-saved register now match; `match.py` moves our saves and restores (and
  their UWOP_SAVE_NONVOL offsets) to the original's slots and says so (`home slots: ...`). It accepts nothing else:
  same instructions, only the displacement of `mov [rsp+d], reg` / `mov reg, [rsp+d]` for the same callee-saved
  register, both sides a home slot, one-to-one pairing, same frame size, no other use of the slots involved. Out-value
  locals in a different home slot (parks 0x140102E20 and 0x1401A79F0) are still open. First used on 0x140773140.
- D2R's COLLISION_GetRoomBySubTileCoordinates (0x14038DFB0) and other room walkers take the adjacent-room count as
  `int*` and loop with `i < (unsigned int)nNumRooms`.
- A record passed to a call (D2MonsterModeEvent, a mode change) must hold no char arrays, or /GS adds a cookie: use
  pointer and int padding fields (0x1405425E0).
- `cond ? 0x10 : 0` vs `!cond ? 0 : 0x10` picks cmove vs cmovne; try both when only the cmov differs (0x1404926B0).
- An item-drop / quest status chosen from a game flag: compute it into a local before the stores
  (`const int n = type == 3 ? 8 : 9; flag = 1; status = n;`) to get the original's compare-before-store (0x1405A37C0).
- A value read once through a pointer and passed after an intervening call (a seed, a path): a named local at the
  original's read point fixes the load order (0x140442680's seed, 0x1405425E0's path).
- STATLIST_SetUnitStat's layer: `unsigned short` in most callers, `int` in 0x1405839A0 (it moves r9's zeroing after
  the clamp); try both.
- A store to the quest's inline extra data through a local pointer, followed by a read of another field: read the
  second field through `pQuestData->tQuestDataEx.` (not the local) when the original keeps the store first
  (0x140570590); a local pointer for a store before a call fixes the opposite case (0x14054B750).
- A class id feeding a data getter whose other argument is reloaded from a structure: name the class id first
  (`const int nClassId = UNITS_GetUnitClassId(...)`) (0x1405A0550, 0x140194540).
- A zeroed record built field by field (0x14012A7C0's event record) still comes out as movups stores; the original
  stored each field. Open.
- A client walk that reads the next client first compiles to the original's rotated loop only when written rotated:
  `pNext = GetNext(pClient); while (true) { ...; pClient = pNext; if (!pClient) break; pNext = GetNext(pClient); }`;
  an adjacent-room scan inside it is a pointer range with the end in a local and the room read before the compare
  (0x140535C60).
- A -1 GUID passed right after a zero skill id: declared `int`, the compiler derives it (`lea r8d,[rdx-1]`); the
  original loads it (`mov r8d,-1`), which an `unsigned int` GUID parameter reproduces (0x1405CD650).
- A D2Common function that calls UNITS_GetUnitType or UNITS_GetAnimData from Units.cpp gets them inlined: define
  them in the unit with their own markers (0x14034B9D0, 0x140349480) rather than declaring them (0x140349CA0, park).
- A packed packet zeroed by `= {}` and then given its header and id reproduces the original's qword/dword zero
  stores of the payload (0x14056AB60).
- D2Common's BC_ASSERT records carry a fifth field ("BC_ASSERT: hUnit"); the plain D2_ASSERT record still matches.
- Argument set-up order before a call whose first argument comes from a call in the argument list (original moves
  r9/r8/edx first and `mov rcx, rax` last; ours the other way round): read that first argument into a named local
  first (`pRoom = UNITS_GetRoom(pUnit); COLLISION_...(pRoom, ...)`) (0x14022E7C0, 0x14057E870). Coordinates whose
  address was passed to an earlier call and that the original loads before the inner call: copy them to plain
  locals before it (0x14057E870).
- Codex's `pSkill ? pSkill->nParam1 : CLIENTS_GetUnitXInline(pUnit)` ternaries (with the CmnAccess.h accessors as
  `static __forceinline` helpers carrying the assert) reload the unit type for the second switch as the original
  does; an if/else with both switches in one block keeps it in a register (0x14022E7C0).
- A zeroed stack record with `char` padding arrays gets a /GS cookie; pad with ints, shorts and pointers instead
  (0x140194620).
- `nIndex != -1 && nIndex < 6` on an unsigned index folds to one `cmp 5; ja`; the original keeps both compares
  with an `int` index and `(unsigned int)nIndex < 6` (0x140570710).
- D2R's QUESTS_GetFreePosition (0x1404A9BD0) takes the game first and an `int` collision mask (dword store)
  (0x140548A40, 0x14059E5A0). D2R's object operate functions open with `UNITS_GetUnitMode(...) > 2` (unsigned,
  `ja`), as the verified prototype returns it (0x1405DC570, 0x14059EEC0).
- A data-set byte and a record id for a DATATBLS getter that takes the data set as `unsigned char`: name the id,
  then the data set (`nId = ...; nDataSet = UNITS_GetDataSet(...)`), so edx is set before `movzx ecx, al`
  (0x1403D4220, 0x1401B57F0 with `// iblis: differs` on GetMissilesTxtRecord).
- Open: a call through 0x140649610's sender (vtable +0x28) where the original loads the function into r9 before
  building the {begin, end} range (`mov rcx,[rax]; mov r9,[rcx+0x28]; ...; call r9`); every source form tried
  folds it to `call [r9+0x28]` (park 0x1404817F0).
- A call whose two arguments come from two calls on the same unit, the original making them in source order
  (`mov edx, ebx; mov ecx, eax` after the second): name both results in that order first
  (`nType = UNITS_GetUnitType(p); nId = UNITS_GetUnitId(p, ...); f(nId, nType)`) (0x1401C7DE0).
- `p ? p->x : 0` lays out the load first; the original's `test; jne load; xor; jmp` is `!p ? 0 : p->x`
  (0x140559C80, parked on registers).
- A data set zero-extended into ecx while the game pointer sits in r8 (not rcx) before a DATATBLS getter: declare
  the getter's data set as `unsigned int` with `// iblis: differs` (0x1405A3450).
- A struct of 32-bit fields addressed by a call (an out parameter) can bring a /GS cookie the original lacks;
  pointer members instead of `long long` ones avoid it (park 0x140098DF0).
- A quest filter (or any field) the original loads into a callee-saved register before the player-data call that
  computes the flags: read it into a local first (`nQuestFilter = pQuestData->nQuestFilter;` before
  `UNITS_GetPlayerData`) (0x140580B80).
- Inventory body-location reads in D2R go through an inline accessor with the signature assert (Inventory.cpp line
  2095); where the caller has already checked the signature the original calls INVENTORY_GetGrid directly for the
  first slot, not the accessor (0x140387690, 0x140385BE0).
- SOLVED: a constant argument the original loads with `mov` in argument order (`mov edx,1; mov r8d,0x92; xor r9d,r9d`)
  where ours derives it from a zero register (`lea edx,[r9+1]`). The callee's parameters are `short`.
  At 0x1405E3280, SUNITINACTIVE_DeleteSingleListNode is `(game, short, short, int)`; at 0x140519140 the 4th parameter
  of 0x1404CAE30 is `short`. A 16-bit parameter keeps the compiler from reusing a 32-bit zero for it.
- Same-file callees in D2Common get inlined: SKILLS_GetSkillById (0x14033DCD0) inside Skills.cpp; define it with its
  marker in the unit (0x14033E1E0). A record field the original reads twice (`cmp word [rbx],0` then `movsx edx,
  word [rbx]`) is not a local in the source (0x14033E1E0).
- `p->dwAltCode2 ? p->dwAltCode2 : p->dwCode` with the alt read into a local first gives the original's
  `mov eax,[rax+0x90]; test; jne; mov eax,[rcx+0x80]` (0x1401958C0).
- D2Client's Engine.h inventory accessor (shapeshift flag 8, state mask 0x26, owner fallback) is an inline helper
  with one UNITS_GetInventory call per return, each with its own `#line` (360/372/379) (0x1401958C0).
- Clearing a table entry with `= {}` allocates a temporary (bigger frame); the original's qword + dword stores
  come from assigning the three fields (0x14013A220).
- Open: D2R's unit inventory accessor behind a weak reference (Units.cpp 768; unit +0x98/+0xA0, use count +8, weak
  count +0xC) — hand-written interlocked helpers get the shape but not the frame (park 0x14034BA80).

- **STATLIST_GetStatValue argument widths decide the order of the argument moves** (0x140218FA0, PLRSKILLS_ApplyStateMonster).
  The original sets r9 (`xor r9d, r9d`) and r8 (the stat) before it emits `movzx ecx, al` for the data set.
  With an `unsigned int` data set or an `int` layer, the zero-extension came first.
  Declaring `(unsigned char nDataSet, D2StatListStrc*, int nStat, unsigned short nLayer)` matched without a differs line.
- **Inventory free with a blz::vector of grids** (0x14033C940). The free helper is `sub_A20BB0(); T* p = ref; if (p) sub_A20C80()->Free(p);`: it takes the pointer by `const&` and copies it to a local after the first call.
  The object itself goes through a delete helper: `sub_A20BB0(); auto a = sub_A20C80(); if (p) { p->~T(); a->Free(p); }`.
  The vector's inline destructor, `if (nCapacity >= 0) { T* p = pData; FOG_GetAllocator()->Free(p); pData = nullptr; }`, runs between the two calls.
- **A 14-entry global struct table searched in a loop got the original's `__ImageBase` addressing** with a plain `extern const T table[14]` and a marker (0x1403CB890).
  Compare as `x == table[i].field` to get `cmp ecx, [rax]`.
- **A zeroed packet from the allocator** (0x14047ED60): `p = pfAlloc(pAllocator, n, 1); memset(p, 0, n);`.
  Use the allocation result, not memset's return value; using the return value adds a register copy.
- **Name a call result used as an argument when a constant argument of the same call must be set after it** (0x14054ABB0, `pRoom = UNITS_GetRoom(...)` before the spawn call).
  Written inline, the compiler hoists the short constant into a saved register.
- **Quest callbacks read the game before the player data call** (0x1405EF510).
  Write `PLAYER_GetQuestFlags(pGame, pPlayer)` as a `static __forceinline` helper taking the game first, not the inline expression.
- **A flag or a zero the original merges on, which ours threads away** (parks 0x140546FE0 and 0x140518D00). These are still open.
  At 0x140550C20 an `unsigned short` layer made the compiler share a zero register with `n = 0`; an `int` layer (with a differs line) removed that.
- **SOLVED: a byte flag in a saved register that the optimizer does not thread is a scope guard** (0x1405EA260, 0x140546FE0, object operate functions).
  The pattern is `mov bpl, 1` early, `xor bpl, bpl` on the success path, and `test bpl, bpl` before the refusal sound at a shared exit.
  - Write a struct with the operate args pointer and a `bool`, whose `__forceinline` destructor runs `if (bActive) SUNIT_AttachSound(pOp->hPlayer, 20, pOp->hPlayer)`.
  - Construct it `{ pOp, true }`, clear `bActive` once the checks pass, and return normally.
  - Keep `pOp` in the guard, not the player, so the player is re-read at the end.
  - A plain `bool` local is always threaded away, and the sound call is duplicated.
  - Results the original sets per path (`ebx = 0` / `1`) need an `else { nResult = 0; }`, not an initialiser; an initialiser hoists a zero register.
  - The park of 0x1403D86A0 ("kind 2 is not threaded") may be the same thing.
- **A file's own globals as `static`** (0x1400F8C40, PalShift.cpp). A static has no marker; match.py follows it to the original's address.
  Because no other unit can see a static, the compiler knows an `int` store through the entries cannot change the pointer, and reads it once before the loop (an `extern` was re-read on every iteration).
  Making all of the file's globals static also fixed the loop's register choice.
- **A level-to-act lookup written as `(game, level)`** (0x1405EBDD0): `static __forceinline unsigned char X(D2GameStrc* pGame, int nLevel) { return DRLG_GetActNoFromLevelId(pGame->nDataSet, nLevel); }`.
  This loads the game pointer into rcx before `mov edx, eax`.
  It did not help at 0x140518D00, where the game is read from a stack struct.
- **Same-file accessors with their markers (Units.cpp `UNITS_GetDataSet` line 88, `UNITS_GetStatListEx` line 830) inline into their callers** (0x140349020).
  The callee's `(u8, list, stat, int value, int layer)` order puts the 5th-argument store last; a swapped value/layer pair stores it first.
- **D2R's "verify then return" range check**: `D2_ASSERT(a && b); if (!a || !b) return;` evaluates the condition twice, including a NarrowCount in it (0x140349020, assert 4495).
- **blz::vector of acts at game+0x190** (0x140488180, 0x140501DF0): the `get(size_t n)` accessor with the vector.h:459 lambda `[&n, this]`, indexed by the u8 act.
- **A struct returned by value that is bigger than the fields used** (0x1409E82F0): the clock helper 0x14122D8A0 returns a 0x28-byte D2RCalendarTimeStrc.
  The caller copies only its first 16 bytes. A 16-byte return type gave the wrong frame size; the full 0x28 struct, with `.tTime` taken from the result, matched.
- **"Verification Failed" in a loop, without a return** (0x140511DA0, line 744): write the lambda on one line after `#line N`, so its `__LINE__` is N:
  `if ([](...) -> bool { static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" }; return D2_ReportAssert(&site); }()) __debugbreak();`.
  A multi-line lambda shifts the line by 2.
- **A conditional setter whose two outcomes the original tail-merges into one call** (`jg zero; mov r8d, edi; jmp; zero: xor r8d, r8d`) (0x140424D90).
  Write the call in both branches (`if (bad) Set(.., 0, ..); else Set(.., v, ..);`); a ternary or a reassignment folds the zero into the value register.
- **Division by a negative constant** shows as a magic `0xAE147AE1` with `sar 5`: that is `/ -100` (0x14042DCA0).
- **Unsigned comparison of a rolled percent**: `cmp r8d, eax; jae` against a signed short field means `(unsigned)Roll(..) <= 20` or `% 100 < (unsigned)pct` (0x14058E890, 0x140103030).
- **Declaration order decides whether a constant is moved or derived from a zero register** (0x1401BCED0).
  The original's `mov ebp, 1` before `mov esi, r15d` came from declaring `int bContinue = 1;` before `int nPierce = 0;`.
  The reverse order gave `lea ebp, [r15+1]`.
- **A loop flag set in the else branch** (`lea eax,[rsi+1]; cmp; cmovge eax,esi; cmovge ebp,r15d; test ebp; jne`) is `do { if (n >= 4) break; if (roll < x) ++n; else bContinue = 0; } while (bContinue);` (0x1401BCED0).
- **Branch-local sums of a shared value** (0x140434B20): compute `const int nExpire = nFrame + 100;` at the start of the branch, before the GUID and type calls.
  Adding into the shared local (`nFrame += 100` after the calls) keeps it alive in a saved register.
- **CmnAccess.h's set-items getter (line 1852)** is the skills getter's shape (0x1402D98D0): table at +0x13A8, 0x1CC-byte records.
  Read the site's details string from the image when the lambda is not yet in the tree.
- **A client list walked with the next pointer read first, the loop entered at the GetNext call** (`mov rbx, rbp; test rbp; je; mov rcx, rbp; jmp top`) (0x1404D6FB0).
  Write: `if (!pClient) return; for (D2ClientStrc* pNext = GetNext(pClient);; pNext = GetNext(pClient)) { ...; pClient = pNext; if (!pClient) break; }`.
  `while`, `do` and break-first forms gave the wrong register (rbx) at the call.
- **`a < b ? a : b` into the callee argument** (0x14057B6E0): the original's `cmp ebx, r10d; cmovl r10d, ebx` is the ternary passed straight to the call.
  `if (a >= b) a = b;` keeps the select in a's register.
- **Hand-declared SSE intrinsics** work: the toolchain has no headers, but the `__m128i` union with `__declspec(intrin_type) __declspec(align(16))`, `extern "C"` declarations and `#pragma intrinsic` compile to the instructions (park 0x14044F2E0).
- **CmnAccess getters seen this batch**: skills at lines 1012 and 1039, set items at line 1852 (table at +0x13A8, records 0x1CC bytes), monster data at lines 352/359.
  Write each as the same-file accessor with its marker and its `BC_ASSERT` range check; it inlines into the caller (0x1404DBA70 and neighbours).
- **sub_000000014034F430 takes the owner GUID unsigned**; a signed one changes the compare (needs a differs line).
- **A pointer parameter passed by `const&` to a container call** (0x14009F0C0, the client unit set at manager+0x128): copy it into a local first (`D2UnitStrc* pKey = pUnit;`) and pass the local.
  Passed directly, the parameter itself becomes address-taken: a frame pointer appears and every later use reloads it. A `static_cast` temporary is folded back into the parameter.
- **Two call results as the arguments of a third call, in the original's move order** (0x1400FEBC0, 0x1404DBA70): name both results as locals in the order the original calls them.
  Written inline (`f(GetInv(..), GetId(..))`), MSVC calls in the right order but moves rcx before edx.
- **An out-parameter read before the call that computes the other argument** (`movzx ebx, word [rsp+..]` before `call GetPlayerData`, park 0x1405E57E0): copy it into a `const` local first; it escaped, so MSVC otherwise rereads it after the call.
  Scoping the out-parameter (an inline helper, or braces) lets it share a stack slot with an earlier packet.
- **Packet 0x5D**: `D2GSPacketSrv5D p = {}; p.nHeader = 0x5D; p.nQuestId = q; p.nFlags = f;` gives the original's dword + word zero stores; assigning `nUnused = 0` too merges the stores differently.
- **BC_ASSERT sites name the helper's parameter** (0x14038EFE0, UnitRoom.cpp 252/255/261/312/315/324): an assert record's details can read `BC_ASSERT: ptUnit` right after one reading `BC_ASSERT: hUnit`.
  Write `D2_BC_ASSERT(hUnit, "BC_ASSERT: hUnit"); D2UnitStrc* ptUnit = hUnit; D2_BC_ASSERT(ptUnit, "BC_ASSERT: ptUnit");`; the second assert folds into the first's null branch.
  The update-queue removal (312-324) is the same shape in a `__forceinline` helper. Its 0x2000 flag sits at unit +0x124, which UNITROOM_RefreshUnit also uses; the verified tree has `dwFlags` at +0x128, so give +0x124 its own name.
- **A 0..3 loop over byte flags and ints that the original strength-reduces to a down-counter** (`mov ebp, 3 ... sub rbp, 1; jne`, 0x140550A60): an `unsigned int` index matched; `int` kept the index.
  The opposite also happens (park 0x1405ECA50: the original keeps an unsigned index the compiler could have rewritten).
- **CmnAccess X/Y as call arguments** (0x1405784D0, line 1738): the original evaluates the collision pattern, then Y, then X.
  Write them as locals in that order (`nPattern`, `nY`, `nX`), with `switch (static_cast<int>(pUnit->dwUnitType))` in the Y accessor only.
- **CLIENTS_GetPlayerFromClient inlined** (0x140486970): `if (flags(+0x4E0) & 1) return pPlayer(+0x278); if (!pPlayer) return nullptr; p = SUNIT_GetServerUnit(game +0x2B0, type +0x26C, id +0x270); if (!p) pPlayer = nullptr; return p;`.
- **D2R's quest helpers that take `(game, quest extra data)`** (0x1405ECA50, 0x140550A60): the second parameter is the quest's extra data itself, no longer reached through the quest data.
- **Units.cpp's cached size accessors** (0x14034B580 size X, lines 1723/1735; 0x14034B620 size Y, lines 1792/1804): define both with their markers in the caller's file.
  They inline, and match.py compares them too (0x140348B00). For a call with six inline arguments, name them as locals in the original's evaluation order: mask, size Y, size X, Y, X, then the room in the call.
- **STATLIST_SetUnitStat's layer** is `unsigned short` where the original zeroes r9 before the compare that feeds the value (`xor r9d, r9d; cmp; cmovl`, 0x140560D90), and `int` where it zeroes r9 first (0x1405784D0).
  Both prototypes are in the tree. A seed roll compared signed (`jge`) is `static_cast<int>(roll % 100)` straight off the inline roll; the limited-roll helper reorders the stores.
- **A message verify** (0x14012E2C0): the site carries `"\"<message>\""` as its expression, the title "Verification Failed" and the details "BC_VERIFY: 0".
  It reports through D2_ReportAssertMessage (0x140078E50); keep its `D2AssertSite*` prototype and `reinterpret_cast` the 5-field site.
  A packet copied into a zeroed local after a length check is `memset(&t, 0, sizeof t); if (n >= 8 && n <= sizeof t) { memcpy(&t, p, n); ... }`.
- **Names the verified tree knows beyond names.csv**: `build/registry.json` → `functions` gives the established name and prototype (for example SUNIT_TeleportUnit for 0x140491CA0, which names.csv still lists as sub_).
  Check it before declaring a callee.
- **A caller that uses rcx/rdx/r8 after a call as if the callee kept them** (0x14013B1E0 stores its own arguments
  after calling the pet lookup 0x14013B270): define the callee in the same file as a `static __declspec(noinline)`
  function with its marker. MSVC then knows which registers that static function touches and keeps the arguments
  live across the call; a non-static definition, or only a declaration, makes it save them first. The callee's body
  is compared at its own address too.
- **An inline accessor's call arguments in the original's move order** (0x14033A010, the passive-state helper):
  `const unsigned char nDataSet = UNITS_GetDataSet(p); GetSkillsTxtRecord(nDataSet, id)` gives `mov edx, ebp`
  before `movzx ecx, al`; passing the call straight in reverses them.
- **D2R's skill-tab property** (0x1403D1180): the tab is checked against `8 * 3` (eight classes, three tabs) with a
  BC_ASSERT, then packed as a `unsigned short` `nTab % 3 + 8 * (nTab / 3)`; write it from `ptProperty->nLayer` each
  time, not from a local, and keep the rolled value in its own `nMin` local.
- **blz containers' zeroing** (0x14030B900): a blz::vector local that starts empty is three separate 8-byte stores
  of a zero register. A constructor that assigns `pData`, `nSize` and `nCapacity` one by one gives those stores;
  `= {}` gives an xmm store. A blz::vector or string frees its buffer only when the capacity's top bit is clear.
  The destructor tests `nCapacity & 0x8000000000000000`. A move-assign that frees first tests `nCapacity >= 0`
  and loads the pointer before calling FOG_GetAllocator.
- **A txt loader with a row callback** (0x14030B900): blz::function storage starts as the tag 1, and
  0x1402FE2F0(&storage, 0x10, 8, true) hands out the functor's 16 bytes. Write the captured pointer to `[1]` and
  then the vtable (a marked global) to `[0]`. The callback is passed by address because a by-value object is
  destroyed by the callee. With no /EH flag, no unwind states are made.
- **A function-local static map from an initializer list** (0x1408BBE80, byte-equal): define a minimal
  `std::initializer_list` in the unit (no STL headers). Set the map's members in the constructor body:
  `fMaxLoadFactor`, then `nBucketCount`, `pLast`, `pFirst`. That keeps the zero stores of a zero register apart.
  The thread-safe guard reads `_Init_thread_epoch` through a SECREL relocation, and match.py cannot compare
  SECREL yet: park such a function with its source until the owner adds it.
- **An array global's dynamic initializer** (`lea rdi,[g]; mov ebx,N; mov rcx,rdi; call ctor; add rdi,4; sub rbx,1; jne`, 0x1400573C0 and its six siblings) is array placement new: `new (g) T[N];` with the element class's marked constructor and an inline `operator new[](unsigned long long, void*)`. Hand-written index, pointer or countdown loops swap rbx and rdi.
- **A global's dynamic initializer** (0x14006FD90, submitted in a marked non-original form): match.py cannot mark a
  `??__E` function. Write it as a function that placement-news the marked global and passes a marked static
  destructor thunk to `atexit`. The thunk is `??__F`, with the map's tree erase inlined one level. A pair built
  from a braced value through `Entry(const Key&, const Value&)` gives the original's 0x28-byte temporary and its
  16+16+8 copies. Define the recursive `Erase` member in the class with its own marker; it compares at its address.
- **A switch's case that calls one function in both branches with one different argument** (0x1401060D0): an
  if/else becomes a cmove. Write `if (c) { f(..., 4, ...); break; } f(..., 0, ...); break;` to keep two calls.
  Three identical {mode, target, skill} checks on consecutive 8-byte records matched as a 3-iteration loop over an
  array of the records. Written out, the checks used a different register for the record pointer.
- **A D2UI event of two messages** (0x1402D3320): build the event `{ D2UiMessage target, action; holder; bool = true }`
  with default member initializers, and assign the two by-value parameters in the constructor body. That keeps
  the original's zeroing of both names before the copies. The action message is a named local passed as
  `D2UiMessage(tSelect)` to a `const&` parameter. That explicit copy gives the original's unaligned (movups) spill;
  a by-value parameter gives movaps. Put the event in its own `{ }` block so that its holder's release runs
  before the code after it.
- **COMPOSIT weapon-class code** (0x1403B6F30, parked on layout): the code-to-id lookup over the 13-entry table
  is an inline function, and its out-of-line copy is 0x1403B7440. MSVC inlines it at some sites and calls it at
  others, as the original does. Splitting Codex's `nMode == 0 || nMode == 0x11 || !pItem || ...` into the mode
  `if` and then the item `if` made every register match.
- **A pool's virtual slot called through a pointer read first** (0x14084BC50): when the original loads the
  vtable, then the slot into r9, then sets `rcx = pool` and calls r9, read the slot into a function pointer before
  the call. A plain virtual call gives `call [r9 + 8]`. Computing `strlen(sz) + 1` once into a local, used for
  both the allocation and the memcpy, moved the later release call's vtable register from r9 to r8.
- **The mod list's 35-59 B "Warlock demons" entries at 0x1405D24C0-0x140563D90 are D2_ASSERT lambdas**: claim.py
  refuses them. They match with their parent functions.
- **Item stat display value** (0x1402DB700, parked): an STATLIST layer of `unsigned short` 0 makes MSVC keep a
  zero register (`movzx r8d, r14w`) once the function has other zero constants. The original's `xor r8d, r8d`
  needs an int layer (a prototype dispute) or a function with no other zeros.
- **Quick Cast skill hotkeys** (0x140119F70-0x14011B140, 31 functions, all from one template): each hotkey has a
  pressed handler and a released handler. Slots 9 and up add the 0x14008D3B0 check. Write the controller manager
  into a local before `sub_14014A970(pManager, nSkill)`: passed straight in, the argument moves come out swapped.
  A first `// 0x...` comment line that is not directly above the definition makes match.py read the next
  declared name as the target ("X is not defined in the object").
- **Server function tables pair D2R with Codex by index** (2026-12-03): the skill start/do tables (0x14238E790,
  0x14238ED08), the missile do/hit tables (0x142390F70, 0x142391068), the skill event table (0x14238E5E0) and the
  object operate table (0x1423A5368) keep 1.14d's order, so entry N is Codex's `..._NN_...` function. That is 305
  new pairs in build/codex_pairs.json (method "function table index"), and briefs and codex_convert.py now see them.
  The tables run past Codex's last index: the extra entries are D2R's new skills and missiles.
- **D2R's damage record** (0x14057E9A0): `D2DamageStrc tDamage{};` with queue/matched/1405202B0's layout (a
  16-entry growable damage list and a callback storage, both destroyed on exit) reproduces the zeroing and the two
  destructors exactly.
- **A by-value blz string argument** (0x140266820, 0x140266270): the callee (0x140092400, `void(BlzString)`)
  destroys it. Building it in place in an inline function that returns it by value makes MSVC copy it (309 B).
  Build it as a local and pass its address, with `// iblis: differs`.
- **/GS from a blz::function's storage** (0x1403193B0): a txt loader with a two-field table has no cookie, but a
  storage union with `unsigned char aInlineData[0x28]` (or any array of more than two non-pointer elements) gives
  one. Declare the storage as `void* aInlineData[5]`. The ten-field experience loader (0x14030B900) has a cookie
  from its field table, so it never showed. Put the compile/move part (row vector, callback, temporary) in its own
  `{ }` block: the original reuses the row vector's slot for the string view of the loop after it. The per-row
  `strlen` behind `if (*sz)` is the intrinsic (`extern "C" Size strlen(const char*)`), not a hand loop: a loop gives
  `[rax+rbx]` where the original has `[rbx+rax]`.
- **`f(a) == f(b)` calls the right operand first** (0x14058EAD0): to get the original's call order and its
  `cmp eax, edi`, write the operands the other way round.
- **A `-1` argument set as `mov r8d, 0xFFFFFFFF`** where ours derives it with `lea r8d, [rbx - 1]` from a known
  register: declare that parameter `unsigned int` (0x140438670, SKILLS_GetSkillById's owner GUID). In the same
  function, an indirect call through a table read its function pointer and its last argument before the call that
  gives its first argument: write both into locals, then the game into a local, then call.
- **A skills function D2R inlined from another srvdo/missile function** (0x140459C20 inlines srvdo 20 into 21,
  0x140586D20 the impregnate check, 0x14038EC90 UNITROOM's CanAdd and RefreshUnit): write the callee as a
  `static __forceinline` in the unit. Its asserts on a pointer already dereferenced vanish, as in the original.
  UnitRoom.cpp:60 is a message assert (`D2_ASSERT_MSG(pUnit != i, "Unit being added to a room it is already in")`).
- **Missile params built in a struct** (0x140457E20): `params.nLoops = 2 * (params.nSkillLevel - 1)`, reading the
  level back from the struct, is what gives the original's `rbp` frame; a level local doesn't. Arguments of a
  formula call evaluated in the original's order (level, class id, calc, owner) as locals keep the calc load where
  the original has it.
- **The CmnAccess X accessor's scratch register** (0x140325200): `switch (static_cast<int>(pUnit->dwUnitType))`
  gives `mov ecx, r8d; sub ecx, 2`; switching on the unsigned type gives `mov eax, ...`. Try both when only that
  register differs. `abs()` (declared `extern "C" int __cdecl abs(int)`) gives the `cdq; xor; sub` form; an `if (x < 0)
  x = -x` gives `test; cmovns`.
- **An operate function that never reads its second argument may have only one parameter** (0x1405906E0, stair 50
  with stair 47 inlined): the original put a local in rdx's home slot, which a declared `int nOperate` keeps ours from
  doing. Dropping the parameter matched.
- **Out-parameters read before a call that gives another argument** (0x1405AE410): when the original loads two
  address-taken locals (`&nX`, `&nY` filled by a call) before `UNITS_GetRoom` and then calls
  `COLLISION_GetRoomBySubTileCoordinates(room, x, y)`, copy them into locals first (in the original's load order,
  here y then x) and put the room in its own local too; written inline, the loads come after the room call.
- **What the caller knows about its callee (LTCG): define the callee in the unit as `static __declspec(noinline)`**
  (0x140940290, 0x1409E4370; chat 2r-pty9, 2026-12-22). With internal linkage the compiler uses the callee's real
  register use and what it does with its pointer arguments, as LTCG did; a plain `__declspec(noinline)` function or a
  declaration does not. Copy the matched callee's body and its marker. Signs that a function needs it:
  - a value kept in rcx, rdx, r8 to r11 or xmm0 to xmm5 across a direct call (the release reasons that say "volatile
    register survives the call", "LTCG interprocedural allocation, not reproducible" are this);
  - a local whose address goes to a callee shares its stack slot with a later local (the frame is 8 or 16 bytes too
    large otherwise).
  The callee must be EQUAL too, so both are submitted together. This also covers 0x14048E820.
  - **a stack cookie, and the prologue saves a register in the home slot of a parameter the function uses** (0x1407A6BD0).
    In a function with a stack cookie the compiler keeps a parameter's home slot free when the value goes to a call, also
    through arithmetic, and pushes registers instead. It gives the slot away when the parameter is only tested, stored,
    returned, dereferenced or used as an index, or when it knows the callee and the callee only does that with it. So
    `mov [rsp+0x20], rbx` where ours pushes means LTCG knew the callee: copy its verified body. Buffer type, parameter
    type and copies in a local make no difference; a value passed through a class with a constructor or a lambda capture
    frees the slot too, but moves the registers.
- **StateListParams stores follow the source's assignment order** (0x140586E60): the original wrote `nFlags = 0` and
  `pCallback = nullptr` first, then caster, target, skill, level, duration, expire and state. Match the store order
  of the original's zeroes, not the struct order.
- **A `char` result passed on as an `int`** (0x140150FE0): when the original zero-extends right after the call and
  passes the register as is, write the local as `const int n = (unsigned char)f();` and declare the parameter
  `int`. With an `unsigned char` local the `movzx` moves to the call.
- **/GS range check on a computed index into a local char array** (0x14058F2A0): `szText[n < 20 ? n : 0] = 0`
  gets a `cmp; jae __report_rangecheckfailure` the original lacks. Index through a pointer to the buffer
  (`char* p = szText; p[...] = 0;`) and the check goes away.
- **A blz small vector's destructor in a damage record** tests the capacity's top bit
  (`test cap, 0x8000000000000000`) in some functions (0x140447E40) and `cap >= 0` in others (0x1405202B0):
  write `!((unsigned long long)nCapacity & 0x8000000000000000ull)` for the first.
- **/GS stack order follows which locals hold char arrays**: a struct padded with `char _unk[]` is a GS buffer and is
  placed next to the cookie, above the plain locals; declaration order does not move it. When two structs trade
  places with the original (0x1405AEFB0: the AI command record sat above the target-search record), pad the one that
  belongs low with `int`/`long long` members instead of `char` arrays.
- **Two adjacent pointer zeroings become one `movdqa`** only when they are written consecutively in the source
  (`a.p1 = nullptr; a.p2 = nullptr;`); interleaving another field's store between them gives two `mov qword` stores.
- **A two-valued pick of adjacent constants** (`x == 1 ? 90 : 91`) compiles to `setne; add`. A switch into a local
  gives the branch form, but it can pin the constant in a callee-saved register (0x1405B3530, parked).
- **Every vector assert closure in its own stack slot**: in the D2R unit allocator (0x1404905A0, parked), each
  inlined assert gets a distinct byte slot (`[rbp-0x58]`, `-0x59`, `-0x57`...) in a frame of `lea rbp,[rsp-0x27]`.
  Ours shares one slot in rcx's home with `mov rbp,rsp`. The same unit destroys its by-value blz::function out of
  line (`call 0x140180050`) at one return and inline at the others. Neither is reproduced yet.
- **A blz::function's heap bit tested as a byte** (`test byte ptr [rsi],1; je; mov rcx,[rsi]; and rcx,-2`): read
  the tag through `*reinterpret_cast<const unsigned char*>(this) & 1`. A qword test gives `mov rcx,[rsi]; test cl,1`.
  The call operator that checks and then calls goes through `getObject()` twice.
- **A CmnAccess accessor that returns another table's record** (line 169: monstats, then monstats2 via
  `monsterStats[n].nMonStats2Id`) leaves no null test on the monstats element. Only the monstats2 pointer is tested.
- **Declare global arrays with their size** (0x140118D50): `extern T g[16];` gives the original's
  `lea rax, __ImageBase; lea rdx, [rax + rva]` indexing. `extern T g[];` makes MSVC hoist both table bases
  into callee-saved registers, which shifts every allocation after them.
- **A byte flag read into a local, then tested in a select** (`cmove ecx, ebx` with the global loaded first):
  declare the local `unsigned char`, not `bool`. With `bool` the select inverts (`cmovne ebx, [g]`).
- **D2R settings accessors** (0x1400E1C60, 0x1400E02B0, 0x1400E1850, 0x1400E1B90: Quick Cast, Auto Gold, Tooltip
  Hotkey Appender, Persistent Ignore): a function-local static whose constructor (0x1400DBB50) takes the name and a
  blz::function built by hand (tag 1, 0x1400DC1F0(&cb, 8, 8, true), vtable to `[0]`). They are byte-equal, but
  parked on SECREL like 0x1408BBE80. Declare `extern "C" unsigned long _tls_index; // 0x00000001435B44C8`.
- **Open family: one stack slot per assert closure** (0x1404905A0, 0x140101020, both parked). In some D2R functions
  every inlined CmnAccess assert closure has its own slot: some in the home area, the rest packed bytewise
  (`rsp+0x40..0x43`), and some get no init byte. Ours always packs them into one slot, whether the getters are
  forceinline, inline or non-static, the assert is a statement or an expression, or the lambda is named.
  0x1404A5800 shows the packed form, so something in the source decides it.
- **A dead index store left by an inlined `[&]` bounds assert** (0x14014B720, parked): the original keeps
  `mov [rsp+0x50], rsi` for the 64-bit loop index in the block that indexes the blz::array, with the check folded
  away. Ours drops the store.
- **D2UI InputMessage handlers** (0x1408E1920, EQUAL first try): the verified 0x1401E73E0 message type, a
  `switch` on the action hash at +0x88 (6 cases share one handler), and the key at `*(+0x110)`. For a
  `bConsumed` set in the cases and tested after the switch, MSVC tail-merges the `test al; je; call`.
- **Big txt loaders straight from the disassembly** (0x14031B6F0 runes, EQUAL on the first compile): simulate the
  field-table stores (track `lea reg, string`, immediates, `xor r15d,r15d` = 0, `lea reg,[pDataTables+X]` linkers)
  into `{name, type, length, offset, link}` rows of 0x20 bytes. A qword store over type and length is
  `type | length << 32`. Paste the rows into the verified loader shape (0x1403193B0: callback functor by hand,
  move into the data-table vector, string-table loop). The states loader (0x1403074D0, parked) gets everything
  from the same simulation but leaves a 0x10 frame difference.
- **Width patches D2RLoader shifted** (0x1403E5E60, parked as TOOL): where a 16-bit item id was widened,
  `66 41 89 47 06` became `41 89 47 06 90` (the nop after the store) and `0F B7 44 24 68` became
  `8B 44 24 68 90`. loader_patches.json lists only some of these sites, and match.py accepts our 16-bit form only
  at listed sites, so such a function cannot go EQUAL until the list is completed.
- **Txt loaders in bulk** (EQUAL on the first compile with no hand edits: LvlMaze 0x140330930, Books 0x1403145F0,
  QualityItems 0x140315300, ItemRatio 0x140315B50, Shrines 0x140391E60, DifficultyLevels 0x1402C3030): fill the
  0x1403193B0 shape from the brief. That means the simulated field rows; compile name, record size (`[rsp+0x28]`)
  and functor vtable from the block after 0x1402FE2F0; the MoveFrom callee (it differs per record type); and the
  target vector (`add/lea rdi|rsi, X`). Link functions come from `lea reg,[rip+d]` (target = address + 7 + d);
  linkers are `&pDataTables->field`.
  - **Getter placement:** put `DATATBLS_GetDataTables` before the table when the original calls 0x140300A90 first,
    after it when it calls later. With no call and an array.h line-155 assert, use the inline
    `g_0000000142A9A580[nDataSet]` access (0x14030B900).
  - **A second flavour does not match the 0x1403193B0 shape** (MonType 0x14039BD70 and States 0x1403074D0,
    parked). It stores `&callback` to `[rsp+0x48]` before the allocate, puts rows at 0x68 and the result at 0x48,
    and keeps `result.pData = 0` after the last free. Both have post-processing after the move. The source form
    behind it is still unknown. MonSeq (0x14039D740) is a third case. All three index the compiled vector afterwards
    through `[&n, this]` bounds asserts. MonUMod (0x1403A0DA0, EQUAL: linker alloc + truncate-to-256 call) and
    Runes do not, and both match the 0x1403193B0 shape. A char-array callback storage does not move the slots.
- **Small Codex-paired srvst/srvdo/missile/operate functions go fast by hand** (24 EQUAL this round). Notes:
  - **Converter output needs checking:**
    - Codex's pairing is often wrong on tiny functions; read the disassembly first.
    - Map callees by address, not by Codex name: the converter put MISSILE_GetLevel on 0x140566640, which is the
      warcry apply. Of the two getters, 0x1403BB470 is evaluated first and is the 5th argument.
  - **What D2R changed:**
    - Many flag twiddles became setter calls (0x14034DB10, 0x14034E5A0, 0x14034EE20 with 0/1).
    - Codex's `return a != 0` / `return !b` tails are written as `if (!x) return 0; return 1;`.
  - **Operate functions:**
    - The idle check is `if (UNITS_GetUnitMode(pOp->hObject) != 0) return 0;`, and they end with
      `D2_ASSERT(UNITS_GetUnitMode(...) != 0)` at the brief's line. 0x1405908B0 asserts on hPlayer.
    - With a coord local in rdx's home slot, drop `nOperate` (0x14058F560).
    - Read `UNITS_GetRoom` into a local when the original loads pGame after the other arguments.
  - **Field stores from an out-parameter call** (0x140587E20): try the permutations of the store order.
- **Open: register permutations on tiny functions** (Diablo seals 0x1405E4920/4980/49E0, SwarmMove 0x14057D610,
  parked): the same instructions with the callee-saved registers assigned differently (and an unused rbx save in the
  seals).

### Skill/missile/object table functions, a dozen more (res-vtvr)

- Codex-paired table entries (SrvSt/SrvDo/SrvHit, OperateFunction) of 180–215 bytes go fast: copy a matched sibling's
  structs and prototypes, then check the D2R disassembly for dropped calls (level lookup, targetable flag,
  collision release are often gone in the operate functions) and for a new trailing argument (the cast id from
  `GetUnitCastId` is common in missile/skill helpers). 0x14057DBA0 and 0x140587CE0 are the same body and differ
  only in the calc column (+0x194 vs +0x190).
- Argument registers set in the order r9, r8, rdx after inline position getters (0x140460810): put the room
  (`UNITS_GetRoom`) in a local after the Y and X locals instead of calling it inside the argument list.
- A byte store of 0 to the used skill's +0x24 (0x140577F00) means the member is a byte there: declare it
  `unsigned char` (the checker accepted the verified name with the narrower type).
- The 1.14d MonBlizzCenter null-record bug (`!pRecord && pRecord->...`) survives in D2R (0x1404586D0): write it
  as Codex does; the compiler emits a read of absolute address 0x3A.
- A missiles-count range check that inlines the NarrowCast and sits one register off (rbx/rdi swapped, 19 bytes,
  0x1405874A0): wrap the narrow in a `static __forceinline int GetMissilesTxtCount(unsigned char)` (the body of
  0x1401B89A0) and call that. The extra inline level alone fixed the allocation; the same getter gave
  0x140554460's assert-then-check pair (SkillSor.cpp 477) on the first try.
- A well (0x14058FD00) that compiles `nType <= nMax && !(nType % (nMax / 2))` into "== 0 → mode 2, == max/2 →
  mode 1": write the two compares directly; D2R also returns `nCharges != 0` instead of Codex's 0.
- Inline seed roll stored low-then-high in the image (`mov [rax],r15d` … `mov [rax+4],r10d`) with the high temp
  in r10 (0x14056E070, 0x14056E240): write the stores high first, `pSeed->nHighSeed = lSeed >> 32;` then
  `pSeed->nLowSeed = (unsigned int)lSeed;`. The reverse source order puts the high temp in r8 (3 bytes).
- Argument setup order off by one `mov` (`mov edx,eax` before `xor r8d,r8d`, 0x1404529F0; `mov rcx,rax` before
  the X/Y moves, 0x14057DC60): move the call result into a named local before the call that uses it.
- A missile function that keeps several Missiles.txt params live across three getter calls (0x14045C720,
  0x1404532A0) spills pGame (and pUnit) to their home slots in the original; we keep pGame in a register.
  Parked; no source change found yet.
- A local struct with an `int` array (`nCmdParam[5]` in an AI command, 0x140585F10) makes the compiler add a /GS
  cookie the original does not have: spell the members out as separate ints.
- Calc reads scheduled before the owner call (`mov ebx,[r13+0x190]` then `call SUNIT_GetOwner`, 0x140458960):
  read the calc into a local, then the owner into a local, then call the formula evaluator.
- The 1.14d "range-check the state/missile id" pairs became assert-then-check in D2R; the states count narrowed
  through an inlined getter over `nStates` (+0x298) matches like the missiles one (0x14056F610, 0x140555300).
- A range-for over a byte array whose end pointer is set up before the store into the same array (`lea rdx,[rsi+0x31]`
  ahead of `mov byte [rax+rsi+0x2c],1`, 0x1405E4A40): declare `const unsigned char* pEnd = arr + N;` before the store
  and loop `for (p = arr; p != pEnd; ++p)`. A switch over five consecutive class ids that each set `arr[i] = 1`
  compiled to `add eax,-392; cmp eax,4; ja` with an `unsigned int` class id and `if (id < 392 || id > 396)`.
- 0x140433D20 takes the verified `StateListParams` (pCaster, pTarget, nSkillId, nSkillLevel, nDuration, nExpireFrame,
  nFlags, nState, pCallback); Codex's D2CurseStrc fields map onto it by offset.
- Clamp chains `min(max(x, 1), 100)` that the original compiles as branches into one register (0x140452B10): use the
  Codex macros `D2_MAX(a,b) ((a)>(b)?(a):(b))` / `D2_MIN` nested, not if/else clamps.
- A final `min(hp + heal, max)` computed into the max's register (`cmp ebx,edi; cmovl edi,ebx`, 0x140460BC0): pass
  `nHitpoints < nMax ? nHitpoints : nMax` as the argument, and return the collide-kill flag as
  `if (!flag) return 0; return 1;`.
- Arguments evaluated last-to-first into locals before a wide call (cast id, level, skill, then owner, 0x1404608E0)
  match when every value the original computes before the call is a named local in that order.
- A default-then-maybe-call id (`mov eax,-1; test rbx; je` then `call GetUnitId`, 0x1405678B0): `int n = -1;
  if (p) n = UNITS_GetUnitId(...);`, not a ternary.
- Shrink-wrapped saves differing (our rbx saved late, the original pushes it, 0x14045CE90): turn a guarded block
  `if (in range) { ... }` into an early `return` for the failing range, so every exit shares one epilogue.
- A record field re-read at each use (`cmp word [rbp+0xa2],0` then `movsx ebx,word [rbp+0xa2]`, 0x14045E810): test the
  field directly in each condition and pass it to the callee, without a `short` local.
- A seventh argument the original passes as a byte from a byte register (`mov byte [rsp+0x30],r15b`, 0x140577420):
  `bool` makes the compiler emit `test`/`setne`; declare it `unsigned char`.
- The `--codex --max-size 400` pool is exhausted as of 2026-12-04 (res-vtvr).

### Small-function families in 95032, matched by template (claude, 2026-12-11)
About 6,000 of the functions under 96 bytes fall into a few shapes, each one C statement or two. Written from the
disassembly (none from Iblis-Resurrected), each compared by `match.py`:
- Static-object initializers: `F(&g_obj, g_data, n); atexit(dtor);` where `F` is often a string assign; also
  `F(&g_obj); atexit(dtor);` and `g = &x; atexit(dtor);`. 0x1414DFAEC is `atexit`: declare it under that name.
- Destructor stubs registered with `atexit` are plain `atexit(sub_X)` with the destructor declared as `void sub_X();`.
- A static-object initializer that builds a stack temporary for the constructor and still tail-jumps to `atexit`
  (0x140045730): put the temporary and the constructor call in their own `{ }` block. Without the block the
  address-taken local keeps `atexit` a plain call.
- Control Flow Guard virtual-call forwarders (`mov rbx,[vtbl+N]; mov rcx,rbx; call [rip+0x14154F220]; ... jmp rax`,
  0x1414AA0E0, 0x1414A9FD0): read the slot into a local, call the check through
  `extern GuardCheck_000000014154F220 g_000000014154F220;` (a typedef'd function pointer, so the marker is found),
  then call the slot with the original arguments.
- Global 24-byte records {ptr, ptr, state} reset at exit (`cmp dword [g+0x10],3; cmp qword [g],0; call
  sub_140B3AC60; ...->Free(g.p); xorps; xor eax,eax; movups [g]; mov [g+0x10],rax`, 0x14152BE20 and its run of
  siblings): `if ((int)g.nState == 3 && g.pMemory) sub_140B3AC60()->Free(g.pMemory); new (&g) Record();` with an
  inline placement `operator new` and one extern for the whole record. Assigning `= {}`, field by field or through a
  reset method leaves a stack copy or an immediate store.
- At-exit cleanups that call sub_140B4D8E0 on a global (`mov [g+0x94],0; call; if (g+0x78) g->pAllocator->Free;
  g+0x78 = 0; g+0x84 = 0`) are 0x140B4D810's body written against the extern object: reuse its
  `sub_0000000140B4D810_Object` type unchanged (0x141527110 and siblings).
- Global string-buffer destructors {ptr, size, cap with the top bit = not owned}, flag tested with
  `movabs rax, 0x8000000000000000; test [cap], rax` (0x141520400): match only with the early return and the pointer
  read before the allocator call:
  `if (g_cap & 0x8000000000000000ull) return; void* p = g_ptr; GetAllocator()->Free(p);` (Free is vtable slot 4).
  Written as a guarded block, the allocator call comes first.
- Global buffer destructors whose capacity sign bit marks not owned (`movabs rax,0x8000000000000000; test [cap],rax;
  jne`, then the allocator's Free slot): the 72-byte form contains an unreachable `mov rbx,[rsp+20h]` in the image and
  matches the early-return form above (0x141525220). The 67-byte form has no restore and matches the local RAII guard
  with `if (!(g_cap & 0x8000000000000000ull))` inside the guard's destructor (0x141521EF0 and 8 siblings).
  `contrib/families/test_dtor.py` handles both sizes.
- **Solved: the sibling family that tests the flag with `cmp qword [cap], 0; jl`** (686 functions, e.g. 0x14151ED40).
  The 58-byte body is the compiler's atexit destructor of a global buffer. Write it with a local RAII guard inside
  the outer function:
  `struct Guard { ~Guard() { if (g_cap >= 0) { void* pData = g_ptr; sub_0000000140B3AC60()->Free(pData); } } } tGuard;`
  The guard's destructor becomes a separate compiler body (not compared), and the outer function loads the pointer,
  tests the capacity and calls the allocator's `Free` slot in the original order (58 B). Every form without the local
  guard (plain or member early return, guarded block, inline member, destructor, real global object) gives 45 B or
  the 63-byte dead `mov rbx,[rsp+20h]`. `contrib/families/global_buffer_free.py` generates the source; all 686 entries
  were taken off tools/skip_list.txt.
- **A virtual call on a global object** (`mov rax,[g]; lea rcx,[g]; jmp [rax+N]`): declare the object by value and call
  through its address, `(&g_obj)->Free(p)`; `g_obj.Free(p)` is devirtualized and a reference global loads a pointer (0x141527E90).
- **A 20-byte key record built on the stack and passed by address with no /GS cookie**: give it an empty inline
  constructor; the field stores follow source order, so write them in the order the disassembly stores them (0x140F5C2B0).
- Vtable-slot forwarders without a REX prefix on the jump (`mov rax,[rcx]; jmp [rax+N]` = `ff 60 NN`, 0x1404ABB14):
  an ordinary function compiles to `48 ff 60 NN`. These look like compiler vcall thunks (`&Class::Method` of a virtual
  method), not hand-written functions; left open.

### LTCG drops unused arguments at call sites (claude, 2026-12-11)
- **Asserts.** 7,717 of the image's 7,723 calls to `FOG_DisplayHalt` (0x14074FB60) set only `ecx`, `r8` and `r9`.
  There is no `lea rdx, ""`: LTCG saw that the reporter never reads its message parameter and dropped the setup.
  `Source/Include/D2Assert.h` reproduces only the other 6 sites, `UNITS_GetRoom` among them. 3,424 open functions
  (2.6 MB) contain an assert. No source form found reproduces the missing setup without LTCG: an uninitialized local,
  an empty struct, a float, or an `__m128` with `__vectorcall` all add a load or a move. Example: QUESTS_CreateTimer
  0x14031B570 matches except for that one `lea` (released with its best source).
- **Other callees too.** SErrReportNamedResourceLeak (0x140B59030) calls SRegLoadValue (0x140B59590) with only `rdx`
  and `r9` set: the key name and the default were dropped. Its error-mode branch is gone too, folded away by
  propagating a constant.
- **The same tolerance covers the unit's other marked bodies** (approved 2026-12-22; first used on 0x14010FEA0). When a
  callee's body stands in the unit as `static __declspec(noinline)` so that its registers are known, `match.py` removes
  dropped-argument setups from that body too. What it forgives, exactly: the load of an argument that LTCG dropped, for a
  callee and argument in the reviewed table (`build/ltcg_dropped_args.json`; every entry there, not only the assert's
  message), and only when that body is then equal to its own address. Nothing else: any other difference, an argument
  outside the table, or a body that also needs the static-initialiser layout still reads DIFF. The note names each
  removal and the function it is in. Checked on 120 matched functions: the same results with and without the change, no
  byte mismatches; three altered copies of 0x14010FEA0 were refused.
- **The matcher tolerates this now** (owner's call, 2026-12-11): `build/ltcg_dropped_args.json` lists the callees
  and parameters LTCG proved dropped, with the evidence (`tools/ltcg.py --scan`: a parameter whose register is set
  at <= 2% of a callee's call sites while every other parameter is set at >= 90%; never rcx; 13 callees so far,
  FOG_DisplayHalt's message first). When a plain compare fails, `match.py` removes our setup of exactly those
  arguments (a lone lea/mov/xor into the register, in the call's basic block, nothing reading it in between) and
  compares again; the result says `LTCG: removed ...` and records it under `ltcg`. Keep writing the full
  `D2_ASSERT(expr)`: the 6 sites that do set rdx match as they are. QUESTS_CreateTimer 0x14031B570 is the first.
- Not covered yet: arguments dropped at a callee with fewer than 20 call sites, constants propagated into a callee
  (SErrReportNamedResourceLeak's SRegLoadValue), and specialised clones. A true /GL + /LTCG build mode is next.
- **81-byte allocate-and-construct wrappers** (`mov rcx,[g_141E3F510]; test; jne; ...; mov edx,N; lea r8d,[rdx-K];
  call [rax+8]; test rax,rax; je; mov rcx,rax; jmp ctor`): `void* p = GetAllocator()->Alloc(N, 16); if (p) return
  ctor(p); return 0;` with GetAllocator inlined as 0x140B3AB00 has it, and the constructor declared `void*(void*)`
  (0x141220E60, 0x1413676A0 and their siblings).
- **A derived exception's copy constructor** (std::exception's vtable, `xorps`/`movups` zeroing of `_Data`,
  `__std_exception_copy`, then one vtable store per derived level and the derived members copied): derive from
  0x140A9EFE0's class with its copy constructor defined inline, give each level a copy constructor that calls the
  base's and then stores its own vtable, and copy a 16-byte member in the initializer list (0x140B46E00).

### Lane 1 batch (2r-l1m2, 2026-12-14)
- **Radical inverse to float** (0x140FCB670): a 32-bit bit reversal written with the usual full masks compiles to an
  xor-merge (`lea; shr; xor; and; xor`). The original's narrowed masks (0x555555/0x155555, 0x333333/0x233333,
  0xF0F0F/0xE0F0F, 0xFFFE00FF and `movzx al`) and its single `rol 7` come out when the source states them that way.
  The float step matched as `_mm_set_ss(_mm_cvtss_f32(bits as float) - 1.0f)` (xmm1); `_mm_sub_ss` with
  `_mm_set_ss(1.0f)` gives xmm2.
- **16-byte compare-exchange stacks** (0x140B915F0): `_InterlockedCompareExchange128` on a `{pointer, tag}` head;
  an atomic read helper returning the pair by value gives the original's `movaps`/`movdqa` copy. Make the first
  member a pointer, or /GS adds a cookie (as in the /GS lesson above).
- **Destructor bodies that drop a refcounted member** (parks 0x140EED570, 0x140EEF060): a volatile store of the own
  vtable plus a volatile read of the member keeps the original's store-then-load order; only the rbx save slot
  (`[rsp+0x10]` vs ours `[rsp+8]`) is left, the open home-slot family.
- **Set-vector-and-mark-dirty twins** (parks 0x140CD9190, 0x140CD9200): a volatile count in the weak-handle check
  gives the reload; MSVC still hoists the two flag ORs above the float stores.

- **EnTT meta_any::try_cast<Type>** (0x140536260 and 124 kin, all 219 bytes; `contrib/families/anycast.py`): copy the
  node's type info by value, but hand the base finder its predicate by const reference (by value: movaps, the
  original has movups); read the stored type (vtable type operation) before building `type_id<Type>()`; read the
  vtable and the base cast function pointers into locals before setting their arguments; give the string view no
  constructor so its zeroing is xorps/movups, not pxor/movdqu.
- **A tail-recursive heap sift-down** (0x140727FE0): write it recursive; MSVC turns it into the loop that re-reads
  the size each time, which a hand-written loop does not give.
- **Virtual calls with a bool argument** (`sete bl; movzx edx, bl` per call, 0x140CD0660): declare the parameter bool.

## Zero stores before a constructor call: value-initialisation (0x1400E8290)

When a placement-new loop stores zero over every member and then runs a constructor that sets the same members
again (around an opaque call), the source value-initialised a class with no user-provided default constructor:
`struct Element : Message {}; new (p) Element();`. C++ zero-initialises the whole object first, then calls the
implicit constructor; the zero stores the constructor overwrites before its first call are dropped, the rest stay.

## Callback copy-and-swap (0x140914AA0) and functor assignment (0x1404AA690 family)

A callback `operator=` that copy-constructs a temporary, moves it into a second temporary, move-assigns twice and
destroys both is copy-and-swap. Write the swap out (`T tTemp(std::move(tCopy)); tCopy.MoveAssign(std::move(*this));
MoveAssign(std::move(tTemp));`) with a `__forceinline` MoveAssign: with `std::swap` and a real move `operator=`, the
compiler also emits that operator out of line and the judge may compare the wrong `operator=`.

## Small-object layouts that came out first time

- `std::optional`-like members in a move constructor (0x140BD6CB0): storage then a bool; the init list copies the
  flag, the body placement-news the value when it is set.
- Two shared pointers and two handles reset in a teardown (0x140935CB0): small structs with inline `Reset()`
  members match where open-coded statements leave a load hoisted above a store.
- Loops over a pointer list that test each entry (0x140771A40): `T* p = *pp++; if (p) ...` with the end cached in
  a local gives the original's increment-before-call order.

- **An allocator call with `mov rcx, rax` before the vtable load** (`mov rcx, rax; ...; mov rax, [rax]; call [rax+8]`)
  is C++17's receiver-before-arguments order: `// iblis: std:c++17` turned 0x140C472C0 (int vector push_back) from
  45 bytes off to equal.

## Vectors of protobuf messages: Resize (0x140092E10 and 13 more, chat 2r-8osc)

`{generated message, int status}` elements in the engine's vector. Port a verified one: 0x1400655A0 (range destroy
callee), 0x140092E10 (per-element destroy), 0x1400E8290 (string fields), 0x140131240 (a RepeatedPtrField). What decided it:

- **A copy loop biased to the middle of the element** (`lea rbx, [rax + 0x14]`, stores at -0x14, -0xc, -4...): the
  compiler picks its base from how the members are grouped into sub-objects, not from store order. Declare the real
  nesting. +0x14 is a protobuf 2.6 message's `_cached_size_`, the first thing SharedCtor() sets. Plain structs too:
  0x140846980 matched when its last three members became one sub-struct.
- Write the message as protoc does: vptr, `_unknown_fields_`, `_has_bits_[1]`, `_cached_size_`, fields; both
  constructors call SharedCtor(): `_cached_size_ = 0`, the fields, then `::memset(_has_bits_, 0, sizeof(_has_bits_))`;
  the copy constructor then calls MergeFrom(from).
- With string fields SharedCtor() starts with GetEmptyString(): an inline that calls 0x1406A3620 and returns the global
  (the load comes before the zero stores). There the memset goes right after `_cached_size_`.
- `int nStatus = 0;` as a default member initialiser, and `new (p) Element()`: the whole element is zeroed first and the
  dead zeros are cut around the constructor's stores (odd dword/word/byte leftovers in padding are this).
- **erase(first, last)** as the shrink path is the library's: if (first != last) move [last, end()) down to first,
  destroy [new end, end()), set the size. With last == end() the move loop vanishes, but it decides the registers
  at the very start of the function (nSize in rax). A direct Destroy(first, last) leaves about 50 bytes of register
  differences that nothing else moves.

- When a copy loop over [first, last) differs only in addressing or registers, put it in an inline template
  `T* CopyRange(const T* first, const T* last, T* dest)` before trying anything else (0x140846980).

## Small levers from chat 2r-8osc (2026-12-21)

- **A 16-byte constant loaded early with `movups` from .rdata into a member** (0x14089F160): four floats in a constructor or in
  braces give four dword stores. Copy a `static const Vector4 g_<VA> = {...};` with the image's address as its marker.
- **A jump that the compiler threads past the next compare and the original does not** (0x1402EE5F0): `erase(first, last)` tested
  as `(char*)first - (char*)last` instead of `first != last` keeps the second `cmp`.
- **remove_if whose scan loop steps with `lea rax, [p + size]` and leaves the function when nothing is found**: written by hand,
  `for (p...) if (match) { dest = p; while (++p != end) ...; erase(dest, end); return; }`, not find + remove.
- **The pm_dx11 error result** (0x1409D5910): give the 8-byte error struct a do-nothing default constructor and fill it through
  a pointer (`SetError`); a brace-returned aggregate loads the argument registers in another order.
- **A cap read twice** (`cmp eax, [r9]` ... `mov eax, [r9]`, 0x140311080, 0x14024AAB0): a clamp whose second read is volatile. A
  repeated version check there survives as `(unsigned char)(nVersion - 1) <= 2`.
- **Failure paths that share one block and reload the pointer** (0x140C20E50): nested ifs with one `return false` at the end.
- **Deleting destructors are quick** (2026-12-21; 65 of the 73 tried that day): write the class with one small member type per
  destroyed member, last member first in the code, and `// 0xVA thunk vdtor:<Class>`; only the virtuals up to the destructor's
  slot need declaring. No vtable store at the start means a class without virtuals: a helper `void Delete(X* p) { delete p; }`
  makes the compiler emit it (0x141452BB0, 0x1404D5AB0, 0x1412D1510). Two vtable stores, with an adjustor in slot 0 of the second:
  the class derives from two bases with virtual destructors (0x1408C0A60); a second base whose own vtable store is missing at
  the end is `__declspec(novtable)` (0x14131E0B0). A pointer set to null where the free is skipped, or not, tells whether the
  assignment sits inside the `if` (0x140886040, 0x1408C0A60) or after it (0x140771B60).
- **A member load that stays below the vtable store or the register saves** (0x1407895F0, 0x140FE0680, 0x141142700, 0x14129F7B0):
  our compiler hoists `mov rbx, [rcx+0x30]` above `mov [rcx], rax`, the original does not. A `_ReadWriteBarrier();` before the
  read in the inlined release (`Shared* pLast = pShared;`), or a volatile read of the value (a protobuf oneof's case:
  `int nSet = *(int volatile*)&aCase[0]; if (nSet != 0) ClearValue(nSet);`), puts it back.
- **A global read or compared ahead of a store through a pointer** (`cmp rsi, [g]` before `mov [rcx], vtable`; g_pAllocator loaded before a
  member is cleared, or kept in rcx across a member store): link-time code generation knew that no pointer reaches the global, a
  lone unit has to assume one might. Give the global internal linkage in the unit: `static T* g_X;   // 0x...` plus a small
  non-static function that assigns it, so that it is not taken for a constant (g_pAllocator needs none: GetAllocator() assigns it;
  copy D2R/Allocator.h into the unit with `static IAllocator* g_pAllocator`). Solved 0x14114CB50 on the first try and
  then 0x141122270, 0x141331D80 and 0x140771B60, each stopped by 20 to 60 other forms. Say in a comment that it is non-original.
- **The lea of a base's vtable, then its member loads, below the store of the member destroyed before it** (0x1412F7BF0, 0x1412E0420,
  0x1412DE110): a barrier moves the lea too. Make that member's vtable store volatile (`const void* volatile pVtbl;`) and read the
  base's members through volatile: `(*(Host* volatile*)&pHost)->Remove(*(int volatile*)&nId);`.
- **A non-polymorphic base destroyed after the polymorphic one behind it** (0x1412F7BF0): `struct R : Plain, Poly` puts Poly first in memory
  and still destroys it first.
- **Members cleared after the next one is loaded** (`mov rdi, [rbx+0x28]` before `mov [rbx+0x20], 0`, 0x140FF4380): plain pointer members and a
  free function `Delete(p); p = nullptr;` in the destructor's body, not an owner class with a Reset().
- **Two walls among the deleting destructors, not worth permuting again**: (1) `this` in rbx and the released pointer in rdi where ours
  swaps them (0x141475C50, 0x140CE09B0, 0x140F5B670, 0x140942B30): the original's registers were chosen while operator delete's null
  check was still there (`__assume(this != nullptr)` brings the check and the registers back), as in the 0x141325200 family;
  (2) a register the original saves and never uses (0x1412BA7B0 rsi, 0x140F39E10 and 0x140AC1EB0 r14).
- **A chain emptied from its head** (`jmp` back to the bucket's load, the index stepped only when it is empty, 0x1401F3980): one
  loop whose body either removes the head or does `if (++i >= nBuckets) break;`. A nested while rotates and tests twice.
- **A virtual or free call whose second argument is moved first** (`mov rdx, rdi; mov rcx, rax`, 0x141295A60): bind the first
  call's result to a reference and call a member function on it.

## Families and generated code (chat 2r-9zy1, 2026-12-21)

- **Copies of an open function.** `tools/family.py --groups` lists open functions that are the same code apart from the
  addresses they use (570 groups, 2,026 functions when it was written; EnTT's `registry::assure<Component>` alone is
  125 + 43). Match one member, then `tools/family.py <VA> --twin <solved VA> --try` ports it: every address the source
  marks is moved to its counterpart, vtable slots and strings included. Prefer a function with many copies.
- **Protobuf messages are generated, so generate them.** `tools/pbdecode.py` (ByteSize, MessageSizeNoVirtual),
  `tools/pbserialize.py` (SerializeWithCachedSizes) and `tools/pbtoarray.py` (SerializeWithCachedSizesToArray,
  WriteMessageNoVirtualToArray) read a message's fields out of the function by emulating it on a made-up object, one
  has-bit at a time, and write protoc's own source. Try them (`--try`) before writing one of these by hand.
- **The order around a static's TLS read.** When only a few instructions around `gs:[58h]` come in another order after the
  PGO layout, that is the scheduler after LTCG folded `_tls_index`; `match.py` puts them in the image's order itself
  when they do not depend on each other (`tools/tlssched.py`). Do not look for a source shape that does it.
- **A null test the compiler drops.** The original tests a pointer the loop condition already proved non-null (an
  iterator's `operator++` that LTCG inlined late). Write that test as an unsigned compare, `if (pNode > (Node*)0)`, and
  where the first element is tested, `if (pNode <= (Node*)0)`: the same instruction, and the compiler no longer connects
  it with the loop condition (0x140153C70, 0x1405F6C40: 76 functions).
- **The STL as shipped.** `<vector>` and `<algorithm>` may be included, and code that uses them matches when it is written
  as published: `aCalls.erase(std::remove(...), aCalls.end())` was EnTT's `sink::disconnect` at the first try
  (0x140173F20), where hand-written loops were 3 bytes off.

## EnTT 3.6 as published (chat 2r-9zy1, 2026-12-21)

- `Source/Include/entt/` is EnTT 3.6.0 (MIT), the version D2R's asserts name (`package_cache\entt\3.6.0.2`). Include
  `"entt/entt.hpp"` in a `std:c++17` unit and instantiate the library's own template: 0x1404E2890, `internal::invoke` of a
  function with four arguments, is one line. D2R's differences are marked `D2R:` in the headers.
- Name the instances a unit only refers to with a declaration of the specialization and a trailing marker:
  `template<> bool entt::meta_any::allow_cast<Foo*>();   // 0x...`. Where a header makes the instance itself, a line
  `// 0x... instance:meta_any::basic_vtable<void>` does the same.
- An argument's kind shows in the order the call sets its arguments up: a small class passed by value (even one that fits a
  register) is set up before the ones that go through a pointer; an enum or a plain pointer after them.

## Protobuf descriptors, callables, small arrays (chat 2r-cx7a, 2026-12-21)

- **protobuf_AssignDesc** (0x1406A2350 and 116 more; `contrib/families/pbassign`). The reflection's constructor takes the
  descriptor, default instance and pool by `const&`, so each global is read where it is stored, not at the call; it
  stores the descriptor and default instance first, reads the pool, then stores the vtable. When the original computes the
  next message's descriptor before it stores the reflection, keep both in locals and store them afterwards. Offset
  tables that several empty messages share at one address need a name each, or the compiler reads the address once.
- **A member argument that a call's result comes before** (`Merge(from.Get(i), Add())`): in C++17,
  `Add()->MergeFrom(other.Get(i))` reads the element after the call. A plain-function version of the same line was one
  byte off in the SIB order (0x1406B4910).
- **`movzx eax,[string]; neg al; sbb r8,r8; and r8d,N`** is `*szText ? strlen(szText) : 0` on a literal LTCG saw too late
  to fold. Declare the literal as `extern const char g_...[N + 1];` with its marker and take the length from the array
  (0x140BC1320).
- **Callables held in a 40-byte slot** (0x141326A60, 0x141326F00): assignment builds a temporary, clears the slot,
  moves; `Swap` (0x141095C00) builds a temporary and swaps. A function object with captures goes in by value to the
  constructor that allocates; that is what lets its slot be shared the way the original does.
- **An empty string beside zeroed members**: write the capacity as a 63-bit and a 1-bit field, as in 0x1401F2BE0. A plain
  64-bit store is merged with the size into one 16-byte constant (0x141326950).
- **meta_getter of a type that needs the heap** (0x1407BEB40): take the member's address into a local before the vtable
  store, and put the new object in a local before it goes into the any. The size of the string's buffer is in the
  allocation and, for the setters (0x1404D9540), in the stack frame.
- **SmallArray::SetCapacity** (0x14077D620, 0x140782800): count and heap flag share one word. Read the word into a local
  and test the flag from it once; the element pointer tests the word again. The bytes are copied by index, and the
  size is worked out inside the copy helper.
- **One class name, one layout.** Copies of a function over different classes need a class name each. Fifteen setters
  with equal bytes were sent back because all of them said `Class_1404D9540` with the member at a different offset.
- Open: two `GOOGLE_CHECK`s in one function, each with its own stack slot (0x141399010, 14 functions; probably also the
  788 and 792 byte ones). Ours share a slot whatever the scoping, types or helpers; everything else is equal.

## Protobuf ByteSize shapes (chat 2r-23xb, 2026-12-22)

- Has-bits mask 0x1fe: when a repeated field comes first (it owns bit 0), protoc 2.6.1 starts the first block at the
  next field: `if (_has_bits_[1 / 32] & (0xffu << (1 % 32)))`. MSVC folds that and the one has-test inside into
  `test eax, 0x1fe / setne / test al, 2 / setne / test al, dl` (0x14115F930; the same code at 0x1410FF650's second
  block uses `0xffu << (8 % 32)`).
- Default instance: if field 1 reads it inside its null branch and the image then loads it into a callee-saved
  register, field 1's accessor reads `default_instance_` itself and a local copy starts right after field 1
  (0x1411043D0, 0x1410FF650). A load at the top of the block is a local before field 1 (0x1411E1A80, 0x1411D7E40).
- A repeated field of messages whose ByteSize LTCG inlined, with the elements' default instance in a register for the
  whole loop: `int i = 0; if (field_size() > 0) { const T* d = T::default_instance_; for (; i < ...; i++) ... }`
  with the element's ByteSize taking `d` (0x14119D500, 0x1411A08F0).
- A string sized as `(total + varint) + (length + 1)`: read the length once into an int and write
  `total_size += 1 + (VarintSize32(n) + n)` (0x1411482D0). The forms `(varint + 1) + length` (0x141102AB0) and
  `total + 2 + (varint + size)` for a sub-message (0x1410F9A60) are still open.
- A message's ByteSize called directly (not virtually) on a field needs the qualified name:
  `field().Message_X::ByteSize()`.

## Protobuf functions the drafting tools leave out (chat 2r-8osc, 2026-12-21)

`tools/pbdecode.py`, `pbserialize.py` and `pbtoarray.py` with `--try` match most open protobuf functions as they stand; try them (plain, `--own`,
`--ipra`, `--helpers`) before anything by hand, also on functions released before the tools existed. Where they stop:

- **"is not slot 9 of a message vtable"**: a *lite* message. Its unknown fields are a string at +8 (has-bits +0x30, cached size +0x34, first
  field +0x38), its base is `MessageLite`, it writes sub-messages with the virtual `WriteMessage` (or `WriteMessageMaybeToArray` where slot 0x50
  is called) and ends with `output->WriteRaw(unknown_fields().data(), (int)unknown_fields().size())`: 0x141342E80, 0x141355DE0.
- **"no default instance for the member"** in a ToArray function: a call to 0x1409F2A80, `WriteFixed64ToArray`, which the tool does not know.
  Define it in the unit like the writers in wire_format_lite_array_ltcg.h (0x141179450).
- **A message with an extension range**: ExtensionSet (0x28 bytes) at +8, unknown fields +0x30, has-bits +0x38, cached size +0x3C. The range is
  written before the unknown fields by 0x140A32C30 (stream) or 0x140A39040 (array): 0x141213CC0, 0x1412207D0, 0x141217560, 0x141217240.
  A sub-message whose cached size is read at +0x3C is one of these.
- **A ByteSize that differs only around its repeated fields**: put the repeated blocks in another order; the draft has them by offset, the
  original by declaration (0x141199A30, 0x14119C6E0).
- **One byte, the SIB order of a repeated string's element load**: a compiler tie-break, open (0x14136A5D0 lists what has no effect).
- **An erase's `first != last` that the compiler threads away**: compare the byte distance, `(char*)first - (char*)last` (0x1402EE5F0).

## Growing an array, near twins, protobuf merges (chat 2r-cx7a, 2026-12-21)

- **Growing an array** by half plus 8 (188 functions hold this code: `test n,n; jne; lea r,[n+8]; jmp; mov eax,n; lea r,[n+8]; shr eax,1`).
  Keep the two arms and the overflow test in the second:
  `if (!n) g = n + 8; else { g = n + 8 + (n >> 1); if (g < n) return ...; }`. Where the original computes `index + 1`
  again after growing, declare `n` inside the `if (index >= capacity)` block and write `size = index + 1` after it
  (0x1408CFDE0, 0x1407761B0, 0x140E8AF90); where it keeps it in a register, declare it before the `if` (0x14077BC90).
- **A realloc helper that shares its `return false`**: write `if (!p->SetCapacity(g)) return false; return true;`, not
  `return p->SetCapacity(g);` (0x14078B190, 0x140ED0190).
- **A guard object's stack slot**: an early return (`if (!x) return this;`) instead of a block around the guard moved it to the
  other home slot (0x1408D2B50).
- **A stack cookie with a 12-byte vector**: the vector holds `float a[3]` filled in a loop and is copied by a constructor that
  loops as well; three named floats give no cookie (0x1408C7630, 22 bytes open).
- **A sub-message merge** (`mutable_x()->MergeFrom(from.x())`) needs `// iblis: std:c++17`: the object is evaluated before the argument.
  The same goes for `factory()->Register(name, fn)`.
- **A has-bits test with another mask than 0xFF**: protoc shifts the mask by the block's first field, `0xffu << (1 % 32)` is 0x1FE (0x141379FB0).
- **An unused save of r14** (0x1408CDF00, 0x140E918B0, 0x141325200): the original dropped a value after allocating registers;
  the callee-saved registers are then shifted by one against ours. No source found yet.
- Before writing anything by hand, run `contrib/families/near/near.py` and `sim.py`: a solved function that differs by one offset is
  the cheapest start there is.
- **Protobuf parsers** (`MergePartialFromCodedStream`, 300 to 3,000 bytes): `contrib/pblite/pbparse.py`. A field pointer that is null gets
  `Allocate(size, 16)` and the message's constructor inline; a second inlined sub-message stops our inliner at ReadVarint32's fallback, which
  needs forcing; a declared packed field tests its packed tag first, and its unpacked reader still gets the packed tag (0x14112C920).

- **The epoch pointer across `_Init_thread_header`** (matcher change the owner left to chat 2r-cx7a, 2026-12-21): tools/pgo.py adds the TLS
  slot to the epoch's offset (`mov B, SECREL; add B, [base]`) also when the offset sat in rdx, r8 or r9 and the next call is
  `_Init_thread_header`: that function takes one argument, in rcx, so the register is dead there. Any other call still refuses. No
  solved function's image has the unmerged form, and the 19 that use the merge still match. It opens the static property tables
  (0x1401AE120 and about 60 more; `contrib/families/near/gen_prop.py`).
- **Property tables that return nothing**: when the second guard ends in a tail call of `_Init_thread_footer` with no `lea rax` anywhere, the
  function is `void` (0x140481990).
- **A virtual call on a local whose vtable is known** (`lea r13,[table]; mov [obj],r13; ... call [r13+8]`): our compiler folds the slot's address
  (`call [rip+8]` or an early load). A `memset` of a member in the constructor, followed by the real zero store, keeps the forwarding late: the
  memset itself disappears and the call goes through the register (0x141327130).
- **The same flag byte tested at the start of both arms** (`jne; test byte [p],1` ... `test byte [p],1`): one spelling makes MSVC move the load
  above the branch. Read it through another type of the same size in one arm (`signed char`), not `volatile`, which stops stack slots from being
  shared (0x141327130).
- **push_back of an element that may live in the array**: grow with `Reserve(nCapacity + 1)`, not `nSize + 1`, and construct in an `if`/`else`
  (one placement new per arm) after naming the slot; a `?:` selects the address first (0x1407BC530).

## Aliasing, EnTT accessors and home slots (2r-9zy1, 2026-12-21)

- **A register swap that no reordering moves can be aliasing.** `__restrict` on the object parameter solved the generated
  message destructors (family of 11, 0x14114AA90) that had been released eleven times over `this` and the string in
  rdi/rsi. Try it on every pointer parameter before giving up on a swap.
- **EnTT try_get** (`registry.try_get<T>(entity)`) comes from the published header: `#define ENTT_PAGE_SIZE 1024`, include
  entt/entity/storage.hpp, cast what the out-of-line assure returns to `entt::basic_storage<Entity, T>*` and write
  `pPool->contains(e) ? &pPool->get(e) : nullptr`. The header repeats the sparse page load as the original does; a
  hand-written lookup keeps it in a register. sizeof(T) is the factor of the index (0x1404DD630 and 24 more).
- **The renderer's class registry** (`CLayer...` names, 0x14077BD00): statements of the form
  `pLast = pLast->Add<T>("Name", &field);`, not one chained expression (0x140EEAC10).
- **A local in another home slot** than ours is accepted now, under the rules tools/homeslot.py states (0x140777100).
- **An allocation-tracked constructor** (0x14077DE40): reference counts are volatile, so they stay two dword stores.

## Near twins, second pass (chat 2r-cx7a, 2026-12-21)

About 200 functions came from solved ones that differ by a member, a size or an argument (`contrib/families/near/`: `sim.py`, `neardiff.py`,
`nport.py`, then the edit by hand). What the ones that did not match at once needed:

- **Zeros stored as immediates** (`mov qword ptr [rax+18h], 0` three or more times, no `xor reg,reg`) after an allocation: one of the members
  is written byte by byte, as `alloc_null.py`'s families are. An `int` as four `unsigned char`s was enough in 0x141101440, 0x1410F6530,
  0x141106740 and 0x1410FA6F0; a last qword as `unsigned char[8]` in 0x1410F58A0; both, with the eight stores written out and not looped, in
  0x1406EE010 and 0x1411B23D0 (a loop puts the vtable's `lea` after the first store). The same trick holds outside allocators: 0x140C6B880
  and 0x140C78E80, a derived constructor that clears two members around its vtable store.
- **A generated message whose zero stores do not share the has-bits' register** (`xor eax,eax` for the has bits only): clear the has bits last,
  after the strings and the numbers (0x1411F5A10).
- **`mov eax,[rcx+10h]; test al,1`, not `test byte ptr [rcx+10h],1`, at the start of an `IsInitialized`**: the field is required.
  `if ((nHasBits & 1) != 1) return false;` comes first, then the usual `if (has_x()) if (!x().IsInitialized()) return false;`
  (0x141216640, 0x14119B020).
- **A callee's argument register that is never set** (`mov rdx,[node]; test rdx,rdx; je; call`): the callee takes a context first that link-time code
  generation dropped. Look the prototype up in build/registry.json and pass 0 (0x1410C12C0, 0x140BEEB40).
- **The same virtual function overridden in two class templates**: match.py finds a marker on a class template's function by the function's name
  alone, so two templates cannot give the same name two addresses. Make the second a plain class and define it before the template (0x1412902C0).
- **A pointer adjusted back to the whole object** (`lea rdi,[rcx-90h]`) in a deleting destructor: assign to the parameter itself
  (`pBase = (char*)pBase - 0x90;`), not to a new local (0x14146A160 and five more).
- **Release loops over a counted array**: `lea rdi,[rax+rsi]` against `[rsi+rax]` is `pEnd[i]` with `pEnd = p + n`, against `p[n + i]` (0x140FA61C0).
- **`imul` element sizes** in resize functions: only the element's struct changes; `#pragma pack(4)` for sizes that are not a multiple of 8
  (0x140255210, 0x14020B620, 0x1402782C0 and seven more).
- **Tool limit**: an argument set-up match.py strips can push a branch past 127 bytes in ours that is short in the original (0x1413193D0: `je` over
  exactly 127 bytes). Stripping does not re-encode it; the source is right.

## The retail build is profile-guided, and we can run that build (2r-9zy1, 2026-12-21)

- `tools/pgodiag.py` compiles a candidate the way retail was built (/GL, /LTCG, /GENPROFILE, a training run, /USEPROFILE)
  and prints the code. It is a diagnostic: when a difference looks like scheduling, it tells whether the source or the
  build is to blame. Plain /LTCG puts a thread-safe static's initialiser out of line, the profile build puts it inline
  as the image does.
- **protobuf_AddDesc_*** (161 functions, 700 to 7,000 bytes). The shape: a local `static bool already_here`; two
  GOOGLE_CHECKs with the .pb.cc's `#line`; `InternalRegisterGeneratedFile` as an inline with the factory in a local;
  `new X` with the constructor inline (`nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits));`, the empty string read
  into a local right after its initialiser); `InitAsDefaultInstance` as an inline method; the default instance pointers
  file-local (`static`), because the link knew nobody takes their address (0x141198B10). **Corrected 2026-12-21:** an
  earlier version of this note said no source gives the run-once test before the temporaries' flag, and match.py had a
  pass for it (pgoflag.py). The file-local pointers give it; the pass is gone.
- **A link-time build of one unit gives no gains (lane 1, 2026-12-22, tried and dropped).** A prototype mode compiled
  the unit with /GL, linked it /LTCG into a DLL against neutral stubs (one zero data block per external, no profile),
  read the target's code back with its relocations and unwind data, and judged it with the normal comparer. On 10
  protobuf AddDesc functions and the parked register-choice functions (0x140E82410, 0x140BF5040, 0x140CA5BF0,
  0x140929B20, 0x140479320, 0x14083D590) it gave the per-unit code or worse, never a match. Two AddDesc functions
  in an earlier form (0x1406AA4A0, 0x1406B9CF0; both match on their own now) keep the per-unit order under plain /LTCG; only a real
  profile-guided build (tools/pgodiag.py, with a merged profile) gives the image's order, and then with other
  registers. The prototype is kept outside the repo: /mnt/project-files/d2r/lane1-ltcgbuild.py and
  lane1-ltcg-mode-match.patch. (pgodiag.py's VA mode can find a declaration's marker instead of the definition's; its
  name mode with a training count of 0 avoids that, and a training run that crashes leaves no profile without failing.)
- **An unreachable register restore after a tail call** (0x14005FB00, 0x14005FB00) stays a difference: the image keeps
  such restores in 877 other functions, so removing ours would not be a rule.

## match.py --ltcg: what the linker's code generation makes of a unit (2r-9zy1, 2026-12-21)

- `/LTCGOUT` makes the toolset's linker write the code it generates as an ordinary object, so a unit can be compiled with
  /GL, linked with /LTCG against stubs for its callees, and compared. **A diagnostic only** (coordinator, 2026-12-22): the
  stubs do nothing, so the linker may drop arguments nobody has checked, and a match found this way is not accepted.
- Worth a look for one thing: two temporaries kept in separate stack slots (0x141497D20: frame 0xC0, 0x80 on its own) are
  the link's doing. 2r-8osc's padded second LogMessage gives the same frame in a plain compile.
- About 1,600 released sources judged again this way: some 20 near misses equal, nothing beyond a distance of 15.

## UI factories and other member-store constructors (2r-cx7a, 2026-12-21)

- **Two zero registers in one block** (`xor eax, eax` and `xor ecx, ecx`, each stored from): the second one belongs to members
  zeroed as a block. Write those with `memset(&member, 0, sizeof(member))`, the others with plain assignments
  (0x140C56DC0, 0x1401B02F0, 0x140C629A0). 0.0f does not do it: float and int zeros share a register.
- **`xor eax, eax; lea rcx, vtable; stores of rax; mov [rbx], rcx` with the vtable last**: a `volatile` vtable pointer assigned
  just before the last member (0x140C39310, 0x140C6FE60, 0x140C50250, 0x140C73DB0).
- **A byte pair stored before the vtable, the other members after it**: assign in that order; the store order of a constructor is
  otherwise the source's for equal registers, so read the source order off the image.
- **A callable built in place**: when the functor's stores come out behind the vtable's, assign the functor's members before the
  holder's vtable, one by one (0x140BB7090). The 0x20-byte functors (0x1404AA690 and 3 more) still differ by xmm0/xmm1.
- **Copies through two different xmm registers** (`movsd xmm1`, `movsd xmm0`): two separate 8-byte structs, not doubles, which
  go through rax (0x140E82CD0).
- **An unused frame or a copy to the stack before `mov eax, [rsp+..]`**: the code copies the whole table row to a local
  (`Row tRow = g_Table[i];`), then reads one member (0x140F81670, 0x140F817E0).
- **A field read earlier than its use** (`mov edx, [stride]; mov eax, [count]; test eax, eax`): the compiler sinks a plain read
  past the test; a volatile read keeps it (0x140EDE030).
- **Judged again with the /GL + /LTCG build, no change**: 41 "register choice" and "scheduling" near misses of this chat, among
  them 0x141097A60, 0x141364BD0, 0x1404AA690, 0x1410EBBC0, 0x140A9F400. That mode does not explain these.

## protobuf_AddDesc, the rest of the shape (2r-9zy1, 2026-12-21)

`contrib/families/protobuf_adddesc.py` writes these from the disassembly; 139 of 161 match. What it took, useful elsewhere:

- **Whole-program knowledge of a pointer.** Where the original keeps a global pointer's value across a store through
  another pointer, or picks another register for it, declare that pointer file-local (`static T* g;   // 0x...`): the link
  knew nobody takes its address (0x141198B10; the shared empty string, 0x14138F740).
- **A real constructor returns `this`.** `mov rcx,rax; call X; mov [g],rax` with no saved copy of the pointer is a call to
  a constructor: declare `X();` with the marker, not a function taking the object (0x141145290).
- **`new T()` on plain data** gives `xor ecx,ecx; mov [rax],rcx` (or `xorps`/`movups` for 16 bytes); a constructor that
  zeroes the members does not (0x1410EFAA0).
- **`*pData = 0` and `aBuffer[0] = 0`** in an inline-buffer string's constructor place the byte store differently
  (0x14138F740).
- **An 8-byte zero over two ints** (`nCachedSize` and `aHasBits`): the int first, then `memset(aHasBits, 0, 4)`.

## A second pass over what came back (2r-cx7a, 2026-12-22)

- **"Verifier could not reproduce the submission" usually means a name, not code.** 43 such functions were open; 39 of their
  last sources still compared byte-equal and only disagreed with names, prototypes or global types that were verified after they
  were submitted. `contrib/families/near/bounced.py` lists them; `autofix.py`, `confix.py` (names, global types) and `subm.py`
  (protobuf sub-message MergeFrom) settle most without a thought. Look at it before opening something new, and check your own
  chat's submissions there: nothing else tells you that one came back.
- **A port must take the strings from the image too.** `nport.py` moves addresses, not text: for a protobuf AddDesc run
  `addfix.py` (file path, first line, descriptor size, .proto name). Two vtables that share one address in the twin may be two in
  the target: a `lea rsi` kept across two objects in our code is the sign (0x1411A76C0).
- **`cmp; mov byte [flag], 0` or a skipped store**: a `je`/`jl` target a few bytes off tells whether a clearing store belongs
  inside or outside the `if` (0x140B8FEF0, 0x140F39600 outside, 0x140C2E750 inside).
- **`test rdi, rdi` before the free in a deleting destructor** survives only when the members before it are destroyed through
  their own member function (`tOptional.Reset()`); a direct `pThis->bHasValue = false` tells the compiler pThis isn't null
  (0x140D2E3B0).
- **A settings accessor** (0x140094CE0, 0x140094560, 0x140093620): a class derived from the common setting whose constructor
  passes a callable holding a plain function (vtable 0x14162DCA0, then the function) and sets the vtable 0x14162E248.
- **Widgets looked up by name and type** (0x140C896F0, 0x140155070): the `FindTyped<pfnType>` template of 0x140C37320.
- **A 24-byte record copied `movups` + `movsd`** is a plain struct of 24 bytes; giving it a copy constructor over two parts
  adds biased pointers (0x14027F010).

## protobuf_AddDesc, what the last forty needed (2r-8osc, 2026-12-21)

All but 0x141117700 are submitted. The rules that decided them, most useful first:

- **Where the has-bits memset goes.** protoc's SharedCtor ends with `::memset(_has_bits_, 0, ...)`, after every member. Written right after
  `nCachedSize = 0`, a zero store floats above the vtable's `lea` (0x141330390). Read it off the empty string's load: into rcx, the memset is
  last; into rax, it follows `nCachedSize` (0x14117E330, 0x1411C7F50). Members in the order of their offsets settle the rest (0x1407A7C80).
- **A zero store of 2 or 4 bytes that did not merge with its neighbour, or did, is several bools.** `mov word [rax+38h], r14w` is two bools,
  a dword that stays alone beside mergeable ints is four (0x1406DD530), `mov word [..], imm` is bools with default values (0x14121B920).
  Repeated fields are `{pointer, int, int, int}`: a qword zero after the pointer is two ints. The merged stores also count in register allocation:
  with the wrong member types two constants swap r12 and r15 across the whole function.
- **r12/r15 swapped and nothing else**: write some of the `new X` as `void* p = Allocate(...); g = p ? new (p) X : nullptr;`. The second null
  test lowers the weight of what the constructor uses (0x141332DF0: only the objects without strings).
- **Two CHECK messages with a stack slot each** (frame 0xC0 instead of 0x80): give the second temporary a type of its own with the first one's
  size as unused room in front (0x141399010 and the 35 after it).
- **Oneofs**: the case member is an array (`aOneofCase[0] = 0;`, 0x14120A3A0). `X_default_oneof_instance_` is a plain struct made with
  `new X()`, parentheses included (the xorps/movups zeroing); its fields are assigned through the global inside InitAsDefaultInstance.
- **Extensions**: `RegisterMessageExtension` is inlined with its own GOOGLE_CHECK, which folds but leaves its temporary's flag test (`test sil, 4`);
  the identifier is `new ExtensionIdentifier(number, X::default_instance())` (0x14123A800, 0x1407A7C80).
- **Message with extensions**: an empty tree at +8 whose two links point at itself, a member with its own inline constructor (0x14121F9A0).
- **A default string** is `new String("text", length)` (0x1412132A0).
- **Reading a diff**: match.py leaves the link-time object behind when both builds differ, so a side-by-side of candidate.obj shows other
  registers than the plain compile it reports on.

## Open a gap in an array, and constants LTCG passed in (2r-m15k, 2026-12-22)

- **Solved: the vector's InsertGap for one element** (0x1401F8280, 0x140BD6DD0; returns `{first, end of the old elements, last}`
  through a hidden pointer; released many times as "register choice and loop shape"). The source is the one for a variable
  count (0x1400A5ED0) with the count as an ordinary, **not const**, local: `unsigned long long n = 1;`. The original
  function takes n, and LTCG replaced it by the value every caller passes.
- **When the parameter's register is still saved at entry** (`mov [rsp+20h], r9` with nothing reading it, 0x1408A6F20): keep the
  parameter and assign it, `n = 1;`. The dead store and the use of its home slot for spills both come out.
- **The whole family is done** (0x1400CC7E0, 0x14007B9F0, 0x1408505F0, 0x1409340C0, 0x14090F4C0, 0x1408A6F20 and copies): one source shape,
  `nIndex` read before or after `nOldSize` as the image loads them. Take any of them as the model.
- **A SIB's base and index the other way round** (`[rsi+rax]` against our `[rax+rsi]`, one byte): it follows how the operands reach the
  expression, not how it is written. Taking an inlined helper's arguments **by const reference** (copied to locals inside), or naming
  `T& t = *p;` before using it, turned them round in 0x1408A6F20 where every spelling of the sum did nothing.
  When the same element is read twice and only one of the two loads is turned round, read both through one inlined accessor that
  holds the base in a one-member struct and indexes through a reference to it: `S<T> s; s.b = p; const S<T>& r = s; return r.b[i];`
  (0x14074FBD0, 0x14077BD00). Names, other code in the file and extra locals have no effect. `contrib/automut.py` tries
  these forms with MSET=4, and `== / !=` against `<= / >` on unsigned values (`jbe`, `ja` for our `je`, `jne`) with MSET=3.
- **The capacity store's xor order, solved** (a `nCapacity : 63` bit field after growing by half; 10 near misses became equal, sizes
  114 to 624 B). The order follows how the new capacity was computed. The spellings, in the order to try:
  1. `nNew = nCapacity + (nCapacity + nCapacity / 2 >= nWanted ? nCapacity / 2 : nWanted - nCapacity);` for `mov rax,old; xor rax,new`
     (0x1400C0520, 0x1410A2A10, 0x140BD4EB0, 0x140BD5420); as a `const unsigned long long&` for `mov rax,new; xor rax,old` with the
     same `cmovae; add` (0x14090DE90).
  2. `nNew = nWanted; nNew = BlzMax(nNew, nGrown); nCapacity = nNew;` for `mov rax,new; xor rax,old` (0x140860880, 0x1409B9CC0; with nWanted a
     reference to the new size in 0x1400CC7E0). BlzMax takes and returns const references: `b >= a ? b : a`.
  3. `nNew = nMax; nCapacity = nNew;` (0x1401F8280).
  4. The array is one global (LTCG filled in `this`): declare its capacity word `static long long g_...;` instead of extern and cast it. The last
     xor then goes into the other register (0x140176C40, as in 0x14092D280).
- **Why it matters elsewhere.** With `const n = 1`, a literal 1 or an inline getter, our front end folds
  `pData + (nOldSize - n)` into `pEnd - 8` at once. LTCG's constant arrived later, after the address arithmetic was split
  up, which is what a plain local does. Signs of it: `lea rdx, [rbp-1]; lea rdx, [r9+rdx*8]` beside an `[r9+rbp*8]`
  that is already there, and byte offsets (`[rdx*8+8]`) kept in a register across a reload of pData. Try it wherever a
  count, a flag or an element size looks like a parameter that had one value.
- **`__declspec(align(8))` on a callable passed to a blz::function** (0x141082BE0): a capture struct of 0x40 bytes or more sits
  at an 8-aligned slot in the original, which also turns our `movdqa` into its `movdqu`.
- **A constant LTCG passed into a function that was then inlined**: write the member with its parameters, `__forceinline`, and let the compared
  function be an outer one that calls it with a plain local, `unsigned long long n = 1; return g_tTable.InsertGap(pPosition, n);`. It gave
  the four pointers of a move loop that `n = 1` inside one function folds into two (0x14092D420, 1007 to 18 bytes).
- **A constant kept apart from the arithmetic** (`imul rcx,rax,15180h; sub rbx,rcx` where ours multiplies by the negative and adds): put
  the constant in a plain local, `int nDaySeconds = 86400;` (0x140C818F0).
- **An erase in an unsigned-count array** (0x1409538C0: `edx = i; dec ebx`, `size - edx`, `tail + ebx`): `RemoveRange(const unsigned int& nFirst, const
  unsigned int& nLast)` called with `(nIndex, nIndex + 1)`. By value, or as RemoveAt(nIndex), our front end folds it to size - 1.
- **Several temporaries in home slots passed to one hash each** (0x1400785A0): one helper that takes all the values by const reference
  (`HashBools(h, n == 1, n == 2, ...)`), not nested calls. The parameter it replaces is assigned first, `nKind = 1;`, which leaves its spill.
- **Two zeroing stores as immediates, one shared tail** (where ours keeps a zero register and duplicates the tail): a member `Clear()`
  (0x1409538C0).
- **contrib/vary.py** compiles every combination of the choices in a template (`{{a||b}}`), about 40 a second, and ranks
  them by differing instructions: 500 to 700 shapes in under 20 seconds. It found the lesson above.
- **Only the stack slots' order is wrong** (bytes and size equal but for rbp/rsp offsets). What moved slots, in the order to try:
  1. Declare the object where it lives and hand it **by reference to a `__forceinline` helper** that holds the rest of the
     body (`{ String t; Accept(pCommand, t, ...); }`). The helper's own temporaries then come below it. Fixed 0x140BE0CF0,
     where the types, the scopes and the order of declaration changed nothing.
  2. Move one branch's body, with its temporaries, into a helper of its own, or leave early with `return` where there is
     an if/else (0x141090A80).
  3. An inner `{ }` round a job's Function, so that it shares its slot with an inlined helper's temporary.
  4. Under /GS the structs with a non-pointer array member (`unsigned has_bits[1]`, `u64 aInline[4]`) go above those
     without one; `void* a[4]` and plain members don't count. A capture on the stack may need to be a scalars-only twin of
     the one the job stores (0x141085560, 0x141090A80).
- **`// iblis: std:c++17`** evaluates the object of a member call before its arguments: it fixes a vtable store that ours
  puts above a getter's call (0x140BC5470). For a plain call, name the getter's result first and index after it.
- **`*p ? strlen(p) : 0` on a literal** that the image still tests (`movzx; neg; sbb; and`): read it through
  `*(const volatile char*)p` in the view's constructor (0x140BC5470, 0x140BE0CF0).
- **A real virtual class against a marked `g_` vtable global**: the vptr stores are scheduled differently. If only that store
  is out of place, write the class with its virtual functions (0x140BC5470).

### Registering a tracked class (0x140778400 and about 25 more; 2r-m15k, 2026-12-22)

One source shape gave 27 functions, all callers of 0x14077EA80. Start from `queue/submitted/140778400/candidate.cpp` (its object has an
out-of-line constructor), 0x140EDE6B0 (constructor inlined) or 0x140EE1960 (tracker registration inlined too). What decided each part:

- **The name lookup**: leave the chain walk with `break` and return the node after the loop. With `return pNode` inside the loop the compiler
  knows the node isn't null and drops the image's second `test rbx,rbx`. `return p ? &p->tInfo : nullptr` gives a cmov the image doesn't have;
  test the node and the address in one `if` instead.
- **`mov rbx,[rbx+8]` and `add rbx,30h` where ours uses rcx and rax**: the walk holds its node in a one-member iterator struct.
- **Two objects in one stack slot**: put the second one in a block of its own.
- **Stores in the order header, xmm pair, vtable**: the two reference counts are volatile (they are atomics), the vtable is set last.
  When the vtable store sits between members, the fields after it belong to the derived class: set the vtable at the end of a base struct's
  constructor and clear the rest in the derived one. An `{pointer, int, int}` array member keeps its two qword stores apart from its neighbours'.
- **Everything one home slot further (`[rsp+0F8h]` for `[rsp+0F0h]`)**: a release written with `std::atomic<int>` (`p->nRefs-- == 1`) leaves a
  dead temporary that takes the first slot. With `_InterlockedExchangeAdd` it isn't there (0x140EDE950).
- **An `int` argument that gets the wrong register across an inlined constructor**: pass it in a one-member struct whose default constructor
  sets it (`struct Index { int n; Index() : n(g_None) {} };`), by value (0x140F1E590).
- **Locals that start at the third home slot with nothing in the first two**: the function has two parameters it never reads (0x140FBC890).

### An inlined FNV-1a hash that keeps its seed in eax (0x14090BD40, 0x14090BF60)

`mov ecx,eax; mov eax,811C9DC5h; xor ecx,eax` with the seed loaded again in the empty case: the hash is an object with a constructor, a
converting constructor and a user-written copy constructor, returned by value from a helper that takes it by const reference
(`HashText(szName, NameHash()).nHash`). With a plain unsigned int the seed is folded or loaded once.

### A dropped first argument that decides the index register (0x1407E25B0)

0x1404CB310 and 0x140064A60 walk a bucket's chain, and their first parameter is never read. Pass the bucket index there: the image then has the index
in rcx (`lea rcx,[rbx-1]; and rcx,rax`). Where the image has it in rdx, pass null.

### Find a resource, queue a job for it, return the reference (0x1408DE350 and its six copies; 2r-m15k, 2026-12-22)

- **The found pointer stays in one register across later calls, and its null tests are gone**: the lookup returns it through a hidden pointer, and
  the link saw that the callee keeps none. Declare the lookup `__declspec(noalias)`; without it every use reloads the slot and tests it again.
- **`movzx eax,byte [rbx+0C8h]; cmp al,4` where ours compares memory**: an atomic load of the engine's own kind, a plain read with `_ReadWriteBarrier()`
  before and after it. A barrier only after it moves the register save in front; `std::atomic` and volatile make the pointer reload.

### Setting up a library: several objects made one after another (0x140776500)

- Where the image keeps the allocated pointer (`mov rbx,rax`) over an out-of-line constructor, wrap the class: a derived struct with an inlined constructor.
  Calling the constructor directly takes the pointer it returns.
- Two vtable stores with `lea` repeated for the same address are two tables the linker folded: give each its own `extern` name with the same marker.

### Registers in a find-or-create table (0x1408DE760, 4 instructions short)

- Two values with each other's registers (rbx and rdi) under a scoped lock: `Guard(T* pIn) : pLock(pIn) { Acquire(pIn); }` against `Acquire(pLock)`.
- A bucket or node pointer in a one-member struct changed the insert's registers; the plain pointers gave another order.

### A member's address kept in one register, `lea rbp,[rax+160B8h]`, where ours folds the offset into every use (0x1408DD0D0)

The original converted a pointer the linker knew to be non-null. Write the conversion with its null test and tell the compiler:
`Instance* p = Get(); __assume(p != nullptr); return p ? &p->tTable : nullptr;`. The test disappears, the address stays a value of its own.
References, handle structs, integer arithmetic and local copies all fold back. A cast from derived to base has the same hidden test.

From the same function: a value read before a callee and used after it (the key's text in r14) needs both callees `__declspec(noalias)` and a local
copy; and `compare_exchange(nExpected, 3)` with the constant 3, not with the variable just compared to 3: the variable costs a home slot.

### Job objects and small stores (0x14084B8B0)

A job that copies its task: set the flag through the job pointer, move the task into a local, then hand it to the callable, all in a member of the
smart pointer.

## A hash map's range handed to a by-value loop (2r-5fe7, 2026-12-22)

- **An iterator kept in memory** (`{node, bucket, end}` built at [rsp+20h], advanced there, copied to [rsp+40h] with
  `movups` + `movsd` on one path, built at [rsp+40h] on the other, then `movaps`): the range goes to an inlined function
  that takes the iterators **by value** (`template <class F> __forceinline void Each(Iterator it, Iterator e, F f)`, or
  a map's `Insert(Iterator it, Iterator e)`), and `Begin()` is `if (ppBuckets) { Iterator it(*ppBuckets, ppBuckets,
  ppEnd); if (!it.pNode) it.SkipEmpty(); return it; } return Iterator(nullptr, ppEnd, ppEnd);`. A loop written in the
  function itself keeps the iterator in registers (about 120 bytes short) whatever `Begin()` looks like.
- Where the loop keeps a second `test node,node` after the call, all of the iterator's tests are ordering ones: the loop
  runs while `it.pNode > e.pNode`, and `Next()` is `if (pNode > (Node*)0) pNode = pNode->pNext; if (pNode <= (Node*)0)
  SkipEmpty();`. Where it does not, they are the plain ones (0x1410C0F20). Solved 0x141450990, 0x141465B50, 0x1410C0F20
  and 0x1412B2580 (a string map's `operator=`: clear, then insert the other's range).
- **SRW lock calls and registers**: an RAII guard gives the lock's address its own local, which takes a register early.
  When everything is equal but the registers (or a callee-saved register is pushed and never used), try the plain
  `AcquireSRWLockExclusive(&tLock); ...; ReleaseSRWLockExclusive(&tLock);` (0x1404F91C0, 0x141450990). The other way
  round is known too (0x1412F8270).

## String capacity as 63 + 1 bits, and searching a near miss (2r-l13k, 2026-12-22)

- **r12 against r15 for the string capacity constant** (0x1413447E0 and 23 more): in a function that builds two or more empty strings inline,
  `nCapacity = 0x800000000000000F` keeps the constant in r15, the image has r12. Declare the capacity as
  `unsigned long long nCapacity : 63; unsigned long long bInline : 1;` and write `nCapacity = 15; bInline = 1;`: the same store,
  the image's register. All generated MergeFrom functions with two or more strings matched with it, and so did 0x140BB6B10, 0x141369290
  and 0x1411ECD80 (hash and key registers swapped, a zero in the wrong register). Try it wherever that constant is loaded.
- **A copied source's strings and callees' extra arguments** (0x140AD3D90): where ours saves rbx in a home slot and the image pushes it, the
  function may pass its third and fourth parameters straight through: nothing in the code shows it but the callee reading r8 and r9.
- **What a search over small edits found in functions given back as "register choice" or "scheduling"**: an extra block around a guard and
  the last statements (0x140BB38B0, 0x1404898A0), a condition or a dereferenced argument read into a local first (0x140BD8180, 0x140854EE0),
  a member read again where a local had been used (0x14145F4C0), one store moved up two lines (0x1412BC3C0), C++17 (0x1402DCFC0). None of
  them is exotic; try these before writing "register choice".

### More on map loops, small shapes (2r-5fe7, 2026-12-22)

- `mov rbx,[this+buckets]; test rbx,rbx` (the bucket pointer loaded once) comes from a loop over `Begin()` with a full `End()`.
  `cmp qword ptr [..],0` followed by a reload comes from `if (ppBuckets) for (it = First(); ...)`. (1413171D0, 1412F9A80, 141293DF0)
- A callee-saved register pushed but hardly used in a map loop: name the pair by reference, `Entry& tEntry = it.pNode->tEntry;`,
  and pass `tEntry.tKey` on; in the inlined `Find`, take `ppBuckets` in a local first. (141293DF0)
- Only jump targets or alignment nops differ: try the ordered tests, `it.pNode > (Node*)0` for `it.pNode`, `<=` for `!`. (141453C50, 1407550B0)
- `lea eax,[r-1]; test eax,eax` after a `lock xadd`: `long n = _InterlockedExchangeAdd(&nWeaks, -1); if (n - 1 == 0)`.
- Two temporaries sharing one stack slot: put each in its own braces. (141304D60)
- The result pointer read back through rax: declare the function as `T* f(T* pResult, ...)` with a `// iblis: differs` note. (1413144C0)

## A local held in memory form, and automatic rewrites of a near miss (2r-qssz, 2026-12-22)

- **"Register choice only" is often one local's form.** The compiler colours a local differently when it is read through a reference or is
  the only member of a small struct: `unsigned int nOld = p->nCount; unsigned int& nCount = nOld;` or `struct { long long v; } tDelay;`.
  It decided a base/index tie in a lea (0x140F426D0), rax against rcx for two loads (0x141061AF0) and the whole colouring of a retry loop
  (0x140ACDD30, 52 bytes). Which local it is can't be read off the disassembly: try each. A parameter copied to a local does the same
  (0x140CFD7F0). Label the struct form non-original.
- **contrib/automut.py** makes such rewrites itself from the closest source of any released function (about a hundred each, 10 seconds a
  function) and ranks them with match.py's comparison. Of the first 50 functions 13 or more bytes away, 4 became equal and a dozen got
  closer. Run it before you release a near miss, and on your closest source, not your first.
- **A saved register nothing uses, around an allocation** (0x141061AF0): a holder with a destructor (`Holder t{ New() }; if (t.p) { if
  (t.p->Init(..)) return t.Release(); t.Reset(); } return nullptr;`). Around a new hash node (0x1407E07F0): the key and value are one pair
  object with its own constructor, built with placement new.
- **`mov rdx,[hook]; mov eax,[value]; test rdx,rdx; je; mov ecx,eax; call rdx`** (0x140142030, 0x1401421B0): an inline
  `int Resolve(int n) { int r = n; if (g_pfnHook) r = g_pfnHook(n); return r; }`. A plain `if` or `?:` loads the hook into rax.
- **A packet copied with movsd into its own frame slot, fields then shifted out of it** (0x1400E2A80): a `#pragma pack(1)` struct longer than
  the 8 bytes that are used. At exactly 8 bytes the compiler keeps it in a register.

## Real names: the .proto files (2r-9zy1, 2026-12-22)

- **`Source/Proto/` holds Blizzard's own .proto files**, written out of the descriptors in the image by
  `tools/proto_sources.py`; 131 of 131 compile back to the same descriptor. Generated code (0x1407..., 0x140D6-7...,
  0x1411...-0x1414...) comes from these: look a message's fields, types and order up there before reading offsets.
- **`build/proto_names.json`** gives 707 messages their class, default instance and vtable, and 5,494 functions their real
  name (`bgs::protocol::EntityId::MergeFrom`). names.csv does not use it yet: the switch renames about 5,200 verified
  functions and is done in one coordinated step.

## A property table whose first property is a string or number (2r-9zy1, 2026-12-22)

- 0x1405EB950 and 21 more (`contrib/families/near/gen_prop.py` writes them). The property's kind came from a function in
  another file, which the link inlined after the compiler had moved the constants to static data. A barrier under a test
  that folds late, on the *next property's name*, gives that order and leaves no code: `if ((unsigned long long)szNext & 3)
  _ReadWriteBarrier();`. Label it non-original. 25 bigger tables still differ by the place of an `xorps` or a name store.

## Function-local statics: the language level and constant initialisers (2r-m2zg, 2026-12-22)

- **A static and `call [mem]` together mean C++14.** In a `std:c++17` unit, one function-local static anywhere in the function
  turns the calls through memory (`call [rdi]`, `call [rax+20h]`) into a load and `call reg`. All 174 solved functions with
  an indirect call ahead of a static's guard are C++14 units. Where a C++17 library is needed (EnTT), write the classes out by hand.
- **A static table with run-time initialisers that our compiler folds** (protobuf's oneof offsets in `protobuf_AssignDesc`):
  when every element folds to a constant the table becomes static data and the guard goes. `(_ReadWriteBarrier(), offset expression)`
  as the first run-time element keeps the guard and the `movdqa` of a constant with `movdqu`. Label it as not original.
- **Leading constant elements of such a table are static data**, and the pinned image's .data is all zero, so that function
  compares unequal in those bytes whatever the source (0x141203340: 3, 0x14138D1C0: 1). 0x141141C30's table is all run-time.

### Event broadcast: collect ids under a lock, then call each listener (2r-5fe7, 2026-12-22)

Twelve functions matched from one template: 0x141063EF0, 0x141068270, 0x1410684A0, 0x14106F9F0, 0x141078B30, 0x141078D80, 0x1410879D0,
0x1410946E0, 0x14109B1C0, 0x1410A22C0, 0x1410A2510, 0x1410A2760. What carried over:

- **A local array's fields stay in registers although its address went to a callee** (`xor r14d,r14d; mov [rsp+20],r14`, the pointer
  spilled to a slot of its own, the capacity tested with `bt r15,3Fh` at the end): LTCG knew the callees only write through their
  arguments. Declare those callees `__declspec(noalias)`; all of them, one missing brings the reloads back.
- **A callee-saved register is pushed and never used, and the values sit one register further on**: a scoped lock that keeps a pointer.
  `Lock(Section& t) : pSection(&t) { t.Enter(); } ~Lock() { pSection->Leave(); }` gives the unused register its low priority;
  `pSection->Enter()` in the constructor gives it rbx and shifts everything, and an `if (pSection)` in the destructor changes the code.
- A guard inside the function that returns the array by value (`Array Collect() { Lock l(..); Array a; ...; return a; }`) puts the array's
  zeroing after the lock call and folds the first capacity test to `test rdx,rdx`.
- `for (int n : tArray)` and a pointer loop differ in the registers of the loop; the range-based form was the original here.
- Listener arguments taken by value are copied to a stack slot at the call: the callable's `operator()(int n)` passes `n` to a virtual
  `Invoke(const int&)`; reference arguments go through as they are.

## A search loop the original leaves unrotated, and a list reference that stays in a register (2r-l11q, 2026-12-22)

- **`cmp key,[rax+8]; je found; mov rax,[rax]; jmp back`** (test at the top, no copy at the bottom) with nothing after
  the loop: the source tests the node for null and says that running out cannot happen:
  `while (p) { if (nKey == p->nKey) return p->pValue; p = p->pNext; } __assume(0);`, in C++14 (C++17 drops 3 bytes).
  `while (nKey != p->nKey)`, `for (;;)` and goto all rotate. Solved 0x140B95090 and eight copies that differ in the
  key's global; about 50 open functions between 0x140B85EC0 and 0x140BF16A0 have the same lookup inlined.
- **`mov r10,rcx; lea rbx,[rcx+0x28]`, `this` dying before the last use of a member's address** (0x141075DF0,
  0x14106ADB0, 0x141073E90): a reference to the member taken first (`List& t = tList;`), plus a placement new that tests
  its pointer (`if (pWhere) ::new (pWhere) Impl(...)`). Without the test the address is folded back into `this`.
  Where the reference stands (before or after the getter call) moves the lea.
- **Callables built from a member function and its owner** (`{vtable, function, 8 unset bytes, owner}`, 0x20 bytes): the
  unset 8 bytes are the empty placeholder a std::tuple puts in front of the owner. Give the bound object a move
  constructor that moves its two members one by one, so the function pointer goes straight to its place (0x14107FF80).

## Larger differences from a solved twin (2r-cx7a, 2026-12-22)

About 75 functions came from twins only 76 to 90 % alike (`contrib/families/near/sim.py 0.76 40 900`). What each kind of
difference turned out to be:

- **The same pointer loaded twice in one call's arguments** (`mov rax,[rdi+8]; mov r9,[rax+180h]; mov rdx,[rdi+8]`): the
  first member read is a `std::atomic` loaded relaxed. Load it into a local, then the plain int into another local,
  then make the call; reading either in the argument list swaps the registers (0x1412A0E80, 0x1412A1140).
- **`mov qword [x],3F800000h`** is `float f = 1.0f; int n = 0;`. The int's zero then stays in a callee-saved register for later
  zeroes, up to the null return (0x14064A530). Writing the constant as one 64-bit value loses that register.
- **`xorps` stores next to a `movdqa` constant stored with `movups`** are `_mm_storeu_ps` calls; struct copies, loops and
  memset give eight-byte stores (0x140ED48B0).
- **A loop over an inline array of objects with its count in rbx and pointer in rsi**: let the compiler destroy a real
  `Handle a[9]` member; a hand-written loop has the two registers swapped (0x14049D2B0).
- **A store of null the compiler should have dropped** (the hash map's second `pNext = nullptr`) stays when something in between
  may alias it (moving an owner), and needs a labelled volatile store when the value is a plain pointer (0x1412C3980).
- **0x10 bytes of frame nobody uses, below a big record**: the record is a member of a bigger local struct (0x1403FDF10).
- **Two release forms in one destructor** (`cmp eax,1` first, `lea eax,[rsi-1]; test eax,eax` at the last release) come from one source
  form, `fetch_sub(1) - 1 == 0`: the last use may take the register that holds -1. No second helper is needed (0x1404DB630).
- **A result address in rdx and an object in rcx** is a member function that returns by value; a free function has
  them the other way round (0x140BA1C80).
- **Setting accessors** have two more members: an apply callback at +0x140 (moved in place) and a validity test at +0x118, asked
  before a stored value is kept (0x140098620).

## Solved callees put in by machine, and the resource loader's callers (2r-cl16, 2026-12-22)

- **`contrib/splice_callees.py <VA>...`** does what "What the caller knows about its callee" above describes: it copies the source of each solved
  callee into the near miss, in an unnamed namespace of its own, and judges it. It turned given-back "register choice" functions
  into matches as they stood (0x140F7F120, 0x140F7F1A0, 0x1414E2EA0, 0x14024C840). Run it after a callee of a near miss gets solved.
  A cast function pointer to the copy (`(Ret(*)(...))&copy`) loses what the compiler knows; call the copy directly, casting the arguments.
- **`__declspec(noalias)` on a declaration** (label it non-original) is the other half, for a callee that is not solved: the compiler then keeps
  values it loaded from memory the callee cannot reach. Write it out on the declaration; behind a macro the consistency check reads it as a type.
- **Callers of the resource loader 0x14074A160** (about 50) are one shape; 0x14059A3E0, 0x140C25220, 0x14086FF90 and 0x1405DFCB0 are templates:
  `Load` is a noalias method that returns `{handle, bool}` by value; `Handle tResource(loader()->LoadNow(Request(path)))` with
  `LoadNow` inline (`const Loaded t = Load(r, nMode); return t.tResource;`) when the first handle is released before the file is read, and
  a named `Loaded` when it lives to the end. `Request(path)` as an argument has the loader fetched first; a named request has it fetched after.
  The handle's copy has `_ReadWriteBarrier()` before it reads the use count, and so has the state test after it reads the state (atomic loads).
- **A global array's Add with a movable element** (0x1405DBBD0): 0x140910B20's source with nSize named directly and nCapacity, pData and the
  not-owned flag through the reference (one of the 16 combinations in docs/notes/claude.md).

## Copies that keep a slot, and blz releases (2r-m2zg, 2026-12-22)

- **An unnamed namespace works for member functions too** (0x140611000): put the solved class method there and the caller learns
  which registers it leaves alone.
- **Near misses finished by hand from there** (contrib/automut.py brings them to 1 to 4 bytes, one of these does the rest): `movsxd` against
  `mov r8d` and `shl r10d` against `shl r10` are the operand's type, so put the value in an `unsigned int` local or cast it to 64 bits before the
  shift (0x140786CA0, 0x1404B6C90); `mov rdi,[x]; test rdi; mov rdi,[rdi]` where ours goes through rax is `return p->a ? p->a->b : nullptr;`
  (0x1403F5D50); `jl` against `jb` on a byte offset is a signed loop over the offset, `for (int n = 0; n < sizeof(a); n += sizeof(a[0]))` (0x140133F80).
- **More of the same, now in contrib/automut.py (MSET=7, 8)**: a member read twice goes into a local first, `const unsigned int n = nSize;`, then both uses
  take the local (0x14077C510); a lock taken and released by hand is a scope guard, with the call returned directly (0x140AEC610); `if (x == 2) x = 3; else
  x = 1;` is not `if (x != 2) x = 1; else x = 3;` (0x14092B150); an address-taken local that sits in a parameter's home slot is that parameter
  reused, with the parameter itself copied to a local at entry (0x140B572E0, 0x140C50850, 0x140875340).
- **0x14024CFD0 (ConvertMode) lost its sixth argument too** (file and line; the table has only the fifth). No one of its 86 call sites stores
  [rsp+0x28], and the callee reads neither slot. It explains the 0x38 frame of 0x1400C5EC0, 0x1400C5DD0, 0x1400C5E40, 0x14011B9D0, 0x14011BA40 and
  0x14011BAA0: with two `int` arguments more, frame and home slots are the image's. What stays is the order in which the last store and the
  leas are scheduled once the two stores are gone (17 bytes in 0x1400C5EC0; 900 spellings tried). The table is unchanged.
- **One or two unread parameters more** (`T* Construct(T* pThis, long long u1_, long long u2_)`) change which register each local gets,
  and which home slot a saved register goes to, where the body is right and only rbx/rsi are exchanged: the constructor family
  0x140ED8DA0, 0x140ED8E40, 0x140ED8EE0, 0x140ED8F80, 0x140E83BE0 (8 bytes to equal), also 0x14105CB80 and 0x1405D9180. Say in a comment
  that they are inferred. `contrib/automut.py` tries them with MSET=5, with the counted-reference forms (`++*(std::atomic<int>*)p`).
- **A parameter stored to its home slot at entry and never read** (`mov [rsp+10h],rdx`, and the slot then reused by a local):
  declare it as an 8-byte struct by value and copy it to a local (`T tCopy = tUnused;`). If two locals still have each other's slots, use
  the first parameter through a reference (0x1407527E0).
- **A result pointer returned at the end of every path** (`p = nullptr; if (x) {...} return p;`) keeps rax reserved, so vtable loads go to r8 (0x1407897D0).
- **An early `return` in each branch** keeps `mov [mem],0` per branch where one shared exit gives `xor eax,eax; mov` (0x140611000).
- **blz weak release**: `const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1) - 1; if (nLeft == 0)` gives `lea edx,[rbx-1]; test edx,edx` and
  eight more bytes of frame (0x141318E90).
- **An iterator struct passed by value, then copied into locals last one first** gives the `movaps`/`movdqa` self-copies (0x140B968B0).
- **The allocation hook** is read in the constructor before the members are cleared (0x140ECC190).

## Register blocks: the value-stream reductions 0x140FB8E90..0x140FBC140 (2r-m14k, 2026-12-22)

Thirty-three functions, one template (widths 1 to 4 of OR, AND, min, max, flag count and sum), called unsolved before. Fourteen are equal now;
0x140FBBF40 is the cleanest source to start from.

- **Vector registers that start at xmm3 with xmm0 to xmm2 unused**: the loop step copies a whole block first,
  `const Block x = *(const Block*)p; for (i < 3) v.r[i] = Op(v.r[i], x.r[i]);` with `struct Block { __m128i r[3]; }`. The copy folds away into memory
  operands but keeps its registers. `Block v = { z, z, z };` against a loop that sets the lanes swaps which lane gets which register.
- **`lea r,[end]; mov r2,r; sub r,0x30` ... `cmp p,r2`**: the end is stepped back for the loop and restored after it (`pEnd -= 12; for (; p <= pEnd;
  p += 12) ...; pEnd += 12;`), not a second variable.
- **A pointer loaded in both arms of an `if`, `lea rdx,[n+p]` in that operand order**: the end first (`End()` as an inline method that adds to
  `Begin()`), then the start, both after the running values are set. A pointer read once ahead of the test gives other registers in both arms.
- **`movdqa` copies of a constant into float registers** (`andps` on them later): store it through `*(__m128i*)&v[i] = _mm_set1_epi32(-1)`.
- **A flag pick with `cmove`** (`cmp [p],0; mov edx,n; cmove edx,0`): an inline helper taking `*pStream->pData` by reference (or the member by value) with
  `x == 0 ? b : a`; binding the reference to a local first reorders the loads.
- **Mask the last lanes**: `t = and(vTail, load); vMask = vAll; a = Op(a, t);` keeps the early copy of the mask; doing it in one statement drops it.
- Open: the float min/max with three calls (frame 0x10 larger, rcx's and r9's homes empty), the integer min/max (which value gets xmm3). Notes in
  work/<VA>/NOTES.md of each.

## A clean-up lambda in a scope guard, and other last bytes (2r-cl12, 2026-12-22)

- **The null test before a clean-up survives although the object was just written through** (`test rbx,rbx; je` on the error path of a
  `Create...` function, the member address computed again instead of kept, 16 more bytes of frame): the clean-up is a lambda that captures by
  reference, run by a guard object: `auto tClean = [&] { if (pNew) { pNew->~T(); pAllocator->Free(pNew); } }; Guard<decltype(tClean)>
  tGuard(tClean); ... tGuard.Dismiss();`. A holder struct, `std::unique_ptr` with any deleter or the code written out all lose the test. Solves
  0x1409B2060 (pm_dx12::Device::CreateGpuFence); its neighbours in pm_dx12 (0x1409B17F0, 0x1409B13D0) have the same shape.
- **`T* p = new (pAllocator->Allocate(sizeof(T), 8)) T()`** with a defaulted constructor and default member values gives the zeroing followed by
  the member stores, with no null test.
- **An int index compared as 64-bit after its sign test** (`movsxd rcx,..; test ecx,ecx; js; cmp rcx,14h`): `if (n >= 0) { const unsigned long long i =
  (unsigned long long)n; if (i < 20) return aTable + i; }` in an inline helper. In one condition the compare is narrowed to 32 bits (0x1401FC170).
- **A store to an escaped local that ours keeps and the image drops** right before the last call: the last callee is `__declspec(noalias)` (0x140426A30).
- **A weak pointer's lock**: read the control block into a local once, lock that, and store that same local into the result (0x1408F0E80).

## Atomic loads, C++17, and searches over a copied range (2r-cl16, 2026-12-22)

- **An atomic load that leaves other values in registers** is a plain (not volatile) read followed by
  `_ReadWriteBarrier()`. A `volatile` read or `__iso_volatile_load32` makes the compiler reload things the original
  keeps (0x14089C270). In the "take a reference if any are left" loop the barrier stands before the count's first read.
- **`// iblis: std:c++17` is worth trying on every near miss that is a few bytes off.** Toggling it alone solved more
  than a dozen; it changes evaluation order and how temporaries are built.
- **`shl reg, n` computed twice for one end pointer** in a binary search: the array was copied into a small
  `{ pData, nSize }` struct passed by value, and the search has both `pEnd = &t.pData[t.nSize]` and
  `pLast = &t.pData[t.nSize]` (0x1407CDF10, 0x140867D20). Declaring pEnd before pFirst decides which register each gets.
- **A map insert into such an array** keeps two pointers: what the search returned and the slot that is written. One
  variable for both costs a register (0x140867D20). The gap function returns { first, raw memory, last }; read first and
  memory into locals before comparing them.
- **A small result struct returned through a hidden pointer** may need its second member (`{ bool, int }`): its size
  decides which home slot it gets.
- **`mov rcx,[rax]; mov r9,[rcx+8]; ...; call/jmp r9`** on an allocator: the function pointer was read into a local before
  the arguments were built.

## Near misses that one automatic change settles (2r-8osc, 2026-12-22)

A released source is often one fact away, and the fact is something the link knew. Applying one change to every open attempt's `best.cpp` and
judging it again (0.4 s each; the unit build only) matched over eighty functions. In order of what each gave, and worth trying by hand first:

- **`__declspec(noalias)` on a callee**: the original keeps a loaded value across the call, or orders loads around it, because the link had the
  callee's body and knew it changes nothing the caller reads (0x140056A40, 0x14005F550, 0x140135F10, 0x14028B420, 0x1403FA740, thirty more).
  One callee is nearly always enough: remove the others.
- **File-local globals**: `static T g_X;   // 0x...` instead of `extern` (0x1406C62B0, 0x141263200, 0x140CA7F60, 0x141533BD0, twenty more).
- **`// iblis: std:c++17`** for units released under C++14 (0x14109EEA0, 0x14024C840, 0x141293B50).
- **`__restrict` on a pointer parameter** (0x1408B8070, 0x140E867A0, 0x140C26630, 0x140D8F300).
- `fp:fast` where the image has the bare ucomiss (0x140F2A6F0, 0x140F3B9E0); `__forceinline` on the helpers (0x1402709B0); the has-bits as a memset
  (0x141378D20); an unsigned loop index (0x140AF7BB0); one `volatile` fewer (0x140A9F220).
- **Message constructors** (`g_0000000141CFBD30` with zeros around it): file-local empty string, has-bits memset after `nCachedSize`, members typed by
  the bools rule above: 0x1411F8890, 0x14111FF30, 0x141220D00 and eleven more, all released before over store order.
- **Clear functions** that never reload the empty string: file-local too (0x141201F40, 0x141378D20).

## One-member structs around pointers, pushed further (2r-m2zg, 2026-12-22)

- **Two pointers have each other's callee-saved registers, or a scratch register is ecx where the original has eax**: hold the pointers in a
  one-member struct (`template<class T> struct Pointer { T* p; };`, assigned after the declaration), and try every combination, not one at a time.
  The nine registry releases (0x1408AD340 and its twins) needed it on two or three pointers together, and no single one changed anything:
  the registry pointer with the text pointer freed in the key's destructor (0x1408AD340), and the removed node with both freed text pointers (0x1405D3480).
  Automut at depth 2 finds the pairs.
- **`add eax,-4` before a jump table** where ours has `sub eax,4`: read an `unsigned int` field and return it as `int` through the inline
  getter, `return (int)p->nQuality` (0x14022BE20).
- **A result of eight bytes kept in the frame although a home slot is free**: it is part of something wider, such as a union with a 12-byte array (0x1404118E0).
- **A byte clamped into a 64-bit index with two byte compares**: cast inside the macro's value, not around it: `D2_Max(b, 0) < 2 ? D2_Max((size_t)b, 0) : 2`.
- **A stack cookie that a class with a character buffer should cause but does not**: the buffer sits in a union member. Give the outer object raw storage,
  `alignas(8) char aValue[N]`, and construct into it (0x140BD5810).

### Porting a solved function to a lookalike with other constants (chat 2r-5fe7)

`tools/clone_port.py` only takes twins whose code is identical once relocations are masked. Many open functions differ
from a verified one only in a field offset, an element size, a name string or an enum value. Port those the same way,
by hand or by script: pair the instructions of both functions one by one, move every marker to the address the other
function uses at that place, then carry the differing immediates and displacements into the source:

- a displacement is a field that moved: change the pad in front of it, or add one;
- a changed `imul`/magic-number division is another element size;
- a frame that grew by 16 bytes with a size argument that grew by 8 or 16 is a local object with one more member at its end;
- a string or a vtable follows from the pair of addresses too: read the text at both, and compare the slots one by one
  (folded functions such as 0x14005F110 stand for a different method in each class);
- a changed import is a sibling API (`DeleteFileW` / `RemoveDirectoryW`).

One pass over the open functions with a verified neighbour of the same instruction sequence solved 45 of 55 this way.

### Element count of a small fixed-size array

`int Count() const { int n = aSize[0]; for (int i = 1; i < 3; ++i) n *= aSize[i]; return n; }` followed by `Count() * 4`
gives the original's `mov eax,[+8]; imul eax,[+4]; mov r8d,[+0]; imul r8d,eax; lea r8d,[r8*4]`; writing the product as
one expression does not. (0x14103D800 and seven siblings.)

### Found on 2026-12-22 (chat 2r-iyeu)

- **A slot range recomputed after clearing slots** (0x1409E3600, the pm_dx11 state caches): zero start and count, copy the mask to a
  const local, then `unsigned long nFirst; if (_BitScanForward64(&nFirst, nMask)) nStart = nFirst;` and
  `unsigned long nLast; if (_BitScanReverse64(&nLast, nMask)) nCount = nLast - nStart + 1;`. That gives the qword zero store, the reload
  and the `cmovne`. Scanning straight into the member, a ternary or an aggregate reset does not.
- **An inlined try_cast that shares a stack slot with the next check** (0x140518D10): name the predicate's result as a const local in a
  block of its own; it then gets its own slot.
- **An RPC reply's type check** (0x14135EA00 and its copies 0x14135F320, 0x14135FC20, 0x141362AB0):
  - An 8-byte status passed by value stays in its home slot (`lea rdx,[home]`) only when the struct has a constructor. Without one,
    /GS copies it to a local first.
  - `response.GetTypeName() == Default().GetTypeName()` with one `call r8` and one `call [vtable+8]`: call the slot through a declared
    vtable struct and pass an uninitialised string temporary as the hidden result, `*pfn(&message, &tResult)`. Evaluate both as the
    arguments of a free compare function. For the `call r8` side, load the vtable and the slot into named locals.
  - The tag of a function object is `unsigned char bOnHeap : 1` in a union with the tagged word.
  - The error arm is written with its temporaries inside the call, `(*pCallback)(Status(0, 2), Message())`: that gives the store order.
  - A generated message's destructor: declare slot 0 as `virtual void* Destroy(unsigned)` with its address, and keep the real
    destructor inline and non-virtual, so that the deleting destructor is not compared.
- **A function object's `operator()` takes the first argument by value** (0x1411A1940, 0x141197B90): `fnDone(tError, tResponse)` copies
  the error into the slot that the literal `Error(0xBC0)` of the other arm also uses.
- **A `differs` line belongs on the line after the declaration it is about.** Above it, the check still says INCONSISTENT.
- **`lea rsi,[rcx-20h]` kept in a register beside `rdi = this`**, where ours recomputes it at each use: a downcast with its null check,
  `inline Outer* GetOuter(void* p) { return p ? (Outer*)((char*)p - 0x20) : nullptr; }`, called at each use *after* the first read through `this`.
  The read lets the compiler drop the check, and what is left of it keeps the value in a register (0x1409BE800, its copies 0x1409BB3A0 and 0x1409C0880).
- **One stack slot for an error and the error made from it** (`lea rdx,[rsp+40h]` for both calls, the argument loaded from the slot):
  construct the second over the first, `new (&tError) ErrorInfo(p->Report(2, szWhere, tError, szWhat));`. An assignment copies through a register.
- **`lea ecx,[r14+1]` for an id taken with `lock xadd`**, with the object kept out of rcx: the increment is an inline function of its own,
  `long nOld = _InterlockedExchangeAdd(&g, 1); return nOld + 1;`, used as the default member value (0x1409B23E0, 0x1409B2190).
- **A loop pointer that starts at the last field of an array element** (`lea rbx,[rsp+3Ch]`): `View& t = aViews[i];` and then the fields (0x1409BCC10).
- `Min(a, b) { return a < b ? a : b; }` and `Max(a, b) { return a > b ? a : b; }` **by value** are the pm_dx12 helpers, not std::min/std::max (0x1409B1900).
- **Registers pushed on entry where ours saves rbx/rsi/rdi into home slots, in a function with a stack cookie** (0x140EAE380): a local needs /GS
  protection. That is a plain aggregate larger than 8 bytes with no pointer member, no constructor of any kind, no destructor and no default
  member initialiser, and it must still be in the final frame. Such a local sits next to the cookie, so look at what the original keeps there and make
  it a plain struct with an integer-typed address (`unsigned long long nData; unsigned nCount, nStride;`). Pass it by `const T&`; by value adds 16-byte copies.
- **SSE operand order that no rewording changes** (0x140EAE380): the compiler treats all plain expressions alike, but reference parameters and struct
  members differ. Write the helpers as inline functions that take `const __m128&` and fill a `struct { __m128 x, y, z; }`, and name the first estimate of a
  reciprocal through a reference, `const __m128& vEstimate = vFirst;`. Repeating `_mm_load_ps(p)` in each subtraction gives memory operands.

## Protobuf: the original source is in the tree (2026-12-22)

Source/Proto has Blizzard's generated `.pb.h` and `.pb.cc` files (its README has the proof and how to use them). Source text
is settled there; what differs from one function to the next is only what link-time code generation inlined:

- **Message helpers per type.** `MessageSizeNoVirtual`, `WriteMessageNoVirtualToArray` and `ReadMessageNoVirtual` are out of
  line for some message types and inlined for others. `x.ltcg.h` declares the ones with an address; the rest inline.
- **`mutable_x()` accessors** with an address in the `.pb.h` are calls; the others inline.
- **Constructors and destructors**: `SharedCtor`/`SharedDtor` inlined or not, the destructor out of line or folded into the
  deleting one (`IBLIS_CTOR`, `IBLIS_DTOR`, `IBLIS_SHCTOR`, `IBLIS_SHDTOR`).
- **`default_instance_` and `empty_string_`** are read before stores through other pointers because the whole program
  showed nobody else writes them: declare them file-local (`static X* X_default_instance_;   // 0x...`).
- Still open: a `ByteSize` that reads `default_instance_` once for several fields, `RepeatedPtrField<T>::Clear` out of line,
  and calls to a sub-message's `Clear` that retail inlined.
- **Two overloads can each carry a marker** when both are declared in their class (`MergeFrom(const Message&)` and
  `MergeFrom(const X&)`): match.py picks by the first parameter's type.

- **`Clear()` of a lite message**: `ProtoString* pEmpty = <file-local empty string>` read once at the top; where a sub-message's Clear is called first,
  compare with the global each time instead (0x14149E710). `HasBit` returns `(unsigned char)(nBits >> n) & 1`. All open ones are done (0x141493D90,
  0x14133D650, 0x141495EE0 and four more, first compile).
- **`RepeatedField::data()[i]` for `Get(i)`** swaps base and index in `mov edx, [rax+r14]` (0x14111B5C0). It did not help 0x1412185C0, 0x1411996B0,
  0x14122EFC0 or 0x141230090, which differ in the same way.
- What does not pay: every one-step edit of a near miss (swapped statements, operands, types, up to 150 each) matched 2 of 470 functions.


## Barriers, and what a constructor stores first (2r-cx7a, 2026-12-22)

- **The original's instructions in another order, nothing else different: try `contrib/barriers.py`.** `_ReadWriteBarrier();` between two
  statements makes no code and stops our compiler from moving stores and loads over it. The tool tries one after every statement of
  the target and of what is inlined into it, keeps the best place and goes on (100 to 300 compiles, 5 to 30 seconds a function).
  0x1401AB3A0 needed four, 0x140643FB0 one. Label them not original.
- **A widget's constructor (`new (pMemory) Object(a, b)`, base constructor call, vtable, then members)**: put the vtable store in a base class of
  its own between the base and the object, and give the members default initialisers in layout order. 0x1401AF590 and 0x140C452E0 matched
  at once that way after 180 compiles of statement orders had failed; assigned in one flat function the members move in front of the
  vtable.
- **A second zero register** (`xor eax,eax` and `xor ecx,ecx`, both stored as 8 bytes): the rcx ones are the tail of a memset or a `= {}` (an array of five
  pointers, an 8-byte struct), the rax ones plain `= nullptr`.
- **`xorps xmm0,xmm0` ahead of the vtable store**, used much later: a `const __m128 tZero = _mm_setzero_ps();` at the top and `_mm_storeu_ps` where the
  zeros are stored (0x140643FB0).
- **EnTT swaps through a temporary** (0x1406952D0, 0x140530F20): the scalars after the string are loaded together and the destructor's capacity test comes
  before they are stored. LTCG knew the string functions touch nothing but their strings: `__declspec(noalias)` on their declarations. The
  destructor then reads the string's pointer too late: read it through `*static_cast<void* volatile*>(&pData)`. Twelve bytes copied as
  `mov eax,[x+8]; movsd xmm0,[x]` are a struct of three floats.
- **A callee-saved register saved and never used around the destruction of a node** (0x141454DE0): a pointer to the node's first member taken before
  the shared pointer behind it is released.
- **A protobuf merge of a submessage** (`MergeFrom(from.field())` after an inline `mutable_field()`): keep the target in a named local
  (`Sub* pTo = mutable_field(); pTo->MergeFrom(from.get_field());`), or C++14 reads the source field first (0x14133F6F0, 0x141343130, 0x141126600).
- **Empty pairs cleared with `movdqu` from xmm0, xmm1, xmm0, xmm0** (0x140EE28A0): `const __m128i tNone = {};` per pair and `_mm_storeu_si128`; two pairs
  that share a register share the constant.
- **A temporary that takes 8 bytes more of the frame than its type** (0x1407B9970): derive a local struct from it with two unused ints.

## A saved register nobody uses is an inlined member's `this` (2r-cl12, 2026-12-22)

When the original saves and restores rbx (or rsi, rdi, rbp, r12-r15) and never touches it in between, a member function or
constructor of a **member at a non-zero offset** was inlined, and a call sits inside it. Its `this` (outer + offset) lives
across the call and gets the register; afterwards the compiler folds `[this + n]` into `[outer + offset + n]` and only the
save is left. A flat struct with every field in the outer object never gives this. So group the fields that are touched
around the call into the sub-object they belong to, and put that code in its own inline method, constructor or destructor:

- Clear/Reset of a record: `tValue.Clear()` for the fields 0x08..0x58, then the outer fields (0x140FCAB60, 0x141040A00).
- A constructor whose member has its own constructor: `Lock() : pSystem(p) {}` with a `Section` member at +8 that calls
  InitializeCriticalSectionAndSpinCount and clears the slots kept with it (0x14077AC30).
- A destructor: the sub-object's destructor holds two or more of the calls (0x141076620).
- A callable's constructor, move and copy: interface with pure slots, an abstract `Holder` with the `Bound` captures (its vtable is
  the interface's, which is why the interface vtable is stored first), and `Impl : Holder`. `Bound` is a real struct with
  copy/move constructors for its members, so its implicit constructor has `this` = object + 8 (0x1401417F0; also right for
  0x140C24350 and 0x140C243B0 but for one register).
- A pool guarded by a lock: a scoped lock that keeps a pointer to the lock member (`pLock->Enter()` / `pLock->Leave()`).

`python3 contrib/deadsaves.py [max size] [--tried|--new]` lists the open functions with such a save (about a thousand; a quarter were
given back as "register choice" or "unused rbx").

### More shapes from the same list (2r-cl12, 2026-12-22)

- **The engine's array copy** (`{T* pData; unsigned nCount, nCapacity}`, source loads before the null test, an up-counting
  `inc ebx; add rax, N; cmp ebx, esi; jb`, a null test of the destination): write the whole assign, also in a constructor
  where most of it folds away: `if (pFrom != pData) { nCount = 0; if (pFrom && nNew) { if (nNew <= nCapacity ||
  Reserve(this, nNew)) { nCount = nNew; ... } } }`. The loop is a do-while on an `int` (a `for` is turned into a down
  counter). 0x140E83220, 0x140E83400. Where the original tests the count a second time after the store, use two indices:
  `int i = 0; if (i < nNew) { int n = 0; do { ... ++n; } while (n < nNew); }`: the guard stays and the loop still counts up.
  With it 0x140EC6290 and 0x140E58870 differ only in where one register is saved, 0x140F13910, 0x14077E430 in one swap.
- **Storm TSGrowableArray::SetCount** (`cvtsi2ss; mulss 1.6f; cvttss2si`): 0x1401F5E20 and 0x1401F6180, each branch
  setting nCount itself. The link's constructor zeroes both words and the list's then terminates it.
- **The default allocator's static** (0x140B3AC60 inlined): a plain `static IAllocator* s = new (&g) Default();` gives
  `lea rcx, [guard]` before the vtable store where the function has two inlined copies; `volatile` moves it. 0x1401F5920
  and 0x1401F5380 are then one instruction from equal (the place of the TLS offset load).
- **A protobuf message copied into a callable** with its vtable stored before the call's `lea rdx`: the last cleared
  field is `volatile` (0x141075680, 0x1410754C0, 0x1410758B0, 0x1410759D0).
- **A callable's copy** is `Impl : Holder : FunctionImplBase` with a `Bound` of captures; give Bound an explicit
  `__forceinline` copy constructor. The holder stays abstract, so its vtable is the interface's 0x14162B7F8.
- **`cmp; cmovb`-free lookups `[r9+rcx*4+2]` and `[r9+rcx*4+4]` without a shared `lea`**: the second word belongs to the
  next row, `p[n].wSecond` and `p[n + 1].wFirst` (0x14014F6D0).
- **vector::resize under a lock** (0x14075C6F0): resize calls an inline erase(first, last) for the shrink side.

## Small shapes from fresh functions (2r-m14k, 2026-12-22)

- **`mov rcx,rax; mov rax,[rax]; lea r8d,[rdx-80h]; call [rax+8]` (the allocator called with a small alignment)** wants `// iblis: std:c++17`; without it
  the vtable goes through r9 (0x14134C630).
- **An id from `lock xadd` plus one**: `long long nOld = _InterlockedExchangeAdd64(&n, 1); long long nId = nOld + 1;` puts the id in rbp and `this` in
  rsi; `_InterlockedIncrement64` or `++nId` swaps them (0x14134C630).
- **A bound call queued by value** (task struct built on the stack, copied to the heap, destroyed before the callee is called): `Queue(Callback(Task(...)))`, with
  a `Callback(Task tTask)` constructor that takes the task by value (0x14134C630).
- **A search over a fixed array that compares with the end again after the loop**, with the end computed once: put begin and end in a struct and pass it by value,
  `Range r = { begin(), end() }; return Find(r, key) != r.pEnd;`. Two arguments compute the end twice, one local skips the second compare (0x140BBFC30,
  still open for its block order).
- **Taking an element out of an unordered array while walking it** (0x1408C3520): `unsigned int nLast = a.nCount - 1; a.nCount = nLast; if (i-- != nLast)
  CopyBytes(a.pData[i + 1], a.pData[nLast]);` where CopyBytes walks two char pointers up to sizeof(T). An indexed byte loop keeps the index
  instead of the byte offset in the register.
- **32-bit index parameters copied to 64-bit locals first** (`U64 nS = nSet, nR = nRange;`) give `mov edx,r8d; shl rdx,4; add rdx,[rax+rcx*8]` with the lea of the
  outer element afterwards (0x1409C21E0).
- **Two asserts that jump to one failure block**: the second is not an assert on the pointer; `p ? p->nVersion : 0` fails the version assert on the null path (0x140102080).
- **A lock guard held for a whole method**: store a reference (`ILock& lock`), a pointer member swaps the guard and the key (0x1412F2F50).
- **A float built from bits that shows as `movd xmm0,[mem]`**: `_mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(n)))`; the shifts and masks stay as written (0x140FD27F0).

## Containers, heaps and hidden records (2r-m2zg, 2026-12-22)

- **EASTL's heap algorithms are source, not a guess**: `adjust_heap`, `promote_heap`, `make_heap` and `sort_heap` written as in EASTL's heap.h match (0x140857DC0,
  0x140863390). Three details: `__forceinline` when the sort is one function; `parentPosition = (heapSize >> 1) - 1` with the exit in the middle of the
  loop; `sort_heap` steps `--last` first and then uses `*last` and `last - first`. An element that is copied field by field but built whole has its own
  `operator=` and a defaulted copy constructor.
- **Free-list pools that grow by half** (15 functions around 0x1406F3060..0x140715470, one source): `Max(2, n + n / 2)` with a max that takes `const int&` gives
  the operand order of the `lea`; the same max for the high-water mark. For element sizes that are a power of two the free hook is read into a local before
  the last link is written. Vary only the element's size and the link's offset.
- **Erase from an index-chained hash map** (0x140AFBE90, 0x140ACEED0): `Find(const Key&, unsigned int*& pLink)` returning the index, and a reference to the hole
  (`Entry& tHole = pEntries[nIndex];`) taken before the count is lowered.
- **A constructor stores a string's capacity before its size**: `nCapacity` in the initialiser list, then `nSize = 0; aBuffer[0] = 0;` in the body. With all three in
  the list the pair becomes one 16-byte store (0x140B9E050). A member that is zeroed whole first is value-initialised (`tKey()`), its string sits one level down.
- **Constructor store order in general**: group the members into sub-objects with constructors of their own and put state in a base class (0x1408874B0).
- **A bound call built on the stack and copied field by field** (0x140BCAE90): `Bind { fn; Args tArgs; }` with a memberwise copy constructor, `Callable { vtable;
  Bind }` with the vtable set in the body. A stack slot that is only half used belongs to such a record; count from its start to find the fields.
- **A /GS cookie with no buffer in sight**: a local record that holds three or more 4-byte fields in an array (or a nested struct of plain numbers) has one.
- **Locals that sit 8 bytes closer than ours**: pass the object as a temporary (`Holder(tRequest)`) instead of naming it (0x140693C30).
- **An allocation through a table loaded in rdx, called as `call rax`**: a small inline `AllocateFrom(IAllocator*, size, align)` with the slot in a local
  (0x1411B0A40); written in place the slot goes to another register.
- **`test` where ours has `and`** after an inlined mask check: write the check in the caller; an inline function's int result is computed with `and`.
- **`sete`/`setne` before a BOOL argument**: `bFlag != 0` as the argument, not the bool itself (0x140B53DF0).
- **A 16-bit colour unpacked with 32-bit shifts**: parameter `unsigned int`, each channel cast `(unsigned char)(...)`, tables indexed with the cast (0x141057550).
- **A 16-byte copy of two floats through an integer register or `movsd`**: a copy constructor with `_mm_store_sd(p, _mm_load_sd(q))` (0x14085D660).


## Deleting destructors: nested parts, the 0x140A9F270 library and EH tables (2r-5fe7, 2026-12-22)

About fifty deleting destructors that several chats had given back turned out to follow a few rules.

- **A callee-saved register is saved and restored but never used** (rbx or rsi pushed, no reads): the original
  destroyed a nested part whose destructor was inlined, and that destructor's `this` took the register before it was
  folded away. Put the members in a struct of their own (`Part { Head tHead; Buffer tBuffer; }`) with real member
  destructors and call `pObject->tPart.~Part();` instead of listing the calls flat. One unused register is one level
  of nesting.
- **0x140A9F270 to 0x140B40000 (and a few in 0x14132B000, 0x1412CCED0, 0x14153xxxx)** is a library built with
  `/EHsc`: use `// iblis: eh:sc`. Its scheduling differs too (`mov ebx, edx` before the vtable load, `mov rax, rdi`
  before the restores). The default allocator's two stores need `_ReadWriteBarrier();` between them, the function is
  `noexcept`, and `GetAllocator()->Free(pObject)` has no null test once the object was written through.
- **Reading the EH data tells you the flags.** The first byte of the FuncInfo4 header: 0x20 = `/EHsc`, 0x40 = the
  function is `noexcept`, 0x08 = it has an unwind map, neither 0x20 nor 0x40 = `/EHa`. An unwind state whose action is
  0x1414E2A90 is an inlined `noexcept` function: wrap that range in a member function or destructor marked `noexcept`.
  The ip2state map says where the range starts and ends.
- **`ip2state` differs though the code is equal**: a callee is treated as unable to throw. Drop `noexcept` from its
  declaration; for `extern "C"` and dllimport functions write `noexcept(false)` (`/EHsc` takes `extern "C"` as
  nothrow). `CloseHandle(void*) noexcept(false)` solved four.
- **A null test of an adjusted pointer that ours drops** (`lea rdi,[rcx-10h] ... test rdi,rdi`): pass the adjusted
  value as an integer cast at the call, `FreeObject((void*)((unsigned long long)pBase - 0x10))`; a local pointer
  variable is taken as non-null.
- **A load that must stay behind an earlier vtable store**: put the later part in a small lambda, `[&]() {
  pObject->tBlock.~Block(); }();` (label it non-original). A barrier moved too much.
- **The same vtable address loaded twice with two `lea`s**: two tables folded by the linker. Declare a second extern
  with a `_Second` suffix and the same address.
- **Two registers swapped in a struct copy** (xmm0 and xmm1): copy field by field into a local and assign the local
  whole.


## Registers swapped and nothing else: a lambda that copies some parameters (2r-5fe7, 2026-12-22)

A function whose only difference is which callee-saved register holds what (rbx and rdi swapped, `mov ebp, r9d`
against `mov edi, r9d`) often comes right when the body sits in a lambda that copies one or two parameters, and the
copy is reached through a reference:

    return [&, nFlags]() mutable -> Object*
    {
        auto& nFlags2 = nFlags;
        ...the body, with nFlags2 for nFlags...
    }();

The copy changes the weight the register allocator gives that parameter. Try each parameter as taken by reference,
copied, or copied and aliased (3 to the power of the parameter count, a few seconds). In one sweep over 727 given-back
near misses with the right length this matched 12 at once and 5 more by hand; most needed exactly one aliased
parameter. Label it non-original. Worth trying before any park for "register choice".

## EnTT emplace, kept copies and crossed loads (2r-m15k, 2026-12-22)

- **`registry.emplace<T>(entity)` with the pool and the registry in each other's registers** (or a saved register nobody uses in the wrong
  place): the vector is reached both ways. `Vector* v = &pPool->tValues;`, then spell each access as `v->` or `pPool->tValues.`: for example
  `if (v->pEnd != pPool->tValues.pCapacity) { ::new ((void*)pPool->tValues.pEnd) T(...); ++v->pEnd; } else v->Reallocate(v->pEnd, ...)`.
  Try all 64 spellings; several give the image (0x14080BB50, 0x1407B7CA0, 0x14058D6E0, 0x14081E350, 0x1407B9870).
- **In the same functions, the fast path skips the temporary's destructor**: the move constructor delegates to a constructor that takes the
  members by value, `T(T&& o) noexcept : T(o.p, o.r) { o.p = 0; o.r = 0; }`, so known members are stored as constants (0x1407B7CA0).
- **Loads crossed with stores through another pointer** (`movups xmm0,[rsp+30h]; movups [rdx],xmm1; movups xmm1,[rsp+40h]`, where ours finishes
  each copy before the next load): the function that takes the temporary's address elsewhere is `__declspec(noalias)`, here the vector's
  reallocating insert. The compiler then knows the temporary isn't what `rdx` points at (0x14058D6E0, 0x1407B9870).
- **A pointer passed by value inside a class with a destructor** (`struct Reader { void* p; ~Reader() {} };`) goes by address and frees the
  parameter's home slot, so rbx is saved there instead of pushed (0x14081E350, 0x14082AC20).
- **A callback that keeps copies of a message and of another callback** (0x141074560, 0x141074800): the image places the kept copy lowest in the
  frame and the callable next to the cookie. Give the kept classes no arrays (one plain has-bits word, four pointers for the callback's inline
  storage) and leave `char[32]` in the callable and `unsigned[1]` in the request on the stack.
- **Several facts at once: `contrib/climb.py`.** A source 10 to 40 instructions away is often three facts away, and each alone only brings it closer.
  It applies every rewrite (noalias, `__restrict`, file-local globals, inlining, c++17, one volatile access, one barrier, automut's), keeps the
  closest and goes on from there: 43.5, 41.5 and 79.5 instructions to equal in two steps (0x140C13A50, 0x140AFBC60, 0x140B74F00).
- **A pointer read into a callee-saved register before the allocator call** in a string's or array's destructor, when the move before it is
  noalias: read it once as volatile, `void* p = *(void* volatile*)&pData;` (0x1407C4150, 0x1405305F0, 0x1405308D0, 0x1408ACF80).
- **Held protobuf value in a bound event** (0x1410896A0, 0x141089960, 0x141088ED0): a volatile store of the value's second zeroed pointer keeps the
  image's order and, unlike a barrier, leaves the zero register alone.
- **A null result jumps past a second test of the same local** (0x14061F380): assign the outer pointer inside the `if`, not after it. In the same way
  a count of zero that skips the count's store is stored inside the range helper's non-empty branch (0x140557FA0).
- **A callee whose argument registers survive the call** has to be in the unit: define its verified body in an anonymous namespace (0x1409C3800
  with 0x1409AE3C0). A lock-free push is `for (;;) { pPage->pNext = pOld; if (rHead.compare_exchange_weak(pOld, pPage)) break; }`.
- **One `_ReadWriteBarrier()` can settle a whole function** that looks far off: 0x1402DCEF0 (24 instructions), 0x140BA25C0 (19) and
  0x1402AE280 (index in the wrong register, two stores merged). Of 2,819 stuck best sources, one barrier at the right statement got 335
  closer and three equal, so try every statement once (`contrib/climb.py`, barrier family) before restructuring.
- **A constant loaded from .rdata** can be a `static const X g = {...};` in the unit instead of an extern (0x1407F0810).

### The last instruction is often logic, not scheduling (2r-m15k, 2026-12-22)

A dozen functions parked at one to three instructions were solved by reading the difference as code:

- **One byte in a jump** is a different target: 0x1405F4490 jumped past a call our source put inside the `if`; the call belongs after it.
- **The same operation on the other register** is another operand: 0x14038C250 shifts the parameter, not the byte it read. A search tool can
  also break the logic while it lowers the distance (a swap that lost its temporary in 0x1414A84A0), so read its best source again.
- **`mov ecx,-1; test; je; mov ecx,[p+x]`** is `!p ? -1 : p->x`; `p ? p->x : -1` gives a jump over the constant (0x14007F510, 0x1400AC510, there
  with a second named ternary for the other argument).
- **`cmp eax,[p]; jl; mov eax,[p]`** instead of a cmov: `if (n < *p) return n;` and the second read volatile (0x14024B450).
- **`mov eax,[m]; shr eax,4; test al,1`** is a bit field tested through `(bool)` (0x1412F4960).
- **`mov qword [s],0` and then `mov dword [s],eax`**: the struct is zeroed first, then the field takes the variable, not the constant it is known
  to equal (0x1403E6590).
- **Two entries swapped by address** (0x1404CA170, 0x140506190, 0x1405093D0): both addresses named, the first value held in a one-member struct,
  a barrier between the two stores.
- **8 bytes moved through a general register** where ours uses `movsd`: a pair of ints copied as one `long long` (0x140602DB0). A float copied with
  `movss` where ours uses `mov`: read it volatile (0x1404DC600). `movdqu` for both zeroed halves: `_mm_setzero_si128()` and `_mm_set1_epi32(0)`
  (0x14074FAA0).
- **A pushed register nobody uses, and `this` and another value in each other's register** (0x14068C7C0): the arguments LTCG dropped were not
  null. Pass the address of a member or parameter there; one the compiler hoists out of the loop takes the unused register.

## Growable arrays: move assignment, move construction, shrink, and unloading data tables (2r-m2zg, 2026-12-22)

About fifty functions matched with these shapes, most at the first compile. The generators are described below, so a new
one only needs the element's size or constructor.

- **Move assignment** (`cmp qword ptr [rdx+10h], 0; jl` at the top, `7FFFFFFFFFFFFFFFh` in a saved register): when the
  other array owns its storage, take pointer, `bNotOwned = 0`, size and capacity in that order, then clear the other's
  pointer, size and capacity, and return. Otherwise `nSize = 0` and assign the range. **The range is a pair of move
  iterators, not pointers**: a one-pointer struct with `operator*`, `++`, `!=` and `-`, passed by value through
  `Assign(first, last)` into `CopyRange(first, last, dest)`, whose loop steps `++pDest, ++tBegin` in that order. With
  plain pointers the register order of the whole function is wrong. `Alloc` is read into a local before the call
  (`mov rcx,[rax]; mov r9,[rcx+8]; mov rcx,rax; call r9`). 0x1405346D0, 0x14081B400, 0x14025C7F0, 0x140665EB0.
  The placement `new` is the one from `<new>`; one of our own adds a null test.
- **Move construction** of the same array: zero the three words in the initialiser list, read the other's pointer into a
  local first (`Element* pItems = tOther.pData;`), then the same two branches with `else Assign(...)` last.
  0x140221690, 0x140221E90, 0x14005FBB0. With an inline buffer the capacity word has to be a union (one store of
  `0x8000000000000006`, read back through the bit fields) so that the compiler folds it: 0x14027F790.
- **Shrinking to size** copies with plain pointers instead: `CopyRange(pData, pData + nSize, pNew)`. Test the ownership
  again before the free, and set `pData`, `bNotOwned = 0`, `nCapacity = nSize` in that order; the other order loads the
  capacity word into a register for the test (`mov rax,[..]; test rax,rax; js` instead of `cmp [..],0; jl`). 0x14028E410.
- **Unloading a data table** (version assert, then `nSize = 0` and the inlined shrink per table, then the link table's
  free): set the size through the tables pointer and pass the array's address to a `__forceinline` shrink; written as one
  helper the compiler folds the zero size and drops the copy. Where the original did fold it (`cmp rbp, rax` with rbp =
  0), still write the whole shrink: the dead copy branch goes late, and that keeps the register restores at the end.
  0x14021DA80, 0x140203460, 0x140214BE0, 0x1402587F0.
- **An inlined helper that ends the function**: `return Helper(x);` against the same body written flat changes where the
  shared `return 0` sits (0x1401F7AB0). **A setter or a small iterator class** instead of a plain assignment or pointer
  changes the scheduling and registers around it (0x140938B20, 0x1405346D0).
- **Two equal local saves in each other's home slot, with a local in the next one**: bind the parameter to a reference
  (`Array*& pOther = pParameter;`); its home slot is then taken and the local moves on (0x1402BFA10).

## Growing arrays: the element's nesting, and other levers (2r-cl16, 2026-12-22)

About fifty push / emplace / reserve / resize / gap functions of the engine's array, all built by `contrib/vecgen`
(README.md there). Many had been parked for a register swap or a few bytes.

- **The loop's base offset tells how the element's members nest.** In the inlined move loop the original walks source or
  destination from some offset inside the element (`lea rdi, [rax+0xA8]`). A flat struct gives one base, a member struct
  (with its own inline move constructor) another, and registers and even spills follow. Do not guess: try every way to
  nest the members (`tgrp` in `contrib/vecgen/trees.py`; five members give 90 forms). 0x14063EEB0 (pair first),
  0x140695940 (text, then {part, flag}: 27 bytes of difference went at once), 0x1404CF220, 0x140BA5C70, 0x1405941F0's kin.
- **The same for a class whose members start at zero**: nested groups of zeroed ints decide the base and which stores are
  merged into eight bytes (0x141070380, 0x140BEF560 come down to a scheduling difference with it).
- **A four-byte zero through a register** (`xor eax,eax; mov [r+54h],eax`) after a `memset` of the element is a `float`
  member's `= 0.0f`; an `int`'s zero is dropped as already there (0x140BDC930).
- **Bind a value to a reference**: `const unsigned long long nWas = nSize; const unsigned long long& nOld = nWas;` turned
  the last registers of the gap function 0x1404CF220; `Item* pAt = pData + nSize; Item*& pTo = pAt;` those of an appended
  element (`mov rcx,[count]; mov rax,[data]; shl rcx,5; add rax,rcx`, 0x1409E7570, parked by two chats).
- **A count parameter the original saves to its home slot and never reads** is one LTCG knew to be 1: take the parameter,
  use a local 1, and tell the compiler: `if (nWanted != nCount) __assume(0);` (0x1404CF220, 0x140695940).
- **push_back that picks the source first** (`cmp; jae; lea r14,[..]` and one copy after it) is
  `const T* pFrom = nIndex < nSize ? pData + nIndex : &tValue;`; two copies are an if/else (0x140914D00, 0x14054D440).
- **`Release()` in a member's move constructor** (`p(t.Release())`) reads and clears in the original's order where
  initialiser plus body does not (0x14063EEB0).
- **Which allocator call it is**: `call r9` reads the function pointer into a local first, `call [rax+8]` / `call [r9+8]`
  is a plain virtual call. Both occur; the rest of the function does not say which.
- **A sorted table's lookup** (halving loop, then insert): write the search inline from cached pointers, `pLower = pData;
  pEnd = pData + nSize; pLast = pLower + nSize; while (pLower != pLast)` (0x1409066F0, 0x14093FD50).
- **A gap opener** is one inline `OpenGap(pWhere, nCount)` called with a plain, non-const local `unsigned long long n = 1;`
  (0x140907850, 0x1409404C0, 0x140939110).
- **Resize that returns a flag**: a separate inline `Extend(n)` returning bool and a chain of if / else if in the caller
  give the exit that can never be taken (0x140952770, still 23 bytes off in the copy loop).

## An allocated object's pointer passed through a struct (2r-m19c, 2026-12-22)

- **After `new`, ours loads the constructor's values through rcx (or r8) and never rax, the image uses rax each time** (`lea rax,[vtable]; mov
  [rbx],rax; mov rax,[rsi+40h]; mov [rbx+40h],rax`): our compiler ties the object's pointer to rax, where the allocator returned it, for as long as the
  object is used. Put the result of `new` into a one-member struct and pass that member on: `Fresh t; t.p = new T(..); tValue.Reset(t.p);`. A plain
  local, a reference, a holder with a constructor, or a struct around the raw memory do not do it; an early `return` when the allocation failed does.
  Label it non-original. Solved ten copies of one shape (0x140BA9AC0 to 0x140BAB6E0: make a copy of a described value, hand it to a shared pointer).
- When that is right and only `this` and a parameter still have each other's registers, `// iblis: std:c++17` settled it in five of the ten.
- **Opening a gap for one element** (0x1404CAFE0): the general `Open(pWhere, const size_t& nCount)`, forced inline and called with 1, not a copy with the 1 written
  in; the folded arithmetic (`add rcx,-20h` before `shl rbx,5`) comes from that. The element's key is a struct, which keeps its store ahead of the zeroes.
- **A value cleared whole and then partly again** (`mov [rdi+30h],rax; mov [rdi+34h],eax`, 0x1412D9340): a union of the 8-byte whole and its two halves,
  with `nAll(0)` in the constructor's list and the second half set in its body.

## Look-alikes that are not twins, and one-line changes that finish them (2r-qssz, 2026-12-22)

`contrib/lookalike.py list` gives every open function its three nearest solved ones (shared runs of four instructions), and `pair <VA> <solved>`
shows only where the two differ. Of about 180 open functions with a solved neighbour above a share of 0.6, 125 matched by carrying the solved
source over. When the port is a few bytes off, these settled it:

- **The last call stays a `jmp`** although the argument is the address of a parameter: `__declspec(noalias)` on the callee's declaration (0x1412FC670).
- **Element copies**: a copy constructor written member by member (`a(o.a), b(o.b)`) gives 8-byte copies through rax and rcx; the default one gives
  xmm copies (0x1405AE1B0, 0x14054D9C0). A flag beside a point stays outside the point's struct (0x1405525E0).
- **Append works out the destination first**: `int* pDest = &a->pData[a->nCount]; const int* p = nIndex < a->nCount ? &a->pData[nIndex] : &nValue; *pDest = *p;`
  (0x140322420).
- **A constant count stays out of the address arithmetic** when it is read through a reference: `size_t k_ = 1; size_t& k = k_;` (0x140087450).
- **Loads of a begin/end pair come before the member stores** when a wrapper passes both by value to the constructor (0x14106F720).
- **Callee registers known in the caller** (values kept in rax, rcx, rdx or r8 to r11 across a call to a small verified function): put a `static __declspec(noinline)`
  copy of the callee, with its marker, into the unit (0x140788240, 0x140788440, 0x140788650).
- **Three-way compare in a lower bound**: `a < b ? true : a > b ? false : c` (0x1404C9820). **A packet whose fields each test the same pointer**: one conditional a
  field, `p->type = !unit ? 6 : unit->type;` (0x14036EE70).
- **A loop end held in a struct of one pointer** and the begin through a reference: the move assignments of the growable arrays.
- **Unread parameters** in front of the read ones, and `++pDest, ++pFirst` in that order, for the uninitialised copy and move loops.
- **`if (*psz) return strlen(psz); return 0;`** and `*psz ? strlen(psz) : 0` and the test the other way round are three different functions: only the first leaves the loop
  unpadded and the zero case out of line (0x140752630).
- **The whole body, its tail or one loop in a lambda** (`return [&]() -> R { ... }();`) gives rbx, rsi and rdi in another order: contrib/automut.py, MSET=9.
- **Equal only with a dropped argument that nobody has reviewed**: callers of 0x140141120 (argument 0), 0x14015FEA0 (argument 0), 0x1401AB040 (argument 1) and 0x1408D0B30.
  Their sources are in `queue/attempted` where I had one (0x14015C270); a review of those four callees frees them.

## Small source changes that finished near-copies of solved functions (2r-5fe7, 2026-12-22)

- **`lea eax,[r8+r9]` where ours has the two registers the other way round** (size += other size after an append loop): copy the elements with a
  placement `new` (`inline void* operator new(size_t, void* p) noexcept`, copy constructor) instead of `if (pSlot) *pSlot = *pSource;`. The null test comes
  from the `noexcept`, and the extra inlined call is what turns the base and index round; no way of writing the addition does it
  (0x140E83A40, 0x140E837C0, 0x140F13740). It did not help 0x1406F2330, where the first access and the later ones differ.
- **`cmp reg,[mem]` for ours `cmp [mem],reg`**: `a - b == 0` for `a == b` (0x140227310).
- **Zeroes stored as immediates after an allocation**, ours through a zeroed register: write one member byte by byte (`unsigned char a18[4]`, `a18[0] = 0; ...`), the
  stores merge again. **The other way round** (one zeroed register for a qword and dwords): an `int a[2]` given as `{ 0, 0 }`, not `{}`.
- **A register saved one home slot further on** (`mov [rsp+18h],rbx`, ours `[rsp+10h]`) in a function that returns a struct: the parameter is a one-pointer struct passed by
  value, and the result is filled member by member (0x140FBB0C0, 0x140FB8D50). A `[&]` lambda round the body moves the slots too.
- **The value of a unit's default constructor matters**: `Coord() : nX(0), nY(0) {}` gives `xor eax,eax; mov [rsp+20h],eax`, `Coord t = {};` gives the immediate (0x1400BA410).
- **Two branches that set only a text's length and share the pointer store and the call** (`lea rcx,[tName]` before the test): each branch calls the same inline function,
  `x ? GetText({ "A", 1 }) : GetText({ "BB", 2 })`; filling one variable in both branches and calling once is not it (0x140C38410, 0x140C56340).
- **A search that returns "is it this one"** (`return pWidget == Find();`): early returns in `Find` split the tail; nested ifs with one `return nullptr` at the end keep it whole (0x140CADCB0).
- **`mov eax,1BBh; je; mov eax,45Fh` instead of a cmov**: two `return`s of an `unsigned short` (0x1412FE070).
- **Optional written as "value, then set the flag when it was not set"**: an assignment operator with the value stored in both branches, not `if (!bSet) bSet = true`.
- **Constructor stores in an odd order**: put the vtable where the image has it (first, after one member, or last in the body); a repeated field's `int` pair at +8/+12 is stored
  through a register, a `long long` there merges into an xmm store (0x140C16760).
- **Unwind states without an action** in a function whose EH header has no try blocks (`fh4` type 0) are an LTCG leftover: nobody has found a source for them, so skip those functions.
  Functions once parked as "uses C++ EH" are otherwise open: `// iblis: eh:sc`.

## Which callee does it need in the unit, and what finishes it then (2r-m14k, 2026-12-22)

`contrib/callees.py <VA>` puts each solved callee's body in the unit by itself (in a namespace, with the calls forwarded) and says how many
lines still differ, so the one that matters is known before anything is merged by hand. Over 2,900 near misses about 40 got closer this way.
Then write that body in place of the declaration, share the types, and look at the few lines left:

- **The order of the argument moves** (`mov rcx,rax` last in the original, first in ours): pass the arguments through a small inline wrapper,
  `inline void SetCollision(Room* p, int x, int y, int n, unsigned f) { sub(p, x, y, n, f); }`. It settled 0x140399A70, 0x140340810 and 0x14065E7E0.
- **A parameter's home slot holds a saved register or a local although the parameter goes to that call**: 0x140BF39F0 with 0x140BF35B0 in the unit.
- **A local whose address went to the callee is a loop variable and is not stored back**: the compiler knows that the callee doesn't keep the
  pointer (0x140BCB110, still waiting for 0x140BCE560).
- **An argument the callee never reads, loaded early for two branches**: load it from somewhere else in one of them (the quest's own game pointer),
  and `match.py` can remove it (0x140340810).
- The callee's own callees may have to come along (0x1406424C0 needs 0x1406407E0 and 0x1405F8000).
- A callee with a thread-safe static in it doesn't work yet: its layout is only put right in the target (0x1404CC7E0, 0x140175400, 0x140523940).

Others from the same day:

- **A stored-callable temporary set up after `lea rcx,[rax+...]`**: `// iblis: std:c++17`, and `Get()->Send(t)` with `Send` building the callable
  as an argument; the vtable then goes in last (0x140BC46E0).
- **Quest set-up functions**: clear the callback table, set the callbacks in order, assign a state struct returned by value, then the fields. The
  order of plain assignments decides the rest; trying orders by hill climbing (swap two, keep if closer) solved about ten.
- **Old near misses may match now**: the checker has learned a lot since. Run `match.py` on `best.cpp` before writing anything, also with
  `// iblis: fp:fast` for float loops (0x140FB45A0) and `std:c++17`.
- **`bt eax,0Fh` after `GetKeyState`**: `(unsigned int)GetKeyState(k) >> 15 & 1`; with `& 0x8000` it is `bt ax` (0x14065E7E0).
- **Standard library templates the game compiled itself** (`std::stringbuf`, `std::filebuf` members): include the header and instantiate the
  member explicitly under the marker, `template std::streambuf::int_type std::stringbuf::overflow(...)`.

## EnTT views, key-table visitors and queued jobs (2r-m2zg, 2026-12-22)

- **Try `// iblis: std:c++17` before anything else**: by itself it fixed an rax/rcx swap (0x140665750).
- **`t.begin(), t.end()` as call arguments**: hold `begin()` in a local first (`E* const pFirst = t.begin();`) when the original has the first
  pointer in the higher register and the end in the lower one (0x14068A020).
- **Constant-size `memmove` from an initializer list**: it stays a call from 16 bytes up and is inlined at 8 (audio groups, 0x1400302A0).
- **Range-for over a `const Map&`** puts a saved register in rdx's home slot where a loop over a pointer parameter uses r9's (0x1400A22D0).
- **`basic_view::traverse<Comp, Func>`**: explicit instantiation from the published header with `#define ENTT_PAGE_SIZE 1024`. The pools tuple
  lies last component first, component sizes come from the index strides, empty components are left out of the call, and a functor over
  8 bytes goes by address. `view.begin()` can't be marked, so write view and iterator as plain classes with the library's bodies (0x1408442A0).
- **Emplace in another unit**: `template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50`,
  and for vector growth `template<> template<> C* std::vector<C>::_Emplace_reallocate<C>(C* const pWhere, C&& tValue);   // 0x...`.
- **A temporary's fields stay in registers although its address went to a callee**: `__declspec(noalias)` on that callee (0x1407C81D0, 0x1405889D0).
- **A copy and a move constructor of one class can't both be marked** (same first parameter type): put the move constructor in another class
  with the verified name and placement-new it (0x1408517E0).
- **Shared-pointer add-use that reloads the control block on each path**: `_InterlockedCompareExchange` with a plain first read, not
  `std::atomic` (0x1405889D0, 0x14089C5C0).
- **Circular search one byte off in a jump**: write the first loop as `do { if (p == pEnd) { second loop; return; } if (match) break; ++p; } while (true)`.
- **Protobuf constructors**: `memset(has_bits, 0, sizeof has_bits)` between `cached_size = 0` and the first string pointer gives the merged
  8-byte zero store (0x1410A13E0).

- **Accessors that make their sub-message on first use, every zero an immediate and `rax` stored on the null path** (0x141064340 and 14 more, long
  open as "LTCG late inlining"): clear the has-bits and the cached size (0x10, eight bytes) in one byte loop, `for (i < 8) aHasBits[i] = 0;`, after the vtable
  store. The loop comes back as one immediate store, no zero register is made for the others, and the vtable's `lea` lands after the
  first store. With an `int` at 0x18 loop over that one (four bytes) instead; with a qword at 0x18 and an `int` at 0x20 loop over 0x10 and 0x20.
  Written out byte by byte instead of in a loop, the `lea` comes one instruction early.
- **One register swapped with another around a timestamp difference** (`rbx`/`rdi`, 0x140C09570 and two siblings): keep the difference in the time class itself
  (`operator-` and a `ToMs` that both return the class) and store its member; a plain `__int64` local gives the other order.
- **Two registers swapped for the whole function: look for an argument that is already in place.** A call that sets only `rcx` may pass a second
  argument that still sits in `rdx` from the function's own entry. Passing it gives the parameter the extra use that decides the order
  (0x140522B90: 16 bytes off until 0x140522910 got its second argument).
- **`basic_view<Entity, exclude_t<>, Component>::each(Func)`** is one explicit instantiation from the published header, visitor inlined
  (0x14054F460, 692 bytes at the first try). A `const Component` and `push_back(const&)` instead of a temporary are the choices to try.
- **A vtable store that belongs after the member copy**: `std::launder(this)->pVtbl = ...` in the constructor's body.

## Inlined members, builders and JSON readers (2r-oahk, 2026-12-22)

- **A result stored to a field before any later load moves above it**: the inlined reader wrote through an out-pointer in both branches
  (`if (found) *pOut = ...; else *pOut = 0;`). The two stores merge at the join and stay ahead of the next statements; returning the value and
  storing it once lets the scheduler float it down (0x1405B1C30).
- **rapidjson lookups**: write the member iterator as a class (empty default constructor, copy constructor, `operator!=(const&)`) and `MemberEnd()`
  as `&members[size]`. That gives the mask-first end pointer where plain pointers don't (0x1405B1C30).
- **Two vectors loaded first and stored in the other order**: build both in one small struct whose constructor takes them by value (0x1405B1C30).
- **A saved register that seems to do nothing** is an inlined member's `this`: make the helpers members of the array or list class
  (0x14078FF00, 0x140790570).
- **A null test repeated although the pointer was just tested**: `if (p <= 0)` keeps it, `!p` is threaded away (0x14078F020, 4 bytes left).
- **`mov rax,-1` followed by `mov eax,edi`** in an `int` function: `return (int)-1ll` (0x14016E420).
- **One register shared by two inlined blocks**: one variable for both and a `goto`; a `[&]` lambda keeps a store before the next load
  (0x140F23BE0).
- **A by-value class argument built in place** needs a real constructor and `std:c++17` (0x14107DB30).
- **A last `Free` as a tail call though a struct with a destructor was passed on**: `__declspec(noalias)` on the callee that got it (0x14005F7E0).
- **`nanoseconds` members zeroed with `xor eax,eax; mov [..],rax`**: default member initialiser `std::chrono::nanoseconds x{}` (0x140609920,
  0x140C3EFD0).
- **Argument order off by one move**: name the inner call's result in a local at the top of the inline helper (0x1403CB0F0).

- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x0000000140284210, argument 10 ([rsp+0x50]): all 13 call sites store arguments 5 to 10 and none stores the eleventh; the frames keep its slot (0x68 in the three plain forwarders, where ten arguments need 0x58); the callee reads the first ten and never the eleventh; no tail calls. Makes 0x140284680, 0x140284780, 0x140285550 EQUAL (sources in
  queue/attempted, NOTES.md).
- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x0000000140248F70, argument 4 ([rsp+0x20]): none of its 25 call sites stores a fifth argument; the callee never touches that slot; the small callers keep it in their frames (0x30 with one register pushed, 0x38 with none). Makes 0x1400E1240, 0x1400E1310 EQUAL (sources in
  queue/attempted, NOTES.md).
- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x0000000140295D60, argument 4 ([rsp+0x20]): its one call site (in 0x140391400) stores nothing there and keeps the slot (frame 0x30); the callee only writes the slot (a byte 0xEF) before any read. Makes 0x140391400 EQUAL (sources in
  queue/attempted, NOTES.md).
- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x00000001407AC910, argument 4 ([rsp+0x20]): its two call sites (0x1407AC370, 0x1407AC5D0) store nothing there and both keep the slot in a 0x30 frame; the callee never touches it. Makes 0x1407AC370 EQUAL (sources in
  queue/attempted, NOTES.md).
- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x00000001407AC5D0, argument 4 ([rsp+0x20]): the two factories 0x1407AC4D0 and 0x1407AC550 make a plain call from a 0x30 frame where a four-argument constructor would be a tail call from 0x20; the constructor passes the same unused value on to 0x1407AC910. Makes 0x1407AC4D0, 0x1407AC550 EQUAL (sources in
  queue/attempted, NOTES.md).
- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x0000000140B65650, argument 4 ([rsp+0x20]): its one call site (0x140AAD3D0, a forwarder) keeps the slot in a 0x38 frame and stores nothing; the callee never touches it. Makes 0x140AAD3D0 EQUAL (sources in
  queue/attempted, NOTES.md).
- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x0000000140E98880, argument 4 ([rsp+0x20]): its call site in 0x140E99240 keeps the slot (frame 0x58) and stores nothing, 0x140E99170 tail-calls it; the callee uses the slot only to keep a byte 0xFF it writes itself. Makes 0x140E99240 EQUAL (sources in
  queue/attempted, NOTES.md).
- **A frame 0x10 bytes larger than ours, nothing stored in it, every other byte equal** has two causes. (1) A callee's last stack argument was
  dropped: add the argument, value `1`, and see whether the match then only asks for a review. (2) A 12-byte or 16-byte struct was read through a
  copy that the compiler removed: `Row tRow = g_aRows[i]; tRow.Get(2)`, where `Get(int i) const { return aValues[i]; }`. The copy goes away, its stack
  slot stays, and the field's offset stays unfolded (`lea rax,[table]; mov r10d,[rax+r9*4+8]`; 0x140FB4480, 0x140FB4500). The second form
  also gives the frame where the dropped argument's store upsets the order of the other arguments (callers of 0x14024CFD0: 0x1400C5DD0, 0x1400C5E40,
  0x1400C5EC0, 0x1400CC6B0, 0x14011BAA0, 0x140505040).

- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x000000014028C8D0, arguments 4, 5 and 6 ([rsp+0x20], [rsp+0x28] and [rsp+0x30]): all six call sites store only [rsp+0x38] and [rsp+0x40] and keep the three slots below them in a 0x58 frame; the callee reads arguments 7 and 8 and never touches the three slots. Makes 0x14028D110, 0x14028D170, 0x14028D670, 0x14028D920, 0x14028DC40, 0x14028DA80 EQUAL (sources in
  queue/attempted, NOTES.md).
- **A callee-saved register that is saved but never used, and rdi/rsi used where ours takes rbx**: the work is an inline method on an inner object
  (`pOwner->tList.Free(p)` with the lock and the list as members of `tList`), not on the owner. The inner `this` took rbx and was folded away
  (0x140ABCE80).
- **A null test kept on a pointer that was already read through** (`mov rax,[rbx] ... test rbx,rbx`): read through an expression on the parameter,
  `*(pThis - 0x18)`, not through the variable that is tested (0x1402DD560).
- 2026-12-22 (chat 2r-9ydx), for build/ltcg_dropped_args.json: 0x0000000140AF8340, argument 1 (rdx): its four call sites (0x140AF86B0, 0x140AF8CB0, 0x140AF8F50, 0x140AF90E0) set rcx, r8 and r9 and never rdx; the callee (submitted, equal) never reads rdx. work/140AF8CB0/candidate.cpp is equal with it.
- 2026-12-22 (chat 2r-9ydx), for build/ltcg_dropped_args.json: 0x0000000141455110, argument 0 (rcx): the call in 0x141454BD0 leaves the hash bucket in rdx only and never sets rcx; the callee overwrites rcx before it reads it.
- **Zero byte taken from another register, or from the error's own register, after an inlined "Success" copy** (0x140AE0390, 0x140AF3840): the error code is a one-member struct (`struct SystemError { int nCode; }`), returned, tested and passed by reference. With a plain int the copy uses ecx and the zero comes from eax.
- **Two locals that share a stack slot** (0x140AF8CB0): put each in an inline helper or block of its own. A block around the first alone isn't enough, because the second then lives in the enclosing scope. The callees that take the first one's address must be in the unit as `static __declspec(noinline)`.
- **A caught exception's code in a slot far from the result's** (0x140AD79A0): write the filter in place, `__except (nException = _exception_code(), 1)`, not through an inline function that takes the address.
- **A virtual or table slot loaded before the arguments are chosen**: `mov r9,[obj]; test; ...; call [r9+8]` is the slot's address in a local
  (`auto* ppfn = &p->pVtbl->pfnCreate; ... (*ppfn)(...)`, 0x1405F7B30); `mov r9,[rcx+8]; mov rcx,rax; call r9` is the function pointer itself in a
  local (0x1405FD710). A real virtual call always loads the table last.
- **An 8-byte value written to a home slot and never read, beside `cmp [flag],0; jne; mov [flag],1`** is an optional assigned through a temporary:
  your own class with aligned storage and `bool engaged`, `operator=(Optional&&)` with the engaged/not engaged cases (0x1401A1F20); `std::optional` keeps two bytes too many.
- **One result variable instead of early `return false`** (`bool bResult = false; if (valid) {...} return bResult;`) fixes the register dealing of
  small guarded readers (0x140469F40, 0x14046A060).
- **The dice through a local seed pointer** (2r-l19c): `D2SeedStrc* pSeed = &pUnit->pSeed;` and `(int)(SEED_Roll(pSeed) % 100) < n` in each branch gives another
  hoisting than a helper that takes the unit: only the product, the sum and the low store are shared, the high store stays in each branch (0x14046BC70, 0x1404AB780). A limited
  roll must return `unsigned int` (0x14046A180, 0x140468480), and so must a class id getter whose -1 is `mov r, 0FFFFFFFFh` where ours is `lea r, [zero-1]` (0x140467C80).
- **Two registers swapped on a table value** (2r-l19c): give the local the table's own type, `const short nMode = p->wAiParam[2][n]` instead of `int` (0x14046BC70); a base id
  checked and handed back as `short` (0x140462260).
- **Two calls that differ only in constants and share their tail**: write `if ... else ...`, not two early returns; the early return pairs one of them with an earlier twin
  instead (0x14044B090). A path pointer read once into a local before two float stores keeps one load (0x1404A5960).
- **The same roll in both branches is hoisted**: with the assert in front and the seed roll written inside each branch, the compiler moves the
  common part above the test and leaves each `% 100` in its branch (0x14044AF70, 5 bytes left: the high word is loaded too late).
  How much is shared depends on the source (2r-l19c): the roll must be written on the unit's own fields (`pUnit->pSeed.nLowSeed`) in an inline function that takes the
  unit, not through a helper that takes the seed. Without an assert in it everything up to the `mul` is shared (0x140463C00, 0x1404A0EE0), with `D2_ASSERT(pUnit)` in it
  less (0x140449CA0). The combat flag must be a local: as `p->bCombat` in the `if` it is folded into the compare and the stores move above it.
- **A place in a list passed as a record** (0x14047D030, 2r-l19c): the index was loaded too early as the second argument of an inline helper; a small record {mode, index}, made by
  an inline function and passed on by value, evaluates the mode first and gives the image's registers. A verified neighbour (0x14047D860) already had the record: look at every
  verified unit that reads the same globals before trying spellings. Then `!(nCount <= nIndex)` for the compare, and a second inline function for the last register copy.
- **A clamp with two `cmov`** is two ternaries, one after the other: `n = n < 12 ? 12 : n; n = n > 36 ? 36 : n;` (monster AI, 2r-l19c).
- **`lea edx,[rbx*2+10h]`** is `2 * (n + 8)` written out at the call, not twice a local that holds `n + 8` (0x14044F2C0, 2r-l19c).
- **`jbe` in a test for three neighbouring values** comes from `n == 731 || n == 732 || n == 733`; its arm then lies last (0x140456910, 2r-l19c).
- **Where to try an empty loop** (allowed as the last resort, with its label): `docs/handoff/lane19/scripts/lp1.py VA` judges one at every place; of 54 near misses two came out equal,
  five more moved closer, so it is worth one run and no more (2r-l19c).
- **`x % 10 + 20` that isn't folded**: `int nRange = 10; int nBase = nRange * 2;` (monster AI, 2r-l19c).
- **Coordinates loaded before the room is asked for**: an inline wrapper that takes nX and nY by value (0x1404AA170).
- **An index loaded with `movzx` once and used in every branch without a copy** is a 64-bit local (`unsigned long long n = p->nByte`, 0x14044AF70).
- **`add eax,-2; cmp eax,1; ja`** is `n >= 2 && n <= 3` (0x140AD3F10). There, too, an argument register that seems unset is the caller's own parameter.
- **A cookie the original lacks** often comes from a char array in a local struct: use integer fields for the padding (0x14044AF70).
- **A member array taken as a nested struct** (`pShapes->tShapes`, a range-for over it, then `tShapes.Clear()`) lets `add rbp,[rax+38h]` fold (0x1405B1800).

## Stores and loads the scheduler may not move, and other small levers (2r-qssz, 2026-12-22)

- **A member store that the original keeps in front of the read-modify-writes after it** (`movss [rcx+28h],xmm2; or [rcx+0A4h],10h; or ...`, ours puts the
  store last): write that store as an intrinsic, `_mm_store_ss(&p->f, _mm_set_ss(f))` for a float, `__iso_volatile_store32((volatile int*)&p->n, n)` for an
  int. A volatile store or a barrier doesn't do it. Fifteen setters of 0x140D5xxxx came from this alone. The same for loads: `_mm_load_ss`,
  `__iso_volatile_load32`. `contrib/automut.py` MSET=B tries it on every member store and load; it also solves functions of other kinds
  (0x1405F6130). MSET=A tries volatile stores, barriers, `noalias` callees and by-value against by-reference helper parameters: about 1 near miss in 70.
- **min or max chosen between two addresses** (`lea rax,[a]; lea rcx,[b]; cmovbe rax,rcx; movss xmm2,[rax]`): `const volatile float* p = f > 5.0f ? &fHigh : &fKept;`
  and read `*p`; const-reference helpers fold to `minss` (0x140CD8BF0, as in 0x1401796B0, 0x1408756A0).
- **A virtual call through a register** (`mov rcx,[r15]; mov r8,[rcx+1B0h]; mov rcx,r15; call r8`): read the slot into a local function pointer first
  (0x140CD7E80, 0x140CD7D80).
- **`sub eax`, then `ja` with the short case first**: put the range test in a small inline `IsQuestLevel(n)` (0x14033B630).
- **The allocator call's size and alignment set up before anything else** although the next callee's first argument is dropped: give that dropped argument the
  value the alignment has, `(void*)8` (0x14083D590 and six more).
- **A zero that stays in a register** for a map's emplace: `*(decltype(p->pNext) volatile*)&p->pNext = nullptr;` (0x140156B70, 0x140C33B80).
- **neg/sbb/and out of a component's test**: the components in locals (`y, z, w`, then `x`), `Mask(x) & n` with `x ? -1 : 0` (0x140FBB950).
- **`movzx eax,[flags]; and eax,10h` through a null test**: an accessor that returns the masked int and has the test inside (0x1401BA5C0).
- **`n % 5` as a multiply by 0x99999999**: `++n; n += n / -5 * 5;` (0x1402B9B70).
- **The failing exit last**: the working case as a positive block, `return false` at the end of the function (0x14015B990).
- **A member read again after an inline bounds check**: `*(const T volatile*)&p->x`, and pass the entry to the search helper, not its name (0x1405F7DF0).
- **Equal, but only with an unreviewed dropped argument**: listed in docs/notes/claude.md, "Dropped arguments waiting for review".

## Small inline functions around calls, values and checks (2r-m14k, 2026-12-22)

Most calls in the original go through a small inline function (`UNIT_GetX(pUnit)`, `STAT_Set(...)`, `ent.valid(e)`). Its parameters are worked
out before the call is set up, and its early returns become one value. A source that calls the outer function directly has the same meaning
and other registers. `contrib/reshape.py <VA>` tries this and a dozen other rewrites on a near miss and names the call that matters. A scan of
2,600 near misses with the first of them solved these without any other idea: 0x14061FEB0, 0x140107250, 0x1400FFBF0, 0x140364F10, 0x140C24980,
and it was the main step in 0x14042F9C0, 0x1404F7300, 0x140416350 and 0x140251820.

- **Forward the arguments**: `static __forceinline void AddPanel(List* p, Widget** pp) { sub_1402811F0(p, pp); }` in place of the plain call. One call
  is usually enough; it is often a call later than the first difference.
- **All of a getter's inputs as parameters**: the original read `pUnit->stats`, then the stat id, and only then tested the list. That needed two
  levels, `GetListStat(pUnit->stats, nStat, pUnit->tableIndex)` around `GetRecordStat(stats, nStat, sub_1400DD5D0(nVersion, nStat))` (0x140251820).
- **The unit type check is a function**: `inline int Type(Unit* u) { return u ? u->type : 6; }` and `Type(u) == 4`. With it the null check survives long
  enough to give each repeated getter its own reload and the first failed check one jump to the end (0x140226E40); `u && u->type == 4` gave other
  registers in the last two of ten copies.
- **`cmovne` with the kept value in rcx**: `return t != u ? t : nullptr;`, not an assignment under an `if` (0x14042F9C0, 0x1403FEF50, 0x140364F10).
- **One result variable against early returns**: a `je` to the shared exit with eax already zero, where ours jumps to an `xor eax, eax` two bytes before it,
  is a function that sets `pResult` along the way and returns it once (0x14061FEB0). Moving the body to an inline of its own does the same for free
  functions (0x1407558E0).
- **A constant the compiler should not know**: after `if (id != 290) return;` ours passed 290 on, the original passed the variable. The check was a loop over
  a list of ids, `HasClass(&id, 1)`; it unrolls to one compare and the value stays a variable (0x140416350).
- **A counter that runs down beside a pointer** (`mov r12d, 3` ... `sub r12, 1`): `const Row* p = &aRows[i];` inside `for (unsigned i = 0; i < 3; ++i)`, all reads
  through `p` (0x140251820).
- **`movsd` + `mov eax` for 12 bytes**: a three-float struct member, not a double and an int (0x1407C64C0).
- **`lea eax, [rdi-1]` / `test eax, eax` after `lock xadd`**: `long n = _InterlockedExchangeAdd(&n, -1); n -= 1; if (!n)` in statements of their own (0x14075B530).
- **Quest and object lookups with three or more flag reads**: the bit masks come from the shared table through an inline `GetFlag(pData, nQuest, nBit)` (0x1403EB860);
  an out-string on one branch is `return new (pOut) String();` (0x1412CF5C0).

Found on the way, for build/ltcg_dropped_args.json (each function named is complete but for this argument):

- 0x00000001401356F0, argument 0 (rcx): its direct call sites (0x140075F20+0x76, 0x14061CF70+0x504, 0x14065E1B0+0x68) load nothing into rcx after the call before; the
  callee writes rcx before reading it. Frees 0x14065E1B0.
- 0x00000001401F4CE0, argument 0 (rcx): the same at both call sites, 0x1401F3C00+0x75 and 0x1401F3FA0+0x38. Frees 0x1401F3FA0.
- 0x00000001400F64D0, argument 2 (r8): its one direct call site, in 0x1400F66D0, never sets r8; the callee writes r8 before reading it. Frees 0x1400F66D0.
- 0x0000000140080280, argument 0 (rcx): nothing in rcx at 0x14012F310, 0x140082070+0x46 and 0x14075B530+0x52; 0x140080350 calls it with its own rcx still in place. The callee only
  spills rcx and overwrites the slot. Frees 0x14012F310 and 0x14075B530.
- **The `each` recipe in full** (about 25 functions in a day; `queue/*/14054FBB0` is a short one to copy). The visitor looks the entity up in a table
  and emplaces the component elsewhere. What to choose per function: the component's size from the index stride; `push_back(Component(t))` when a
  temporary is made, `push_back(t)` when the copy goes straight in; `return pBegin + pTable->nEntries` or `pTable->End()` for the miss (it decides
  where the loop's index lives); `const` or plain component; the found entry stored at once or after the emplace.
- **A temporary of plain data without a stack cookie**: give it an empty user constructor (`T() {}`), or hold a pointer in it.
- **A growth function that takes the temporary's address makes ours reload it**: `__declspec(noalias)` on `_Emplace_reallocate` (0x14068BC90).
- **A visitor whose entity is loaded before the component's address**: take the entity by `const entt::entity&` (0x1408A2530).

- **A saved register one home slot further on than ours (`[rsp+0x10]` where ours has `[rsp+8]`), and nothing ever stored in the free slot**, in a function
  that sets an optional (`cmp [has],0; mov [value],eax; jne; mov [has],1`): the slot is the temporary of the game's own optional, gone after
  optimisation. It stays reserved only when the value lives in raw storage and is **constructed in place**: `alignas(int) char aValue[4]; bool bHasValue;`,
  a constructor `new (&Get()) int(nValue); bHasValue = true;`, and `operator=(const Optional&)` with `if (tOther.bHasValue) { if (bHasValue) Get() = tOther.Get(); else
  { new (&Get()) int(tOther.Get()); bHasValue = true; } } else bHasValue = false;`. Assign the plain value: `g_t = nValue;`. std::optional leaves an 8-byte copy, a plain
  struct leaves no slot. 0x1401AC960, 0x140C3B7C0, 0x1401AD6E0; it also turned rax into r8 in the allocator call at the end of the
  two deleting destructors. Worth trying wherever a home slot is skipped for no visible reason.
- **`push rdi` or `rbx` order wrong in a compare written twice**: change which size is read first inside the compare helper (0x140753470).
- **Stores before a loop that ours moves behind the loads of the loop's bounds**: write the loop as a range-for over a small {data, size} struct
  with `begin()` and `end()` (0x140621ED0).
- **A second read of a pointer and its null test that ours joins with the first** (jump to the second read, not past it): one volatile read, labelled
  (0x14018B280).

### Log messages, atomics, run-time tables and strided copies (2026-12-22, chat 2r-cl12)

- **The log macro of the 0x1413xxxxx network code** (calls 0x1412A3530, 0x1412A3480, 0x140C04AF0, 0x1412A4F20; about 60 functions). The whole
  thing is `if (IsLogged(4)) LogMessage(category, 4, "", 0).Stream() << "..." << text;`. Copy it from the solved 0x1412D4240 (or 0x1412DE960,
  0x1412BD540, 0x1412FEC40 for numbers, callbacks and strings). The part that was missing: the sink's level at +0x179 is a
  `std::atomic<unsigned char>` read with `.load()`. That gives the separate `movzx eax, byte [..]; cmp al, 4`; a plain or volatile byte does not.
- **FILETIME to milliseconds with the 0x5E6684F4B3960000 constant in rcx and the product added to it:** it is `std::chrono`
  (`nanoseconds t = duration<long long, ratio<1, 10000000>>(ticks); t -= ...; duration_cast<milliseconds>(t)`), as in 0x1412FEE20. The other
  operand order (constant in rax) is the plain expression.
- **A small struct passed by value that the original keeps in its home slot** (`mov [rsp+0x10], rdx`, then reads both from bl and from memory):
  give the struct a user-declared copy constructor, `T(const T&) = default;` (0x141306280). Without it our compiler splits it into registers.
- **A by-value string parameter or temporary:** make the string its own struct with its own destructor, inside the struct that is passed. With the
  destructor on the outer struct the saved registers swap (0x1412E8A50).
- **Weak pointers:** the count is `std::atomic<int>` and the lock loop is `compare_exchange_weak` in a `TryAdd()` (0x1412F4FE0).
- **Strided vertex copies** (0x1410034D0, 0x141007290): the source is a `Span {pData, nCount, nStride}` returned by an inline helper. While it is
  in scope the last `memset` is a call and not a jump. Copy an element through a local (`const T t = src[i]; dst[i] = t;`) when the load's address is
  computed first.
- **Function-local static tables that our compiler folds into constants** (0x14003D250 and its neighbours): wrap the first field's name in a
  `__forceinline` function that does `_ReadWriteBarrier(); return szName;`. The guard and the run-time stores come back. Two 16-bit members in the
  field struct stop the 16-byte constant merge.
- **Float min/max on vectors:** `_mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a), _mm_set_ss(b)))`, with the result in a `float r[3]` filled by a loop, gives
  the original's registers (0x1408C7630).
- **`std::bind` callbacks handed to an executor** (0x141077300, 0x141074F00): the bound arguments are laid out last one first, and in the second form
  the handler goes to the callable's constructor by value, before the vtable is stored.

- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x0000000140B911F0, arguments 3 and 4 (r9 and [rsp+0x20]): all ten call sites keep the fifth argument's slot (every frame is 0x10 larger than its locals) and store nothing in it; none sets r9; the callee writes the constants 0x80 (block count) and 0x10 (alignment) into the pool where it takes the block size from r8, so the link put the two constants every caller passes into it; agrees with the proposal for 0x140B9DF70. Makes 0x1412BF980, 0x1412BAB50, 0x1412BFDD0, 0x140B9D550 EQUAL (sources in
  queue/attempted, NOTES.md).

- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x0000000141076CC0, argument 2 (r8): the callee never reads r8 before it writes it; its only call site, 0x141077080, leaves in r8 the end pointer it passed to the call before. Makes 0x141077080 EQUAL (sources in
  queue/attempted, NOTES.md).
- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x000000014040EF50, argument 1 (rdx): already proved by ltcg_prove.py; 0x14040F020 tail-calls it, and tail calls take reviewed entries only. Makes 0x14040F020 EQUAL (source in its NOTES.md).
- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x00000001403E6B70, argument 0 (rcx): the callee only stores rcx in its home slot, which is overwritten before it is read; 0x1403E7D20 leaves rcx holding whatever the call before it left. Makes 0x1403E7D20 EQUAL (source in its NOTES.md).
- 2026-12-22 (chat 2r-5fe7), for build/ltcg_dropped_args.json: 0x00000001400EDBA0, argument 1 (rdx): its only caller passes the key 0xAE27289007417BE3, which the link put into the callee (`movabs r8, 0xAE27...` at +0x15). 0x1400ECA50 is then exactly the 10 bytes of one `movabs rdx, imm64` too long; tools/ltcg.py does not list `movabs` among the setups it can remove, so that needs both the entry and a look at SETUP.
- **Tricks (2r-5fe7, 2026-12-22):** a one-member struct around a local (`struct { unsigned long long v; } t`) changes which register it gets, and doing it to both the counter and the pointer of a constructor loop swaps the pair (0x1408B8DC0, 0x1401EE9A0). `return (unsigned char)c` from an inline that reads the byte into an `unsigned char` first keeps `movzx ecx,[..]; mov eax,ecx` (0x1402DD200). A value the original computes before the branch that uses it: read it through a reference (`auto& t = now.n;`), which stops the compiler sinking it (0x140C09DB0). `or byte ptr [mem], imm` next to a cached byte: write `*p |= m` through a pointer local (0x1403B4F80).

### Hash map inserts, EnTT views written out, and class order in memory (2026-12-22, chat 2r-qssz)

- **`contrib/know.py <VA>`** prints a function with what the solved sources know about each callee: declaration, small types, dropped arguments
  (reviewed or only proved), strings and vtable slots. Most functions of 40 to 100 instructions can be written straight from it.
- **blz hash map `operator[]`** (rehash call, hash, chain walk, 0x10-aligned node, `divss; comiss [map+0x18]`, rehash again; 94 were open):
  `contrib/families/hashmap/gen_map.py` writes the variants. The part that was missing in the near misses is a saved register that is never used, or
  the node one register later: fill the node's pair through a `__forceinline` member, or by placement new with a constructor (0x140BB24D0,
  0x14129E690, 0x1410E3C90, 0x141319270, 0x1410B0B80). A value with default member initialisers made with `T()` clears its last 8 bytes first.
- **Inserts that return {iterator, inserted}**: 0x1410E8880 (integer key, copied or moved pair) and 0x140C2E500 (string key) are the patterns.
- **A `basic_view::traverse` or `each` is an explicit instantiation** of the EnTT header in Source/Include: `template void
  entt::basic_view<...>::traverse<Comp, Visit>(Visit) const;` and `::each(Visit) const;` (no template argument on `each`). The last component of the
  view is the first pointer in memory. A driver component that is `const` reads its value through the page table, one that is not reads it
  from the array directly, so that load tells which it was (0x140542800, 0x1408A2A70).
- **`for (auto t : view.each())` with `std::get<0>(t)`** and not a structured binding (0x14083FEF0).
- **An array's push of a value that may be its own element**: compute the new slot first, then `if (nIndex < nCount) *pWhere = pData[nIndex]; else
  *pWhere = nValue;` gives two stores and a jump; the conditional expression gives one store (0x14083FEF0).
- **A shared pointer parameter's destructor**: copy the count to a const local first, or every use loads it again (0x140D2DEF0). A message helper that
  takes the event and reads the text from it, not the text itself, loads the text after the hashes.
- **A stack object whose two pointers are copied as 16 bytes afterwards**: an array of two pointers with alignas(16) read back with `_mm_load_ps`
  (0x1404CC430, all but the order of two stack slots).
- **Text of the last element of a repeated string, for the UTF-8 check** where the original loads the elements pointer before the size: an accessor
  `field_at(int i) const { GOOGLE_DCHECK_GE(i, 0); return *(*(const T* const* const volatile*)&field_)[i]; }`. The dead check stays in: it
  decides the frame size (0x141191FA0, 0x14120EE20, 0x14112EF30, 0x1406D5990).
- **Lite SerializeWithCachedSizes that tools/pbserialize.py refuses** ("not slot 9 of a message vtable") are written from tags and offsets the same way
  (0x1413A2BB0, 0x141342E80, 0x141384300).
- **Functions that build a reply on the stack and hand it to a client** ("Client::Run" shape): the order of the constructor's zeroing statements is the
  only thing left; try the permutations (0x1411FFD30, 0x14119EAE0, 0x1411D1870).
- **`movzx ecx, r8w` made twice for one mode test**: write the test with `goto` out of both arms (0x14099AB90).

### Inserts, JSON readers and an optional key (2026-12-22, second part, chat 2r-qssz)

- **`// iblis: std:c++17` changes the order of evaluation of a virtual call.** `Alloc()->Allocate(n, 16)` gives `mov rcx, rax`, the arguments, `mov rax, [rax]; call [rax+8]`.
  C++14 gives `mov r9, [rax]; call [r9+8]`. A function pointer read first (`auto pfn = p->vt->Allocate; pfn(p, ...)`) gives `mov rcx, [rax]; mov r9, [rcx+8]; mov rcx, rax;
  call r9`. So the three shapes tell which source it was (0x14050EA50, 0x140BD80A0).
- **Emplace into a chained table**: `const auto& nodeKey = node->nKey;` for the compare and `if (*link) { auto existing = *link; ... }` for the found case (0x1412C3980).
- **Fill a node's pair or a local struct through an inlined member** (`pNode->tPair.CopyFrom(tKey)`, `tNew.Set(2, nValue, nPort)`), not field by field: it fixes the
  register order and can let the saved registers go to the parameters' home slots.
- **An optional in a key**: `value_or(8)` in the hash and `return a && b ? x == y : a == b;` in `operator==`.
- **No /GS cookie where a string is made for one call**: pass a temporary by value to a callee with a declared copy constructor, `f(obj, String(x))`. A named local gets one.
- **rapidjson's `Consume`** is `if (Peek(is) == c) { is.Skip(); return true; } return false;` with `Peek` as `cur != end ? *cur : '\0'`, which gives one end test. The callee's equal
  body in an anonymous namespace, noinline, tells the caller which registers it leaves alone (0x1407583D0, 0x140758A80, 0x140758840).
- **A destructor that loads its pointer before the allocator**: `char* pOld = pData; pAlloc->Free(pOld);`.
- **`cmp` where `return a == b` after a memcmp gives `sub`**: `if (n && memcmp(...)) return false; return (int)nLeft == (int)nRight;`.

## Descriptors, defaults and near misses in layout (2r-m2zg, 2026-12-22)
- **A copied protobuf message whose zero stores merge into `movdqu` where the original keeps qwords**: write the fields as the class has them (`unsigned has_bits;
  int nCachedSize; void* f_18; unsigned f_20, f_24;`). A pointer beside two ints is left alone, two pointers are merged. `has_bits[1]` makes the
  whole callable a /GS buffer and moves it past the job's slot; a scalar with `memset(&has_bits, 0, sizeof(has_bits))` keeps `xor eax,eax; mov [..],eax` (0x141085E70).
- **`Target t(p + i++ * nStride, n, 8)` with the pointer in the wrong register, stored too late**: name the product, `const unsigned nOffset = i++ * nStride;`. The record
  needs a constructor, one record per block; a two-argument constructor leaves the last field of the block that does not store it (0x140F5C870).
- **`call; xor edi, edi; mov ecx, 1; test al, al; cmovne edi, ecx`** at the end of an if chain: `unsigned n = 0; if (A()) n = 4; else if (B()) n = 3; ...` in the inline
  function, not early returns (0x14074F900).
- **A copy assignment that keeps the other array's count in a saved register**: read it into a local, use it for the two comparisons and the first copy, and read it again
  after the Free (0x140909440; the global allocator's variant, 0x140896F00, has no such local).
- **push_back with a jump round the second store**: `if (nIndex < nCount) *pTo = pData[nIndex]; else *pTo = nValue;`; the EnTT loop's callback takes the entity by value and the
  visitor by reference (0x1408E8D10).
- **`and edx, ebp` / a 4x loop / a compare's registers**: three open near misses with notes in queue/attempted: 0x1403E51F0, 0x14071C6A0, 0x140F16990 (2 bytes).


## Temporaries, views by value and slot order (2026-12-22, chat 2r-cl12)

From the regex/address/certificate helpers (0x1402DA0F0, 0x1402DA460, 0x1413AD620, 0x14131A870):

- `return bError ? Shared<T>() : tLocal;` is not the same as an `if` with two returns: the conditional makes two
  temporaries and moves the chosen one into the result. Two release sequences at the end of a function that returns one
  shared pointer point at it.
- Writing the argument's temporary out, `Compile(StringPiece(tText))`, gives it a stack slot that is shared with later
  temporaries. The implicit conversion gives it a slot of its own.
- `!pMemory ? nullptr : new (pMemory) T(...)` puts the null case first (`jne` over it). The plain `new` puts it last.
- A `StringView` passed by value, with constructors written by hand (pointer and size, and a memberwise copy
  constructor), keeps its two halves in registers after the call and gets the original's slots. An aggregate is copied
  with `movups` instead.
- Locals of inlined helpers get slots after those of the caller. `Digest tHash = Sha1(tKey);` with the stream inside
  the inline helper places the stream ahead of the digest; writing both in one body swaps them.
- A thread-safe static whose initialiser holds a temporary with a conditional free is laid out in two cold parts.
  `tools/pgo.py` moves only a single one, so such a function (0x1412D2CB0) cannot be reached yet.

## What finished near misses this afternoon (2r-m15k, 2026-12-22)

- **Judge a source with match.py, not with a byte count of your own.** 24 released sources were EQUAL as they stood: the tools have since learnt dropped arguments and
  home slots. Run `match.py --scratch --src` over a function's old best source before you work on it.
- **A register swap, `movsxd` against `mov`, or one home slot further**: make one parameter a one-member struct by value and copy it out, use it through a reference, or
  read the parameter through a reference (`Widget*& r = p;`). Try each parameter in turn. It settled about 25 functions (0x140958F50, 0x1401705E0, 0x14037C920,
  0x140262E30, 0x1401F76E0); a `[&]` lambda around the whole body did it for 0x14030F6E0 and 0x1410C43C0. Label the form non-original.
- **An entry store of a parameter nobody reads, whose slot a local uses later**: the parameter is a one-pointer struct by value (an iterator) and the code uses its member
  through a reference (0x1400D6200).
- **`cmp byte [rbx+r8], 0` where ours has `[r8+rbx]`** is the intrinsic `strlen`: `*sz ? strlen(sz) : 0`, not a written-out loop (0x140622B90, 0x140768320, 0x1405DEA50).
  With a literal the compiler folds it, so pass the string as `extern const char g_...[]`.
- **A generated serializer's repeated string, one byte off in the SIB**: protoc writes `WireFormat::VerifyUTF8String(this->x(i).data(), this->x(i).length(), SERIALIZE)`
  before the write; it is empty in a release build, but it decides the order (0x141341A90). `data()[index]` in another field's accessor did it in 0x14133E140.
- **A hash step's `shl 6` and `shr 2` in each other's registers**: name the two shifted values first (0x141070830, 0x141072D00).
- **`je` to a place a few bytes on, after the free in a destructor**: the pointer is cleared inside the `if`, not after it (0x140B3AD20, one byte).
- **`sub ebx, 1` for `cmp ebx, 1` in a switch**: the last case and `default` are both written out (0x140B3AD20).
- **Two stores or loads swapped**: move one statement to another place *and* put a barrier beside it, both at once; neither alone does it (0x1413AFC50, 0x141102AB0,
  0x140280980).
- `int n = (int)(long long)p; if (p) n = p->x;` when a null pointer is reused as the zero with a `cdqe` where the two ways meet (0x1403D69A0).
- `for (...; ++nIndex, ++i, ++p)`: the order of the increments in the image is the order they are written in (0x140155B90).


### Matched callees put into the unit, and what spoils them (2r-9ydx, 2026-12-22)

- The image's link step knew each callee's code: which volatile registers it leaves alone, what it writes. A unit gets the same knowledge
  when the callee's matched source stands in it as `static __declspec(noinline)`. With 0x140B4BD10 (hex text) in the unit, 0x140AE2D70
  went from three moves out of order to equal at once.
- **Never take that function's address, not even in `decltype(&f)` or through a cast function pointer** (`((void(*)(…))f)(x)`):
  the compiler then drops the knowledge and the call looks external again. Call it by name and cast the arguments.
- To avoid clashes of type names put the whole matched unit in `namespace Known_<VA> { … }` (includes outside) and call
  `Known_<VA>::sub_…((Known_<VA>::Type*)p)`. A callee that itself calls unknown functions tells the compiler little, so put its
  matched callees in as well.
- **`x--` on an `unsigned int` followed by a test gives `add [m],-1`; on an `int` it gives `sub [m],1`.** The same for ranges:
  `add edx,-4 / cmp edx,1` is `n != 4 && n != 5` on an unsigned parameter of an inline function, `sub edx,4` is the signed or in-place form.
  0x140AB8630 needed `p->nRefs--; if (p->nRefs == 0)` with an unsigned count.
- A header whose fields are cleared in an order that no plain list of assignments gives: try members with constructors, an array of
  one-member structs with a constructor among them (0x140AF1460: `struct K1 { unsigned long long n; K1() : n(0) {} }; K1 a[2];`).

## Classes the compiler takes apart, tuples and byte loops (2r-m2zg, 2026-12-22)

- **Stack arguments loaded where they are first used, and rbx/rsi/rdi saved to home slots, where ours loads them all at entry and pushes**:
  a small class takes the arguments. In 0x140E54100 `Stream(const float* pFrom, unsigned nFromStride, Repeat& t) : p(pFrom), nStride(nFromStride) {...}`,
  three of them on the stack, went from 57 differing lines to 17. The class must not hold the buffer whose address it takes: that keeps its fields in memory.
- **SSE loops: name every load first, then every operation** (`a0, a1, b0, b1, c0, c1`, then `r0`, `r1`, stores last). That gives the original's interleaving
  with the loads folded into `mulps`/`addps` (0x140E54100). `movaps xmm1,xmm0; andps xmm0,[b]; andnps xmm1,[a]` is a mask read twice in the source,
  `(~*m & *a) | (*m & *b)` (0x140E52A30).
- **`std::bind` and `std::tuple` keep their elements by inheritance, last argument first** (`tuple<A, B, C> : tuple<B, C> : tuple<C>`). Written as a flat struct,
  a queued job's move into its place on the heap has `mov [rcx],1` and shares registers; written as three derived classes with their own move
  constructors, 0x141091260 went from 28 differing lines to equal.
- **A hash of single bytes through the generic loop**: `for (unsigned i = 0; i < sizeof(b); ++i) nHash = (nHash ^ p[i]) * P;` on a one-byte value differs from
  `(nHash ^ b) * P`: the bytes are loaded first and the running hash is xored into them (`movzx eax,[r9+14h]; xor rax,r8`, 0x1409EEF40).
- **An array in the frame that isn't 16-byte aligned is a member behind other members** (zlib's buffer at +0x18 of its allocator, 0x140AACD40).
- **A band test whose second half is compiled twice** (`y < lo: test x; y > hi: test x again`): write the two arms, `if (y < lo) { if (x out) return 0; } else if (y > hi)
  { if (x out) return 0; } return 1;` (0x14023D770, a unit next to a rectangle).
- 2026-12-22 (chat 2r-9ydx), for build/ltcg_dropped_args.json: 0x0000000140AEF300, arguments 1 and 3 (rdx and r9): none of its call sites sets them (0x140AF9F00, 0x140AF9F40, 0x140AE2E80, 0x140AFA290, 0x140AFA500, 0x140AE4550, 0x140AF9CD0, 0x140AEE330); the callee clears rdx at +0x30 and writes r9 at +0x56 before any read. Makes 0x140AE2E80 EQUAL (source in queue/attempted). Two values that seem to be passed on untouched can be such leftovers: when a register pair will not come out, count the uses without them.
- 2026-12-22 (chat 2r-9ydx): the entry for 0x0000000140AEF300 (arguments 1 and 3) also makes 0x140AFA290 and 0x140AFA500 EQUAL (sources in queue/attempted).

## How to tell a C++17 unit, and noalias around an array (2026-12-22, chat 2r-cl12)

- **An allocator call shows the language version.** With two arguments, `sub_0000000140B3AC60()->Allocate(n + 1, 16)` compiles to
  `mov rcx,rax; lea rdx,..; mov r8d,16; mov rax,[rax]; call [rax+8]` under `// iblis: std:c++17` (the object comes first) and to
  `lea rdx,..; mov r8d,16; mov rcx,rax; mov r9,[rax]; call [r9+8]` without it. Of the verified functions that hold the first
  form 123 of 123 have the flag, of those with the second 0 of 20. Where the flag is needed and the arguments still run
  right to left, the source named one of them in a local first (0x1413B07D0).
- **A local array read in registers before a call, on both paths of a test** (`mov rbx,[count]; test rbx,rbx; je ..; mov rsi,[data];
  mov rcx,rdi; call`): the link knew which calls touch the array. `__declspec(noalias)` on every callee around it, with
  the destructor reading the data pointer once into a local, gives the original's flow (0x1410A3310). The same for a value kept in a
  register next to the local whose address was passed (0x14131CE20).
- **Two 8-byte loads narrowed to `mov eax,[..]; sub eax,ecx`** where the original subtracts 64 bits and stores 32: keep the size and
  the pointer in a small struct and set its members one by one (0x1413AB920).
- **`cmp r15,rax; jne; cmp r14,[rsp+x]` on a 16-byte value just stored with movups** is `memcmp(&a, &b, 16) == 0`, not two compares.
- **A copy of a 40-byte time struct of which 32 bytes are used** still needs all ten ints in the struct: the frame shows it (0x1407C1C90).

- 2026-12-22 (chat 2r-cl12), for build/ltcg_dropped_args.json: 0x00000001413AF990, argument 0 (rcx): the callee never reads rcx before
  writing it, and its call site in 0x1413AF630 sets only r8d and rdx.
- 2026-12-22 (chat 2r-cl12), for build/ltcg_dropped_args.json: 0x00000001410C4680, argument 0 (rcx): the callee loads its map from the global
  0x141E76FA0 and never reads rcx; its second call site in 0x1410C4530 sets only rdx.

## Porting 93847's unpaired skill functions (2r-8osc, 2026-12-22)

Sixteen game functions of 350 to 2,300 bytes (SKILLS_SrvDo*, SrvSt*) that nobody had solved came out of contrib/families/unpaired/likeness.txt. What it took:

- **The difference is nearly always a missing inlined body, not a register puzzle.** Put the real helper in (contrib/families/unpaired/helpers/) and
  registers, frame and block order fall into place. A block of 15 instructions the draft lacks is one helper; find it before permuting anything.
- **Retail has fewer asserts.** `D2_ASSERT(x); if (!x) return 0;` in 93847 is only the `if` here, a helper's `D2_ASSERT(pUnit)` often isn't there, and
  `NarrowCast<int>(n)` is a plain cast. Drop them one at a time and count the assert blocks at the end of the function.
- **The data tables grew by 0x38** from the state count on: 93847's +0x298 is +0x2D0 (states), missiles +0x1160, overlays +0x1268, MonStats +0xF98.
- **A callee with fewer parameters here** (0x140293A70 takes 4, 93847's took 5): believe the verified prototype and drop the argument.
- **A wrapper paired with its inner function**: a call whose parameter count disagrees with the verified prototype (2 against 3) means the 93847
  callee was a wrapper that is inlined here: 14048FE20 around 0x14032D070, 140490300 around 0x14032BC80, 1404327D0 around 0x1403612D0.
- **A dropped argument still takes part in register allocation.** Its value can't be known, but the choice shows: `-1` for the skill level of 0x14036AB50
  gives the original's registers where the level itself gives it one use too many. A frame 0x10 bigger than ours with nothing stored there means
  two more stack parameters (0x1403612D0 has ten, pass 0, 1; 0x140284210 has twelve).
- **Two forms of one lookup**: `if (!pPath) return nullptr; pTarget = pPath->pTarget;` and `pTarget = pPath ? pPath->pTarget : nullptr;` place `xor edi, edi`
  before or after the test. Try both (0x140425820, 0x140424100).
- **`if (!p || n <= 0) return 0;` against two separate returns** decides whether the second test jumps on `jg` or `jle` (0x140403930).
- **Signedness of a type or id field decides registers and switch form**: `int dwUnitType` in 0x14040E240, `unsigned int` for the unit id in 0x140425820.
- The sum's order is the call order: `nStat + GetToHit()` calls the stat first; as `nHit = stat; nHit += GetToHit();` it also keeps the register.



## Callees that keep no pointer, and other forms (2r-w3zu, 2026-12-22)

- **The original keeps values of a struct in memory without testing or reloading them after calls: put `__declspec(noalias)` on the callees'
  declarations** (label it non-original). LTCG had seen that none of them keeps its argument. Try the sets of callees, not only one: 0x141092340
  needed three of its callees at once, two changed nothing alone. `contrib/automut.py` with MSET=D tries the sets on any released source, and
  `__declspec(restrict)` on what returns a pointer.
- **A lookup that returns a counted pointer and a flag** (0x1405BBAA0, 0x14051CD50): the hidden return address is in rdx and `this` in rcx, so it is a
  member function returning a struct by value. Written that way with noalias, the null tests of the copies and of the destructor go away.
- **A state byte loaded with `movzx` and then compared with `cmp al, 4`** is an atomic load. `_ReadWriteBarrier(); const unsigned char n = nState;
  _ReadWriteBarrier(); return n == 4;` in an inline function gives it, with the shrink-wrapped register save ahead of it. `volatile`,
  `__iso_volatile_load8` and `std::atomic` make the pointer reload as well.
- **Locals in the wrong stack slots around a reference count**: `std::atomic<int> nRefs` with `nRefs-- == 1` and `++nRefs` instead of
  `_InterlockedExchangeAdd` (0x140E6F440).
- **A duplicated last block** (the compiler threaded a jump): a `bool bDirect` set in one branch and tested by a second `if`, not an else (0x1409C6D00).
- `Min(const T& a, const T& b)` by reference gives `cmovb` straight into the register of the next value; by value it goes through a copy.
- **A message class whose verified slot has another name than protobuf's virtual**: a plain struct with its vtable as an `extern void*` array, and
  constructors that store it (0x141092340).

## Register order and argument classes (2r-pty9, 2026-12-22)

- **Three parameters sit in the right registers but in the wrong order** (0x141299620: the value should get rdi before the name does): copy the
  parameter into a small class with an explicit constructor, `Value t(nValue);`, and use `t.n` in one branch and the parameter in the other. A plain
  local copy, a reference or `volatile` changed nothing.
- **A parameter whose address is taken in one branch only is reloaded from its home slot in the other**: take `const T n = param;` before the test
  and use `n` in the branch that takes no address (0x14129A080).
- **A field read twice with no call between** (`cmp [rcx+30],0` and then `mov rcx,[rcx+30]`): the first read plain, the second through a
  `volatile` pointer (0x14129A080).
- **When an argument is loaded through its pointer** in an inlined constructor depends on its class: a by-value argument with a user copy
  constructor (`struct Flags { int n; Flags(const Flags& o) : n(o.n) {} };`) moves the load. This alone settled the console-variable builders
  (0x14129EC40 and its siblings).
- **`std::atomic<T>` members made with placement new** give another store order than plain or initialised ones (0x14129FD70).
- **A vtable stored after or before the members**: the store order follows the source order in the constructor body; to store the final vtable before the
  member copies, put the store in the first member's initialiser, `tValue((pVtbl = g_..., tText))`.
- **An atomic load at the head of a try-add-reference loop**: `_ReadWriteBarrier();` just before `long n = p->nUses;` keeps the load after the
  copies of the pointers (0x141299620).
- **An argument that follows a by-value string built in place**: pass it as `const Flags&` and make the copy at the call,
  `F(pFirst, pSecond, tName, Flags(tValue).n)`. The value is then loaded after the string's own arguments (0x14129DC80).
- **A frame 16 bytes too small with a string argument in it**: the string class has its inline buffer (`long long aInline[3];`), used or not
  (0x14129DC80).
- **An `xorps` that zeroes a register just before the next load, where the original loads first**: read the sample as an atomic load,
  `const unsigned char n = *p; _ReadWriteBarrier(); return n;` (0x14129A010).
- **`[rdx+rbx]` against `[rbx+rdx]`, one byte off and nothing else**: the operand order hangs on things far away. A class copy or an inline
  accessor around an argument of another call turned it round in 0x1406C7910, where no change to the expression itself did.
- **contrib/vary.py**: a choice that ends in `}` needs a space before `}}`; for `||` inside a choice use `#define OR CAT(|,|)`.
- **Same instructions, same block order, other registers, one value more or less in memory: look at the small classes the source leaves out.**
  0x140675930 (2,786 bytes, an EnTT meta loader over RapidJSON) resisted a few hundred spellings of its loop until three facts were in:
  - RapidJSON's `begin()`/`end()` return its iterator class (`GenericMemberIterator`, one pointer, `operator!=` taking it by value), not raw
    pointers. With raw pointers our compiler spills the loop's end; with the class it keeps the end and spills the induction variable, as the
    image does, and the size is right at once.
  - The calls `data.set(instance, v)` go through a local lambda that captures by reference (`const auto set = [&](auto&& v) { ... }`). The local
    `data` then counts as reachable, so loads through it stay behind the stores to the other locals; without it ours hoists each load two stores up.
    By-value capture gives the right loads and the wrong stack slots.
  - When all but one jump's target agree and that jump lands on another block with the same instructions, change the order of the `case`s: it
    decides which of the equal tails the jump takes, and nothing else moves.
- **When MSVC pads a loop head to 16 bytes.** Take the loop's first whole instructions, five at most, that fit in 16 bytes, up to and including the
  first jump, call or return. If at least 8 bytes, and all of these, fit before the next 16-byte line, the loop is not padded; otherwise it is, except
  for some loops the compiler never pads, mainly the leftover loops after vectorised ones.
  No padded loop head in a verified function contradicts it. So a missing or extra pad says where the
  loop started or what its first instructions were, never that the source must differ in some other way.
- **Item setters in a row** load the item's type into a register or compare it in memory depending on the setter's inline shape: `inline bool
  IsPlayer(Unit* p) { if (!p) return false; return p->type == 0; }` for players, `if (!pItem) return 0; return pItem->x;` (not `?:`) for the class id
  and version (0x140191270, 0x1402E24B0, 0x1402359F0).
- **A zero argument as `xor ecx, ecx` or as `mov ecx, r13d` / `xor cl, cl`**: an int parameter copies a live zero register, an unsigned char one
  clears its own byte register. Look at other callers before choosing the caller's view (0x1402271F0 has the note to copy).

## Texts as unused arguments, walked pointers and shared pointers (2r-l11q, 2026-12-22)

Each of these finished at least one function that had only registers or a few moves left.

- **An unused argument that is a text is `""`, not `nullptr`.** A zero shares a register with other zeros and changes the
  set-up of the call; an empty text is a `lea` and leaves the rest alone (0x1407D3990).
- **A temporary bound to a const reference instead of a named local** moved the path's register in the same family. It only
  helped without `// iblis: std:c++17`, so try the two standards with each other lever, not once at the start.
- **Registers one step round (rbx/rdi/rsi shifted): wrap the walked value in a one-member struct**, `template <class T>
  struct Walk { T v; };`. In 0x1407D32F0 it took three at once (the element pointer, the old text in the string's destructor
  and the const result of the compare); each one alone made it worse. Try them in sets.
- **`shared_ptr::operator=`:** build the copy `t(o)`, then `pObject = t.pObject; Replace(pRefCount, t.pRefCount);` with a small
  static helper that takes the old count by reference. That keeps "store the object, then load the old count".
  Return a result as `R t; t.pObject = ...; t.pRefCount = ...; return t;` to keep the object pointer in its own register.
- **A list sort** (0x140111E20 and its three brothers) is `std::list::sort`: swap the links first and the sizes second, and
  pass the splice position as a one-member iterator struct.
- **Character sets:** `c == 'x' || c == 'y' || ...` gives `bt` with a mask; the same set as a `switch` gives a jump table.
  Put the search result in a variable that starts as null and leave the loop with `break` (0x14060D260).
- **`char* const pEnd = g_buffer + n; *pEnd = 0;`** ends a text in a fixed buffer without the range-check call that
  `g_buffer[n] = 0` brings in.
- **SSE under `fp:fast`:** the order of the saved xmm registers follows where the splats are made. `Float4(fRadius * fScale)`
  after the cell position gave the original's order, before it gave another.
- **All-ones ids:** write `0xFFFFFFFF` as `unsigned int`; as `-1` of type int the compiler shares it with other -1 values.

### The SetPanel family, and more small shapes (2026-12-22, chat 2r-m14k)

- **About 60 functions carry an inlined `SetPanel(nPanel, open/close/toggle, bNotify)`** (constants 0xAF64024C86022D1E, 0xAF63FE4C86022652 and
  0xAF640D4C86023FCF; strings "OpenPanel", "ClosePanel", "PanelManager"; a send through 0x1405E7EA0). The full body, with the side calls of every
  panel number, is in the matched 0x1401560B0 and 0x140C4B240: copy it and change the numbers. What to choose per function: whether the notice is sent
  through a helper of its own, and the panel's side call. A copy whose registers hang on what the protected 0x1400A03E0 leaves alone can't be matched yet.
- **Two free home slots, or a frame 0x10 bigger than ours, beside `mov [value],x; cmp [flag],0; jne; mov [flag],1`**: the game's own optional again,
  also in the middle of a long loop. The class from 0x140C3B7C0 made 0x140C3CE90 (1,255 bytes) equal in one step.
- **`xor ecx, ecx` against `xor cl, cl` for a byte argument that is 0 on one side**: `p ? p->b : (unsigned char)0` in the argument gives the first, an
  `if` with two returns the second.
- **`if (x & FLAG) return true; return false;`** and `return (x & FLAG) != 0;` give different code after inlining. Try both on a wrong `setne`.
- **A by-value parameter of an inline function that is read late in the original**: take it as `const int&`.
- **A value kept in r9 or r11 across a call to a function of the same file**: the original knew what the callee leaves alone. Put a
  `static __declspec(noinline)` copy of the solved callee in the unit.
- **A string whose constructor writes the size, the pointer, the capacity and then the zero byte through the pointer**:
  `{ nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[nSize] = 0; }`.
- **A branch that ours turns into `cmov`**: a volatile read or `_ReadWriteBarrier()` in one arm keeps it, but look for the optional above first.

## EnTT views from the published header, and factories (2r-m15k, 2026-12-22)

- **`basic_registry::view<Component...>(exclude<Exclude...>) const`** (type index calls, `imul` by 0x6666666666666667, zeroes for the empty view, a `cmovae` loop for the smallest
  pool) is one explicit instantiation of the header in Source/Include: specialise `entt::type_seq<T>` for each component with the function that returns its index, components
  `const`. The calls run from the last exclude to the first component. How many are components and how many are excluded can't be read off at once: try 1, 2, 3...
  (0x140843370, 0x1408F25C0, 0x1409192D0, 0x1408EFB90, 0x1408612A0, first compile).
- **The function object inside it as a function of its own** (tests eight or more pointer arguments, then the same tail): a struct with `View operator()(Storage<const C>*...) const`
  and the header's body (0x1408F03A0, 0x1408F0940, 0x1408E7090, 0x140843130). Its caller sets no rcx: a review of argument 0 is needed.
- **A make_shared factory whose object is value-initialised** (six `movups` of zero, then the members again): real classes with compiler-made vtables, the block's member as
  `tObject()` in its constructor, `__declspec(novtable)` on the count base. A lone `xor edx, edx` for one of many zero stores is a member of its own struct type
  cleared with `{}` (0x140BAC3D0, 0x140BAC300).
- **A hash map copy with rbx saved for nothing**: the node's pair is copied by its own copy constructor (0x141457E00).

## EnTT groups, std::sort helpers and shared-pointer blocks (2r-l17k, 2026-12-22)

- **Owning group handlers and sort** come from the published header: explicit instantiations of `basic_registry::group_handler<...>::maybe_valid_if<T>`,
  `discard_if` (0x140550670, 0x14054A620) and `basic_group::sort<T>` (0x1405277A0). Declare each `assure<T>` as a specialization with its marker, and
  specialize `basic_sparse_set::swap` as `__forceinline` with the library's own body.
- **std::sort's helpers** can be instantiated on their own: `template void std::_Med3_unchecked<It, std::_Ref_fn<Pred>>(...)` and the like
  (0x140571BF0, 0x14056F3A0, 0x1405719D0, 0x14056F570, 0x14056A520). The comparison decides the bytes: `a < b || (a == b && ...)` on two locals was the
  only one of eleven spellings that gave all of them. Where a caller keeps a helper's result in registers across the next calls, declare the helper `__declspec(noalias)`.
  Where registers rotate, make the predicate local to the unit (a lambda returned by a static function).
- **Constructor of a shared pointer's block** (0x14129EE20 and seven more): arguments that are small classes with a copy constructor of their own, passed by value
  into the inlined constructor, put the first stores ahead of the copy of `this`. Two byte members stored the other way round wanted placement new for each.
- **Weak-pointer lock loop** and more: see the section by the same chat above.

### Queued jobs: blz::function and what it keeps (2r-m2zg, 2026-12-22)

About 40 functions call 0x140089FD0 (the job queue's emplace) and all have one shape: build a callable, take the queue's
lock, copy the callable in, unlock, wake. What decided the matches (0x140BA2310 is a small complete example):

- **Captures** are a flat struct with a constructor, a move constructor and an out-of-line destructor. A `std::bind`
  keeps the function pointer first and its values as nested bases, last argument first.
- **The function object** has `unsigned long long aInline[4]`; the captured copy of a callback has four separate words
  instead. An array member makes a struct a /GS buffer, and that moves it up the frame.
- **Order of the frame slots.** Three handles, in the order to try them: (1) an array or a scalar for a local's `has_bits`
  or inline buffer (a local message or string above the captures is an array one); (2) bind the local as
  `const T& t = Make();`, which sorts it with the temporaries (0x140BA2310); (3) move a branch into a `__forceinline`
  helper that takes its arguments by value, so its temporaries become parameters.
- **A callback called at once** (the error path): `Call(callback, 1, Answer())` with `int nError` by value stores the
  number after the answer is built; `const int&` stores it before.
- **The owner is loaded before the base's vtable store**: the implementation's constructor delegates,
  `Impl(Obj&& t) : Impl(t.pOwner, t)`. The owner read again at the capture: the bind helper takes `Owner* const&`.
- **A message's zero stores stay in 8-byte pairs** when its fields are zeroed out of address order.
- **A store at the very end of the function** (`bSet = 0`) is the destructor of a by-value optional parameter.
- **`test qword [cap], 0x8000...`** is a string with `nCapacity : 63, bNotOwned : 1`.
- **A type-key lookup with no loop rotation**: `while (p) { if (n == p->nKey) return p->pService; p = p->pNext; }
  __assume(0);`. About 50 open functions between 0x140B85EC0 and 0x140BF16A0 have it inlined.

- 2026-12-22 (chat 2r-5fe7), more ways to move a register, a store or a stack slot; each line solved the functions named:
  - **Unused trailing parameters** (`long long nUnused1, ...`) take up home slots. When a local sits in the wrong home slot, or in one where the original keeps it
    in the frame, add one to three of them (0x1407E41E0, 0x1407E4270, 0x1403F2050). Dropping an unused parameter works the other way (0x140EF34E0).
  - **A parameter or member in a one-field struct** (`struct Arg { int v; }`) changes its register priority and when it is loaded: 0x140295040, 0x140AC5B80
    (parameter), 0x1408871C0 (member `Key tKey` in place of `int nKey`).
  - **`struct { T v; } t = {expr}; T& r = t.v;`** keeps `expr` apart: a separate `mov` and `add`, or an earlier load (0x1401DB770, 0x140E87C70, 0x1404B9C00).
  - **A small struct by value into an inline helper** delays the store of one member (0x140F556D0).
  - **The order of the two steps in a copy loop**, `++pDest, ++pFirst` against `++pFirst, ++pDest`, sets the order of the adds (0x1409E9210).
  - **A callee defined in the unit** as `static __declspec(noinline)` with its address marker gives link-time knowledge of its registers: values stay in r8, r10 or
    r11 across the call (0x141097510, 0x140155690).
  - **`*const_cast<const volatile int*>(&nCount)`** for a count the original reads twice (0x140F55DF0).
  - **A bare `cmp` with no use** is a branch whose two arms were merged: write both arms out, even when they are the same (0x1412A27E0).
  - **`>= 0` in place of `< 0`** with the arms swapped turned `cmovns` into the original's `cmovs` in a binary search (0x140767F40).
  - **The byte of an empty lambda** is copied: give the empty capture a `char` member (0x1405DC5B0).
  - contrib/automut.py is worth running on your own near miss, with every rewrite set and a long limit: it finished 11 of about 60 that were a few bytes off.

## The original keeps a temporary in its own frame, or pushes registers, where ours uses the home slots (2r-cl12, 2026-12-22)

- **An inlined helper with a small byte buffer that the compiler drops again.** Signs: the frame is 0x10 larger than ours and a temporary
  sits at `[rsp+20h]` although the homes of rcx/rdx are free; or the prologue is `mov [rsp+20h],rbx; push rbp; push rsi; ...` where ours
  saves rbx, rbp and rsi in their homes; or everything is equal but one register or two; and there is no stack cookie. MSVC decides about
  the cookie late: a function that inlined code with a `char[]` is laid out as if it needed one (parameters keep their home slots, locals go
  into the frame), and then the buffer and the cookie go away. Real code gets there through byte storage (an optional, a string or a
  callable with an inline `char aStorage[]`). If you cannot name that code, this stands in for it (label it non-original), called first in the
  function or inside another inlined helper:

  ```cpp
  __forceinline void DroppedBuffer_X(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }   // call as DroppedBuffer_X(3)
  ```

  It has to be an inlined function and the index has to be computed: `aBuffer[0] = 0` in a helper that does nothing else, and a buffer
  declared in the function itself, both do nothing or add code. Put into the best source of 860 released functions, unchanged otherwise, it
  made 0x14077D4B0, 0x1402EA050, 0x1412CBA00, 0x14108EDA0, 0x140FAE000 and 0x140640F30 EQUAL and brought about 40 others closer
  (0x1410A1940 was solved with it too). **Try it before you park anything for frame, home slots or register choice.** `contrib/dropped_buffer.py`
  does the test for a list of functions.
- **A temporary stored and read back, `mov [rsp+30h],rbp; mov rax,rbp; mov [rsi],rax`** (0x140FF7000): an 8-byte struct of two 32-bit (or
  four 16-bit) members, each set to 0 in the constructor, then assigned whole. A single pointer or `memset` folds to a direct store.
- **`push_back` of an element that may live in the array itself** (0x1410A2C10, 0x141087CD0, 0x14009FDE0): two constructions, not a chosen
  pointer: `if (nIndex < nCount) new (p) T(pData[nIndex]); else new (p) T(tValue);` with a `__forceinline` copy constructor, and
  `Reserve(nCapacity + 1)`, not `nCount + 1`. The compiler joins the two arms again and gets the original's registers.
- **A long function whose "not found" log comes before the body** (0x141086F90): the body returns early (`if (!pMessage->HasMember())
  return;`). With nested ifs the log goes to the end, as in 0x141087380. The place of the log tells which form the original has.
- **A stored function built from a closure** (0x141097660): the constructor takes the closure by value, so the closure lies first and the
  function last in the frame. `~Function` is `if (p) { p->Destroy(0); sub_000000014005EF70(this); }` with `alignas(8) char aStorage[0x28]`;
  pass it on as `Function&&`. Placement new must come from `<new>`: a hand-written one adds a null check.

### Write the class, not the vtable store (2r-9ydx, 2026-12-22)

About 220 near misses set a `g_` vtable by hand. Rewriting one as the real class took a few minutes and solved 15 of the first 40:

- **Constructor**: `struct Base { virtual void Slot0(); char a[..]; Base(args); }; struct X : Base { members; void Slot0() override; X(args); };`
  Declare only slot 0, marked with the address in the image's vtable; the judge compares the slots ours has. The vptr store then lands where the
  original has it, among the member stores (0x140C43260, 0x1401AFA50, 0x1406576B0, 0x1401E1FB0, 0x140CBA580, 0x140CCB8A0). Members set through
  the initializer list, strings as `pData(aBuffer), nSize(0), nCapacity(..) { pData[0] = 0; }`.
- **Destructor**: give each destroyed member its own type with a destructor, arrays too (`Ref aRefs[3]`), and leave the body empty. A
  hand-written loop over the array moves the vtable store (0x1407E53C0, 0x1407E5660).
- **A zero built in its own register for the last member** (`xor eax, eax; mov [rbx+180h], rax; mov byte [rbx+188h], al`) is a small packed
  aggregate value-initialized in the list, `t180()` (0x140CCB8A0).
- **A 24-byte tail as `movups` + `mov`** is one array cleared with `a()`, not two members (0x1401AFA50).
- **`movaps` loads where ours has `movups`**: read the 16-byte aligned member through a method, `const T& Get() const { return *this; }`
  on an `alignas(16)` type (0x1409095D0).
- **Order of three or four loads and stores in a small move constructor**: try every order by machine; the last member first was right in
  0x1413BB9F0.
- **`_ReadWriteBarrier();` after `pVtbl = ..; pExtra = nullptr;`** and the list head written through itself (`pHead->pNext = nullptr`) gave
  the context-node makers 0x140EF4680, 0x140EFBC10, 0x140778AE0 and 0x140778BF0, which differ only in kind and size.
- Exception deleting destructors 0x1412A57C0 and 0x1412C7330 need `eh:a` with an unwind state that starts at the vtable store; one `nop` is
  missing in every form tried.

## Growing arrays: operand order of the growth sum, and a few more levers (2r-cl16, 2026-12-22)

- **`lea rax, [half + cap]` instead of the usual `[cap + half]`** comes from where the capacity word was read. Through a pointer (`this`, a
  member) it is always `[cap + half]`; with a global array or a **local copy of the word** it is `[half + cap]` (149 against 15 functions, no
  exception). For an array behind a pointer copy the word first: `const RoomWord tRoom = reinterpret_cast<const RoomWord*>(this)[2];` with
  `struct RoomWord { U64 nCapacity : 63; U64 bNotOwned : 1; };`, and compute the growth from `tRoom.nCapacity`. Solved 0x140886B40, 0x14027CB10 and
  0x1409386A0, each the last two bytes. How the sum itself is written (order, casts, helpers, pointer arithmetic) never changes it.
  Still open: `[half + cap]` first and `[step + cap]` second with `mov rax, old; xor rax, new` (0x1412E32C0, 0x1412F8F60).
- **A JSON integer read into `eax`, stored after the next string is loaded** (`mov eax, [rax+10h]; .. lea r8, name; mov [rbx+8], eax`): return
  early, then a conditional: `if (t == MemberEnd(p)) return 0; return t->value.IsInt() ? t->value.nInt : 0;`. With one `&&` test the value goes to `ecx`
  and is stored at once (0x14027D570, 0x14027CB10).
- **`cmova` in a clamp of signed values** after a sign test: `Clamp` taking and returning `const int&` (0x14027CB10).
- **Two groups of three words cleared as `movups; mov [..], rax` with separate zeros**: two `memset(&member, 0, 24)` calls in the constructor of the
  *outer* type. Any constructor of the inner type merges them into one 48-byte clear (0x14027D570).
- **`new (p) T()` against `new (p) T`**: with parentheses a type without a constructor of its own is zeroed first and its member initializers
  store again; without them only the initializers run.
- **A pointer global assigned last** (`tFlags.Set(0); g = tFlags.pWords;`) keeps the pointer in `rax` while the object is set up, though the store itself is
  scheduled early (0x140160580).
- **A record copied out of a table by value** when only its tail is used (`Record aAll[1] = {*p}`): the compiler drops the unused loads; the leftover pattern is
  two `movups` from the middle of the record, a `movsd`, a `mov` and an `unpcklpd` (0x140160580).
- **Hash map iteration**: in `begin()` advance plain parameters (`for (++p; p < pLast; ++p)`) and copy them into the iterator afterwards; the same loop on the
  iterator's own members gives `lea rax, [rdi+8]; mov rdi, rax` (0x140663A80).
- **`operator new` on the game's allocator** in LTCG code: `void* p = GetAllocator()->Allocate(sizeof(T), 16); if (!p) return nullptr; return new (p) T(..)`, taking the
  constructor's argument by `const&` so that it is read after the null test (0x140663A80).


### What the link knew about a local's address, and zeros folded late (2r-m2zg, 2026-12-22)

- **A local that gets passed to functions, yet its fields stay in registers across other calls** (a message's `has_bits`
  written as a constant after a call, a member not read again): the link saw that none of the functions that get its
  address keeps it. Put `__declspec(noalias)` on *all* of them: the constructor, the destructor, `MergeFrom`, `Reserve`.
  One left out and nothing changes. This decided 0x140BA1FE0, 0x140BB4A90, 0x141072070 and 0x140BEC0B0.
- **A dead store that is there, or two zero stores that did not merge**: the compiler folded that value late. Write it so
  that only value numbering can fold it: `pVtbl - g_vtable` just after storing the table (0x141072070), or a comparison as a
  difference, `(size_t)a - (size_t)b == 0` (0x140BB4A90). `x - x` on one variable folds at once and does nothing.
- **A read that waits for an earlier store it cannot depend on** (`mov rax, [this]` after `mov [this+n], x`): index the
  store or the read by such a late zero, so the compiler doesn't yet know that the two are apart (0x141242BD0).
- **A pure virtual base's table loaded twice**, where ours keeps it in a register: two base classes, one for each signature
  of `blz::function`; the linker folded their tables into one (0x140BC7E40).
- **A frame that is 16 bytes too large**: pass the captures by value to the helper that wraps them in a function
  (0x140BEC0B0). **Overlapping slots the original keeps apart**: build them inside a helper that returns the function
  (0x140BEBD20).
- **Two times compared, registers swapped**: a comparison helper that takes the values by value (0x141242BD0).
- `test byte ptr [slot], 1` before `mov rcx, [slot]` in a callable's destructor: an `if (bit) return a; return b;` getter;
  the conditional operator loads the word first.

### A member as a struct of one, uses the compiler can't fold early, and real destructors (chat 2r-m19c, 2026-12-22)
- **Real member destructors instead of written-out release calls** (0x1407E4930): with the releases written as calls, `this` and the loop pointer
  swapped registers whatever else changed. As members with `~T()` (shared pointers, owned blocks, an array of six) and a destructor body that holds
  only its own code, it was equal at once. `mov ebx, 6; add rdi, 0x438; sub rdi, 0xB0; mov rcx, rdi; call` is the compiler's own array destructor.
- **A member taken as a struct of one member** (0x14027B740: `struct Key { int nValue; }` in place of `int nKey`): its copy is a struct copy, and
  the store then stays in front of the `lea`s and stores that follow it. Look here when a function differs only in `mov eax,[a]; mov [b],eax`
  sinking below the next `lea`. `contrib/automut.py` set H tries every member and pairs of them.
- **`{ nSize = 0; pData = aInline; nCapacity = ...; }` in the constructor's body, size first** (0x14027B740, 0x1408A90C0): the inline-buffer
  strings and vectors store the size first; an initializer list in member order moves the `lea` of the buffer.
- **A use without code on a pointer that was already read through**: the compiler knows it isn't null, so `if (p) { barrier }` goes away before
  registers are given out and changes nothing. `if ((int)(long long)p) { _ReadWriteBarrier(); }` lasts long enough (0x14107C990: rbx/rdi settled).
  `contrib/automut.py` set G. Never put such a use behind a `return`: the bytes may agree, but the compiler warns C4702 and the verifier rejects it.
- **Two move iterators taken by reference, the end made from the member read again** (`Assign(It(pItems), It(other.pData + other.nSize))`,
  0x1408A90C0) gives `lea rdi, [rbx + rbp]` with the start as the base; a value parameter or the local pointer gives `[r15 + rbx]`.
  For the siblings of the move-into-array family the null-pointer use on `tOther.pData` at the start of the body did it (0x1404CB870).
- **A 24-byte struct** is copied as `movups` and `movsd`; a 16-byte member and a double beside it give `movups` and `mov rax`.
- **ID3D11DeviceContext slot 34 (+0x110)** is OMSetRenderTargetsAndUnorderedAccessViews: -1 targets, two nulls, first, count, views, null (0x1409D6700).

- **Locals in the frame, not in the home area** (0x140479210): the compiler puts small address-taken locals into the caller's home slots first, so
  callee-saved registers then land in the frame. If the original has it the other way round (`lea r8, [rsp+0x20]` and saves at +0x60..+0x78), the
  locals are members of one struct that is too big for a slot (16 bytes and more), here a decoder's state and character with an unused pointer.
- **`movups` load and `movaps` store** (0x1407DC490): assign to the aligned member through a method, `T& Ref() { return *this; }` on an `alignas(16)`
  type, `pThis->tHead.Ref() = pOther->tHead;`. (The other way round, the load through `const T& Get() const`, gives `movaps` loads.)
- **An iterator's erase that writes back into the caller's own iterator** (0x141454520): the result temporary shares the iterator's slot only when the
  result pointer is written out in the declaration (`void Erase(It* pNext, It tWhere)` with an `iblis: differs` line).

## A loop that vanishes: operand order when everything else is right (2r-cl16, 2026-12-22)

The compiler goes round its optimizer until nothing changes, and each round can swap the two sides of a sum, an `and` or an `xor`. So which side ends up
first (`lea rax, [rcx+rdx]` or `[rdx+rcx]`, `mov rax, old; xor rax, new` or `mov rax, new; xor rax, old`) depends on how many rounds the *whole function*
took, and no way of writing the sum itself changes it. A small loop that is optimised away completely adds a round. The original has such loops from code we
cannot see (asserts compiled out, copies of zero elements). When only operand order or one register pair is left, put one in:

    // non-original: a loop that vanishes; it only changes how often the optimizer goes round, which decides the order of operands
    static __forceinline int VanishingLoop(int n) { int nSum = 0; for (int i = 0; i < n; ++i) nSum += i; return nSum; }
    ...
    if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;

Its place matters (inside the growth branch, before the call, ...), and so does the count (0, 1, 2), so try them all by machine: `contrib/vecgen/vanish.py` does.
It leaves no instruction behind. First solved with it: 0x1412E32C0 (3 bytes for two days, about 2,000 variants before) and 0x140BFE450 (11 bytes). Together with
the local copy of the capacity word (section above) it covers every operand order seen in the growing arrays so far.


## Two instances the linker folded, and a string a helper returns
- **Two destructor tails the original keeps apart where ours merges them**: the two objects have different types, whose helpers the linker folded into one address
  (two signatures of `blz::function`, both ending in 0x14005EF70). With one name for both, the compiler joins the tails; declare the second instance as an overload with the
  same marker and `// iblis: differs the instance for the other signature, folded with the first by the linker` (0x14107B0F0, 0x14107AF30).
- **A saved register that nothing uses, or the loop's base in the wrong one**: read the element through the container's own `operator[]` and a view (`tItems[i].View()`) and
  append with an inline member of the container, `Add(const View&)`, instead of indexing by hand (0x14107D0E0).
- **A flag for a conditional temporary that is set only after other temporaries are destroyed**: the temporary is what an inline helper returns by value (NRVO), and the
  others are the helper's own (0x14107CC60).
- **A frame 0x10 larger than its calls need, with nothing in the extra slots**: the callee has a fifth and sixth argument whose constants link-time code generation folded
  into it. Declare them and file them for build/ltcg_dropped_args.json (0x14107CC60 and 0x1410AED50).
- **`std::bind` with placeholders**: `tuple<Function, _1, _2, Owner*>` from last argument to first, each empty placeholder taking a slot of its own; pass the
  placeholders as references to constants, and take the functor by value in the `blz::function` constructor (0x14107C990).

## A reference to a parameter, literals, temporaries of one element, and more dropped arguments (chat 2r-cl12, 2026-12-22)
- **Read a parameter through a local reference when a whole function is one register off**: `Handle*& pResult = pOut;` and every use through
  `pResult` made the compiler keep the object a by-value parameter came in through its own register, and stopped it threading the null test
  of that object (0x141087560). `contrib/climb.py` tries it (`pref:`); start climb.py from the source with the dropped buffer when that is closer.
- **The answer a hit gives may be simpler than the hit**: a barrier or a noalias that climb.py finds often marks a wrong branch or a wrong
  order nearby. In 0x1407A6A90 it pointed at a failing test that returns 0 directly and does not reach the error report; with that fixed the
  barrier is not needed.
- **A frame 0x10 too small with one descriptor local on it**: give the descriptor the member nothing fills, not `alignas(16)` (0x1409CFC20).
- **A digit table is an array, `static const char aDigits[] = "0123..."`**, not `const char* p = "..."`: only then the second digit's load moves up.
  Copying the result parameter to a local settles the base and index registers after it (0x140746F30).
- **`xor ecx, ecx` or `xor cl, cl` for a version read through a pointer that may be null**: `!p ? (unsigned char)0 : p->nVersion` inside the argument, or an
  inline helper with two returns; which of the two depends on the order of the blocks (0x14013D160, 0x1401EA9C0, 0x1400DB790, 0x1400FE030).
- **Separate dword stores in a move constructor**: take and clear each member in turn in the body (`nCount = o.nCount; o.nCount = 0;`), not in
  the initialiser list, or the zeros are joined (0x140EE5E60).
- **Swap-and-pop on a pool**: an owned-pointer member with its own move constructor, and a vector copied by a `memcpy` copy constructor and
  assignment, with the dropped buffer in the function (0x140507750).
- **A temporary list of one message** is `ValueVector tList(&(const T&)T(*pMessage), 1)`: the copy and the iterator result share one slot (0x14106D6A0).
- **An array destructor that clears its pointer** does so inside the `if (!bBorrowed)`; `optional`'s assignment stores the value and
  then runs `if (!bHas) bHas = true;` (0x1410A1940).
- **A `char` array in the function itself blocks tail calls and tail merging**, one in an inline helper does not: put the dropped buffer in a helper.

Requests for build/ltcg_dropped_args.json (arguments counted from 0; every direct call site was decoded, and each callee writes the register before
it reads it). The sources kept in queue/attempted match as they stand once the entry is there:
- 0x00000001412C6610, argument 3 (r9): its two call sites, in 0x14134E3E0 and 0x14134E580, set rcx, rdx, r8 and two stack arguments, never r9. Solves both.
- 0x00000001402800F0, argument 0 (rcx): its one call site, in 0x140280340, sets rdx, r8 and r9, never rcx. Solves 0x140280340.
- 0x000000014145B990, argument 1 (rdx): its one call site, in 0x14145B540, sets rcx, r8 and r9, never rdx. Solves 0x14145B540.
- 0x0000000140925430, argument 1 (rdx): its two call sites, in 0x140922130 (a tail call) and 0x140922E30, set rcx and r8, never rdx.
- 0x00000001413AF990, argument 0 (rcx): its three call sites, in 0x1413AF370 (twice) and 0x1413AF630, set rdx, never rcx.
- 0x00000001410C4680, argument 0 (rcx): its two call sites, both in 0x1410C4530, set rdx, never rcx.
- 0x0000000140399640, argument 3 (r9): its one call site, in 0x140399820 (+0xCC), sets rcx, rdx, r8 and [rsp+0x20], never r9;
  the verified body (queue/matched/140399640) never reads its fourth parameter. Solves 0x140399820 (only `xor r9d,r9d` differs;
  source in queue/attempted) (2r-l39k).
- 0x00000001402A1700, argument 0 (rcx): its one call site, in 0x1402A18F0 (+0x18F), sets rdx, never rcx; the callee writes ecx at +0x31
  before reading it (the old pMemPool). Solves 0x1402A18F0 (bytes equal, source in queue/attempted) (2r-l38k).
- 0x00000001401E9AA0, argument 2 (r8): its four call sites (0x140218134, 0x14021971A, 0x14022B3CD, 0x14022B5E0) set rcx, rdx,
  r9b and the stack arguments, never r8. Leaves 0x1401E7110 one load and one scheduled store from equal (source in queue/attempted) (2r-l40k).
- 0x00000001400A6CF0, arguments 3, 4 and 5 (r9, [rsp+0x20], [rsp+0x28]): its four call sites (0x1400C1D4D, 0x1400C210F,
  0x1400C245F, 0x1400C4EDC) set rcx, rdx, r8 and [rsp+0x30] only; the verified body names them pUnused4, pUnused5, nUnused6.
  0x1400C2390 is then 8 bytes off, one store around that call that a compile without the three should place (2r-l40k).
- 0x00000001402A14E0 and 0x00000001402A1580, argument 0 (rcx): none of their call sites sets rcx (0x1402A14E0: five in 0x1402A1580, two
  in 0x1402A1700; 0x1402A1580: two in 0x1402A1700); the verified 0x1402A14E0 never reads it (the old pMemPool). Needed by 0x1402A1700 (2r-l38k).
- 0x00000001402810E0 (DRLGROOM_AllocPresetUnit), argument 0 (rcx): none of its 3 call sites (0x1402FA06E in 0x1402B2050, 0x1402FA62C in
  0x1402B2770, 0x1402FEF71 in 0x1402B6D20) sets rcx; its verified source never reads it. Solves 0x1402B2050 (bytes equal, source in queue/attempted) (2r-l38k).

### Exception state tables: what each entry says about the source (2r-9ydx, 2026-12-22)

About 55 open functions of the storage library (0x140A9F270 to 0x140B2C000) have `__CxxFrameHandler4` tables. They match with `// iblis: eh:sc` once the classes are right:

- **An unwind action that is `__std_terminate` (0x1414E2A90)** is a noexcept function inlined there, usually a destructor, around a call that may throw. Declare the callee `noexcept(false)` (also imports such as ReleaseSRWLockExclusive) and leave the destructor plain or `noexcept`. Where the whole state covers an array's destructor, put the noexcept destructor one class further in than the function you match (`Owner { Table tTable; ~Owner(); }`, `~Table() noexcept {}`): 0x140AAD6B0, 0x140AAB150.
- **The noexcept bit of the header (0x40)** on a function that frees or destroys: write `noexcept` on it. It also stops the last call from becoming a tail call and leaves the `nop` behind it (0x140AAB150).
- **A state whose action is a small funclet calling 0x1405462D0 with a size** is `new T(...)` with the class's own operators: `static void* operator new(size)` over the inlined allocator, with `if (!p) return nullptr; return p;` and not noexcept, and `static void operator delete(void*, size)` declared with that address (0x140AA8C30).
- **A second parameter or hidden result stored to its home slot at entry and never read** is something the unwinder needs: a returned class with a destructor does it (0x140AA8C30).
- **An empty destructor on a base class** (`~IFile() {}`) reserves a stack slot for `this` and moves every saved register up by 8, with no other trace (0x140AAF2F0).
- The first `ip` entry is the first call that may throw. A call before it cannot: declare it noexcept.
- 0x140AA2050 (handle to object, under the global lock) is matched; its callers read the result straight from the stack because they know its body, so put that body into the unit as a `static __declspec(noinline)` function.

For the owner of the judge, two gaps seen on the way: (1) when match.py removes a dropped argument's setup, or moves a static's initialiser inline, it does not move the offsets in `$ip2state$`, so 0x140A9FCA0 and 0x140AB1920 stay DIFF although their code is equal; (2) pgo.py takes the exception `nop` behind a call for loop padding when a forward jump lands right after it (0x140AB1920).

## Locals in the frame while the parameters' home slots stay empty: a dead buffer
- **Ours puts locals in the homes of rcx and rdx (`sub rsp, 20h`), the original keeps them in the frame (`sub rsp, 30h`) and leaves those homes empty**, everything else equal:
  the original had a local buffer that the optimizer dropped, and with a buffer in the function the compiler keeps the homes of pointer parameters free and puts the
  locals in the frame, though no stack cookie is left. `char aBuffer[16]; aBuffer[0] = 0;` at the top (labelled non-original) does the same (0x141098930; try it on every
  release that says "only stack placement").
- **A saved register in a home slot in the original, in the frame in ours, in a function with a stack cookie**: the compiler keeps a parameter's home free when a value
  loaded through the parameter reaches a call. Reading it into an iterator class that has a constructor (`Iterator(T** p) : pp(p) {}`; an aggregate `Iterator{ p }` does
  not do it) frees the home (0x14109B030). The same class, instead of a plain `T**`, also gives the loop its registers.
- **A reverse walk over two strings**: keep the end pointers and read `[-1]`; one of them in a one-member struct decides the registers (0x1410EB120).
- **`tMap = owner->tThird` as a reference before the loop** instead of a pointer to the owner puts node and value in one register (0x141098930).

## A permuter that sees progress when sizes differ (2r-pty9, 2026-12-22)

- `contrib/permute/` ranks sources by aligned instruction difference instead of by raw bytes, and takes steps that change nothing.
  Read its README. It rates all attempted functions in about half an hour (4 processors); the low scores are the ones worth another look.
- **Vector code: the order of the two broadcasts.** The position is loaded before the scale is broadcast: `const Float4 vPosition(Load3(...));`
  stands before `const Float4 vScale(fScale);` (0x140FA6C30 family).
- **`((u64)hi << 32 | lo) & mask | type` that the compiler folds**: write `n * 0x100000000ull` for the shift and read the masked value back
  from a one-member struct through a const reference before the last `|` (0x14106B8C0).
- **A check that never holds**: `void* pNone; if (p) pNone = nullptr; else pNone = (void*)p; if (pNone) _ReadWriteBarrier();` leaves no code, but
  the pointer counts as used once more, which can decide who gets the callee-saved register (0x140E91420, 0x1403BBB80, 0x140E7B260).
- **Old attempts can be equal already**: the matcher has learnt a lot since they were given back. A scratch match of every `best.cpp` found 20 of them.

## Null-checked getters: which form the retail code has (2r-8osc, 2026-12-22)

Small getters like `UNITS_GetClassId`, `UNITS_GetUnitId`, `UNITS_GetUnitType` are inlined everywhere, and how the
fallback constant is loaded tells which source form to write:

- **`mov reg, 0FFFFFFFFh` first, then the null test, then the load** (nothing jumps over the constant). `return pUnit
  ? pUnit->dwClassId : -1;` and `if (pUnit) return ...; return -1;` both load the constant in a branch of its own.
  Write the early return: `if (!pUnit) return -1; return pUnit->dwClassId;` (0x1403F6CB0).
- **The same, but our compile makes the constant from another one (`lea eax, [rbx-1]`) and the original has a plain
  `mov`.** Go through an unsigned local that keeps the constant: `unsigned int nId = -1; if (pUnit) nId =
  pUnit->id; return nId;` (0x14041BC80; ids and owner ids in 0x140409920, whose unit type keeps the early return).
- **Record flag helpers take the version and the id, not the game and the unit.** `MONSTERS_TestStatsFlag4(unsigned char
  nVersion, int nClassId)` against `(D2GameStrc*, D2UnitStrc*)` was the whole rsi/rdi swap of 0x1403D40F0. When two
  registers are swapped over a whole function, try the parameter list of the inlined helpers before the locals.
- `state == 3 || state == 19` as a comparison gives `sub eax, 3`; as a `switch` with both cases it gives the original's
  `add eax, -3` (0x1403D40F0).
- **An id getter that returns `unsigned int`.** `inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit) { if (!pUnit) return -1; return
  pUnit->id; }` also gives the plain `mov r9d, 0FFFFFFFFh` where the `int` one gives `lea r9d, [rax-1]` (0x140429270). Try it when the
  unsigned local changes the branches.
- **A room fetched for a call goes in a local first** when the original sets rcx last: `pRoom = UNITS_GetRoom(pUnit); f(pRoom, nX, nY)`
  against `f(UNITS_GetRoom(pUnit), nX, nY)`, which moves rax to rcx first (0x1403D40F0, 0x14044EF20, 0x140384070).
- **An operand that stays in a register across a call it does not survive by the ABI** (r8d after 0x14032BC10): define the callee in the
  unit as `static __declspec(noinline)`; without `static` the compiler still saves it (0x140340660).
- **Two early nulls before the zero register is set** in the skill lookup (0x140429AA0): return for a missing list, return for an empty
  list, then `pBest = nullptr` and a do/while. When the zero comes first, the loop is a plain `for` inside `if (pUnit->pSkills)`.
- **Squared distances** (0x140412160): fetch y, then x, then take the differences x first; compare as `radius < distance`.
- **A default put back into the parameter**: `if (!nSteps) nSteps = 1;` gives the original's `cmove eax, one`; `nSteps ? nSteps : 1`
  overwrites the register that holds the constant and shifts the register choice of the whole function (0x1403D2A50).
- **An argument register the original never sets may still hold a parameter.** In 0x1403D2A50 r8 is the function's own third parameter,
  passed on: check that before filing it as an argument the link dropped.
- **A stack structure with an array of 8 bytes or more brings a /GS cookie.** When the original has none, declare the unknown part as
  separate members (0x14046B330, 0x1403D2A50).
- **`test byte ptr [..], 80h`** for a bool-like flag helper: a signed char field with `(nFlags & 0x80) != 0` returned as int
  (0x14034B6C0); an unsigned char gives `cmp ..., 0` with `jge`.
- **The seed's two stores**: high half first in the source when the original shifts a copy in rcx after storing the low half (0x1403D2A50).
- **Player pets (0x140316DC0..0x140318A20)**: 0x1403179E0, 0x140317B90 and 0x140318A20 matched as written from the disassembly; their entry
  lookup, table accessor and structures are the ones to reuse for the rest of the file.
- **Freeing a member array**: when the original loads the pointer after 0x14075F1C0, the helper takes the slot by reference
  (`T* const& pSlot`), not the pointer (0x140317B90).
- **Bit mask tables**: `or byte ptr [..], 1` for state 0 and image-relative table reads need both tables defined in the unit with their
  markers (0x141578EC0, 0x141578E10), not declared extern; clearing takes the buffer pointer into a local first (0x1403C9270).
- **Experience limit** (0x140351AE0): `cmp ebp, [mem]; cmova ebp, [mem]` is a minimum taken by const reference
  (`tFirst > tSecond ? tSecond : tFirst`); `std::min` gives the compare the other way round.
- **An event callback's storage** (0x140351AE0) that is zeroed with `movdqu` from two registers: `_mm_set_epi64x(0, 0)` and
  `_mm_set_epi32(0, 0, 0, 0)` stores after the tag. The original spelling is unknown; other callers of 0x14037E0C0 should need the same.

## One member structs, unions and homes: shapes from 0x1400xxxx..0x1410xxxx (2r-cx7a, 2026-12-22, second)

Register choice:
- **A local in a one-member struct, or in a union with an integer, takes another register** than the plain local, often the
  original's: the struct for a key, pointer or flag used in several inlined copies (0x14094AAB0, 0x140E57510), the union for a value
  that should end in rax (0x1412B3F50).
- **A callee in the same unit, `static __declspec(noinline)` with its own marker before the caller**, keeps r8..r11 (0x14094AAB0; also
  with the stack cookie in the callee). Its verified source goes in as it is.
- **A second test of a value already known** (type tested, then tested again in an inlined helper) survives when a `_ReadWriteBarrier()`
  stands between them and the helper takes the value as a parameter (0x1403BC3D0).
- `volatile` on one read of a field keeps the parameter's register (0x140456760, 0x140F6AD30). The same on the read of a dword of a
  returned 16-byte value gives the round trip through the stack (0x14094AAB0).
- A reference taken before a loop gives a saved register that is never used (0x140AC1610).
- `T* pNew = nullptr; if (pMemory) pNew = new (pMemory) T;` makes the zero register before the test (0x1410C4800).
- Consecutive fields assigned as small group structs order the address registers (0x140589E40).

Order and layout:
- **An early `return pOut + 1`**: put `pNext = pOut + 1` in a local before the test when the original computes it before the store
  (0x14104E340). There the leaf test also reads one byte (`*(const unsigned char*)pNode & 1`), so the dword is loaded later.
- **Check where the far `je` goes before blaming layout**: in 0x14094AAB0 the first test skipped three assignments, not one.
- A Mersenne Twister refill (0x14009D450): both loops through one inlined mix with the state pointer in a local, a new index for the
  second loop, the last element written out as `(first ^ last) & 7FFFFFFFh`, then `^ last`, with barriers around the index reset.
- A barrier in one of two equal loops keeps their first compares apart; one at the end of a scalar loop stops unrolling
  (0x140E57510). `#pragma loop(no_vector)` only stops SSE (0x140255850).
- `struct { Function f; Layout l; }` orders stack locals (0x14032B170); `union alignas(16)` for scoped locals that share a slot
  (0x14011A790); text passed as { pointer, length } keeps registers out of the home slots (0x14078BA70).
- The loop keeps its own counter when the count is read through a reference behind a barrier (0x140EC4EB0).
- An 8-byte coordinate pair is one volatile read, split afterwards (0x1403B6660, C++17).

Calls:
- **An allocator call through r9** (`mov rcx,[rax]; mov r9,[rcx+8]; call r9`): take the function from the table into a local and call it
  (0x140488A30, 0x1412B3F50). C++17 loads the table through rax instead.
- An id counter: `nOld = _InterlockedExchangeAdd64(...); nId = nOld + 1`.
- Property setters 0x1407F8xxx..0x1407FA5xx: validate inlined, notify const, the callback's operator() computes its target first.
- An int compare helper narrowed to `unsigned char` gives the hoisted 1 (0x1404C4C00).

Not solved: `cmp rax, 0` (four bytes) where every source gives `test rax, rax` (0x1403BC3D0, 0x1403168C0). Reading the field again
behind a barrier gives `cmp qword ptr [rbx+70h], 0`, so the original looks like that compare with the register put back late.

## A parameter spilled at entry whose slot then holds something else (2r-c104, 2026-12-22)

`mov [rsp+8], rcx` (or rdx, r8, r9) in the prologue, the register still used from the register or never again, and later another object built at that
same home slot. Write the parameter as a union of what it is and what is put there, and build the later object in it:

    union Slot_X { Inner_X* pInner; int nId; };                     // label it non-original
    ... f(Slot_X tSlot, Result_X* pResult, Handle_X&& tHandle)
    { Inner_X* const pInner = tSlot.pInner; pInner->Add(pResult, new (&tSlot) Handle_X(Move(tHandle))); return pResult; }

- 0x140078870 and 0x140078A20 (a moved handle over the first argument), 0x140AA6470 (an unread second argument: the object found, then its value).
- **Uninitialised locals read from the spilled slot** (`movzx ebx, byte ptr [rsp+0x30]` on the paths that never set them, 0x140140CC0): a volatile read of the
  parameter shows that this is all that is missing (22 to 2 differences), but the verifier refuses volatile accesses in a target, so a plain form is still wanted.
- It also brings 0x140A9FC00 to its two dropped arguments. Look for it whenever a release note says "spills rcx/rdx at entry".

## States without an action in an unwind table

`python3 tools/match.py` stopping in `$stateUnwindMap$...+N` with all the code equal: the number of states is wrong. A handle whose scope has no call that may
throw (declare the callees `noexcept`, or take the handle after the last such call) gives states of type 0, and their number is **the number of ways out of
its scope minus one**; its own destructor's call gives the terminate state after them. So `if (!p) return n;` repeated before `return n;` adds a state each
and no code (label it non-original). A scoped or moved-from handle with one way out adds none. 0x140AA6470: three returns too many gave the original's
(none, none, none, terminate). A call the ip-to-state map puts in state -1 is made before the handle exists: compute the result first, then construct it.

## The walker's second pass

`contrib/permute/walk.py` with another `SEED` and 30 seconds a function still finds matches among functions 5 to 10 steps away, about one in eight there;
the ones at 1 or 2 are worn out. `contrib/permute/score_all.py` first: it also finds sources that became equal because the judge or the dropped-argument
table changed (ten that day), which nobody had submitted.

## A local object's members stay in registers across calls: define every callee that gets its address (2r-cx7a, 2026-12-22)

- **Signs**: the original keeps a local vector's data pointer in a register after stores through it and after calls that take the
  vector's address, stores a temporary's byte although nobody reads it, or knows that an array is still empty after a call; ours reloads.
  The link saw that none of the callees keeps the address. In one unit the compiler sees it too, but only when **all** functions that
  get the address, the destructor included, are defined there (`static __declspec(noinline)`, or a noinline member function, each with its marker
  and verified source). With one of them only declared nothing changes. 0x14131B2F0 (1,053 bytes) went from 73 to 29 on one score with this and lost all
  hand-held copies. `__restrict` on the pointer or the callee's result does not do it.
- `push_back(const T&)` of bytes: a pointer to the slot and two arms when the original has two stores; a chosen source pointer
  (`pFrom = nIndex < nSize ? pData + nIndex : &tValue`) when it has one store. Both occur in one function (0x14131B2F0).
- `mov [rsp+18h],rbx; push rbp; push rsi; ...` was the dropped byte buffer once more (0x1403836E0): see "The original keeps a temporary in
  its own frame". The buffer also corrected every register there.
- `if (c == '\\') c = '/'; *p = c;` and `*p = c == '\\' ? '/' : c;` give different registers in a lower-casing loop (0x1407E1230).
## Array new, sunk seed stores, homes and assert order (2r-8osc, 2026-12-22)

- **`new T[n]()` over the counted allocator** (0x140316FF0): `new (NewEntries(n)) T[n]()` with `<new>`, where `NewEntries` allocates
  `n * sizeof(T) + 8`, writes the count and clears members in a loop, and T has default member initialisers with
  `__declspec(noinline) T() = default;   // 0x...`. That gives the early `mul` / `cmovo`, the memset and the constructor loop.
- **Seed rolls whose high-half store sits in both branches of the limited roll**: the roll returns the whole 64-bit product
  (`unsigned long long`) and the limited roll returns `unsigned int`, with casts at the use (0x140489520, 0x14049ED80).
- **A coordinate pair passed by value and overwritten**: when the entry stores a parameter in its home slot and that slot later holds
  { x, y }, declare the parameter as the pair and fill it (0x140413660).
- **Which home slot a small temporary gets** follows the order in which the parameters die: taking `&pQuestData->tQuestDataEx` in a
  local first moved both the temporary and the saved registers to the original's slots (0x1403F2690).
- **An assert block that comes first after the return**, before those of earlier asserts: `if (p) { ...; return; } D2_ASSERT(false);`
  in the inlined helper instead of `D2_ASSERT(p);` (0x1403F2690).
- **`mov edx,2; cmp; je; mov edx,3; call`** where ours makes a setcc: call one of the two through a local pointer to the function
  (`void (*const pf)(...) = F;`), so the calls are only merged late (0x1403F2690). Don't use a volatile store: the verifier rejects
  hand-written volatile accesses and barriers in a target or its own inline helpers.
- **A fallback that keeps its branch** (`mov ebp,eax; test eax,eax; jne; mov ebp,r14d`): write it as
  `if (!pList || (n = Stat()) == 0) n = nDefault;`; `n ? n : nDefault` gives a cmov (0x1403F84B0).
- **A second `n & (n - 1)` test that survives**: the value is unsigned in the rounding helper, int outside it (0x140406590).
- **End pointer and loop counter have their registers swapped**: hold begin and end in one small struct (0x140316DC0).
- `pArg->pGame` in a local before the call changed the registers of a quest state test 40 instructions later (0x1403B3550).
- Not solved without a volatile read (rejected by the verifier): two fields passed as arguments with `mov rcx` between their loads (0x14046D890).
- **Empty strings with a longer buffer in place** (0x140495BA0, 0x1404959A0): write the capacity as `nCapacity : 63` and `bNotOwned : 1`
  and set them twice, first 0xF (the base string's), then N - 1. The dead first store is what reserves the home slot and moves
  `mov rcx, this` behind the terminator; one 64-bit store never gets there.
- **Assigning an array's new storage** (0x14047A450): `SetStorage(pNew, tOther.nSize)` as an inlined member with
  `pData`, `bNotOwned = 0`, `nCapacity` in that order loads the size before the pointer is stored.
- **Element copies in 8 and 4 bytes instead of one xmm** (0x14046C780): the element has its own copy constructor and the loop is
  placement new over a move iterator (the shape of 0x140172CA0).
- `QUESTS_EventCallback(&tArg)` reading the game back from the argument, instead of taking it as a parameter, put the stores of the
  argument before the first load (0x1402E9C40).
- An argument the link dropped still counts as a use of its value: pass null for it when two saved registers are swapped (0x1404288D0).
- **EASTL heaps** (0x1403C74E0): the game's heap sort is EASTL's `make_heap` / `sort_heap` (`parent = ((n - 2) >> 1) + 1`, children at
  `2 * i + 2`, `promote_heap` after the hole reaches the bottom), not the standard library's. A /GS cookie with a 16-byte temporary at
  [rsp] means the temporary lives in a character buffer: `alignas(8) char aTemp[sizeof(T)]; T& t = *new (aTemp) T(*last);`.
- **An argument evaluated after another one's call operands** (0x1404058E0): pass the parts to an inlined helper that makes the inner
  call, instead of nesting the calls.

## No barriers, no hand-written volatile: the empty loop does the same (2r-c104, 2026-12-22)

The verifier now refuses `_ReadWriteBarrier()` and hand-written volatile accesses in a target or its own inline helpers (the one exception is
`Source/Include/D2R/SkillLevel.h`, for the skill level cap), dead ones included (`if (VanishingLoop(1))
*reinterpret_cast<volatile char*>(3) = 0;`). Where that line worked, a plain empty loop at the same place works too: `for (int nOnce = 1; nOnce; --nOnce) {}`
(tried on 0x140FF5770, 0x140658600, 0x14064D7F0, 0x140CACDE0: the count and the form of the loop don't matter, only that there is one more loop).

- `contrib/vecgen/vanish.py` and `contrib/permute/walk.py` no longer make the refused forms (`LEVERS=1` brings them back for diagnosis).
- `contrib/permute/clean.py OUT.jsonl` takes them out of the kept sources (461 had one) and scores what is left; `IN=OUT.jsonl walk.py LIST OUT2` goes on from there.

## PopcornFX class registration, the callers of 0x14077BD00 (2r-l11q, 2026-12-22)

Each one allocates a 0x40 byte class record, names it, adds one 0xA0 to 0xD8 byte member after another and hands it to 0x14077BD00.
Seen so far in 0x140EEF820, 0x140EED650, 0x140EECC20, 0x140EEECE0, 0x140EEF140, 0x140F31DE0 and 0x140F081A0; about 40 are open.

- **The first member and the later ones use two constructors.** The class of the first is known (no null test on its category): a plain init list
  in member order, with the index as a small struct of its own. A later member reads the class from the one before it and assigns in the body:
  table, kind, value, name, settings, class, index, category. The kind is set in a nested inline `SetKind(kind, bList)` with an `if`/`else`; storing it
  directly changes the order of the block. Which of kind and value comes first differs between functions, try both.
- **The same table loaded twice**: every member type had its own table and the linker folded them. Give each member class an `extern` of its own
  (`g_..._Second`, same address in the marker); with one name the compiler keeps the address in a register (0x140EEF820, 23 lines off to 7).
- **A list's count and capacity** zeroed in one struct with its own constructor become one 8 byte store that reuses the loop counter's zero.
- **The class pointer and the zero have rbx and rdi swapped** (0x140F081A0): hold the class pointer in an aggregate, `Holder<ClassInfo*> tClass = { NewClassInfo() };`.
- **Settings joined with 0x14077DC50** need that function's verified body copied into the unit (its registers are used across the call), and the settings passed as a temporary.
- Compiling a few hundred variants as namespaces of one unit takes seconds instead of minutes, which is what found the constructor orders above.
- **The form the original seems to have had** (0x140F191C0, 0x140FC5540, 0x140F32190, 0x140F08780; start from this one): `// iblis: std:c++17` and the whole
  registration as **one fluent expression**, `AddFirst<T>(pClass, "Name", pObject + off)->Apply(settings)->Add<T>("Next", ...)->Apply(...);`. All temporaries then live
  to its end, which gives the stack slots and the row of destructors at the bottom.
  - Settings have natural constructors with plain zero assignments (no intrinsics) and are joined by
    `Settings With(const Settings& tOther) const { Settings tResult(*this); sub_14077DC50(&tResult, &tOther); return tResult; }`. The left operand comes out as
    scalar stores, the right one as SSE stores, which tells which is which.
  - A number's or a switch's settings derive from Settings, `alignas(16)`, with an array for the values (it brings the /GS cookie), the list of names after it, and
    the list's address passed to the base constructor. Joins: 0x140E837C0 for numbers, 0x140E83A40 for switches.
  - All members go through one init-list constructor with a plain `int nKind`; wrapping the kind in a struct changes the order of the first stores. The body-assigning
    second constructor above is only needed where this one fails.
  - When the registers of the first member are wrong, build the later members in a helper that takes its arguments by reference:
    `template <class T> T* Create(ClassInfo* const& pClass, const char* const& szName, void* const& pValue)`. That alone fixed 0x140F191C0 (109 lines off to 0),
    without `__assume`.
  - Leave `pObject = pfn ? p : 0` in the handler as it is: it folds away but decides the order of two stores.
- **Finding a register choice with asmclimb.py**: when it reaches 0 only with a barrier, read what the barrier kept alive and write a
  statement that uses it. In 0x140496160 a trailing `if (pLink->nSize) return;` keeps the pointer live over the destructors (rdi, not rbx).
- **Where /GS puts locals**: a local whose own members or base hold a char array goes above the others. An array inside
  `std::optional` or a union member doesn't count, so give such a type the array directly when the original has it next to the cookie
  (0x140496160).
- **Defaults set, then set again** (0x14049F710): `T t;` with default member initialisers, then plain assignments on every path, and an
  unsigned local for a -1 that must not share its register with a later 64-bit -1. `if (c) x = a; else x = false;` gives `xor cl, cl`.
- **EASTL merge_sort_buffer** (0x14047E780): the comparator is an empty struct passed by value, and the middle is taken again as
  `half - first`. The two callees' comparator was dropped by the link.
- **Out-parameters of a callee that LTCG knew** (0x1403C2BB0; 2r-8osc): the original gave an out-parameter the stack slot of an earlier packet. That needs
  the callee's body in the unit as `static __declspec(noinline)` (0x1403C25C0; plain `noinline` changed nothing). The same `static` made r8d and r9d
  survive the call to 0x14032BC10. Then: locals written directly in the function, in slot order, set on the fast path too, and passed by address. Copying them
  into other locals makes the compiler reuse a loaded value where the image loads it again.
- **Swapping the sizes of two arrays at the end of each branch** (0x1403C6BE0): written once after the branches, the compiler keeps `&pThis->nSize` in a register;
  written in each branch it is merged back into one tail and the register is gone.
- **A clear merged into one `mov qword [m], 0` with an immediate** next to clears that use the zero register: two int members, not one 8 byte member (0x1403C2BB0).

## Components added to an entity and filled from JSON: the callers of 0x140675930 (2r-n5kt, 2026-12-23)

About 30 functions do `registry.emplace<T>(entity)` and hand the component to 0x140675930 with a JSON object. Written with EnTT 3.6 itself they come out
equal; hand-written copies of that code never did. 32 are in, for example 0x1408288B0 (plain), 0x140896AB0 (default values), 0x14069DD10 (a list of strings),
0x140895930 (a switch), 0x140893D90 (nested objects).

**The unit**
- `#define _HAS_EXCEPTIONS 0`, `<vector>`, `#define ENTT_PAGE_SIZE 1024`, then `entt/entt.hpp`. `template <> class std::allocator<T>` on the game's allocator
  (0x14066C7B0) with `max_size() == 0xFFFFFFFF`. Specialisations declared with address markers stand for the parts that are functions of their own: `assure<T>`,
  `basic_vtable<T&>`, `meta_node<T>::resolve`, `basic_sparse_set::emplace` (0x1404CAC50).
- An **aggregate** is pushed as a temporary, anything else is made in place. `explicit T() = default;` makes a struct with default member values no aggregate (0x140893D90).
- The growth function: only declared, or with its body in the unit. With the body the compiler knows that it keeps no pointer to the temporary, which moves stores
  across the call (0x140895930, the last 6 instructions). `push_back(T&&)` can be specialised when the whole emplace_back is a call (0x1406A01E0, 0x140854FF0).
- A constructor that is a function of its own: specialise `std::_Normal_allocator_traits<allocator<T>>::construct<T>` as forceinline and call it there.
- An element that is copied, not moved, when the vector grows has a move constructor without noexcept (0x1406A07D0).

**/GS decides much of the frame**
- A struct over 8 bytes without any pointer that is cleared with `= {}` gets a cookie and goes to the top of the frame; with one pointer member it doesn't (0x140896AB0).
- `alignas(8)` on a char array changes where the cookie goes by 8 bytes; leave it out (0x14069DD10).
- A char array inside an unnamed struct doesn't make a guarded local: `struct { char aBuffer[16]; };` (0x14057D390's small string).

**RapidJSON**
- `FindMember` returns its iterator through a hidden pointer; wrap it once more (`JsonIterator(t.value.FindMember(p).pMember)`) as GenericObject does.
- `MemberEnd()` taken from the object wrapper or from the value loads count and pointer in the other order: try both, on each `if` by itself.
- `IsString()` as `(nFlags >> 10) & 1` gives `movzx ecx, word; shr cx, 0xa; test cl, 1`; `nFlags & 0x400` gives a `test` with an immediate.
- `const JsonObject tEntry(*pEntry)` with `pEntry = &list[i]` keeps the address in a register; `list[i]` written twice is worked out twice.
- A one-line helper that takes the object by value changed the registers of the whole loop around it (0x1408DEC30, 11 instructions). It isn't solved: 4 bytes are left.

**Strings and lists with a buffer of their own**
- `nCapacity : 63` and `bLocal : 1`, and the destructor reads the pointer into a local before it asks for the allocator:
  `char* const pOld = pData; sub_0000000140B3AC60()->Free(pOld);`. Reading it in the call loads it after the call.
- Reading a string through `c_str()` instead of the member moved a whole document and a path to each other's place in the frame (0x14057D390).
- `push_back(x)` of an element that may be in the list: `nIndex = &x - pData`, grow, then `nIndex < nSize ? pData[nIndex] : x` written inside the constructor call (0x14069DD10).
- `Full()` as an inline member of the list instead of the comparison written out moves constants out of a loop (0x14086CCA0).
- A local set in both branches (`pTo = aRoom; if (n > 16) { pTo = Allocate(n); pData = pTo; }`) keeps the pointer in a register; reading `pData` back afterwards loads it (0x1406A07D0).

**Loading files**
- A resource's state is set with a locked compare-exchange (0x1407BA2CD), so read it as `std::atomic<int>` with a relaxed load: `mov eax, [p]; cmp eax, 3`.
- An inline helper that takes its request **by value** lets the temporary die before the caller's assignment, and orders the stack slots like the image (0x140699B90).
- Passing `p->pData, p->nSize` as two arguments to an inline parse helper settles rax against rdx (0x1404D6450).
- `std::min(static_cast<unsigned int>(nCount), size)` with a 64-bit count gives `mov r15, r9` and `cmovb eax, [mem]` (0x140804790).

**Sorted maps** (0x1408DEC30, after 0x140940290): the node's link part is a base struct of 0x20 bytes, so the key starts at 0x20. The search keeps values in r8 across
0x1400A00B0, so that function's body stands in the unit, static and noinline.

**Not allowed, and what stops there**: 0x14051CD50, a lookup inlined in 0x14057D390, 0x1407C62F0, 0x1407C65D0, 0x1407D4CC0, 0x1408927D0 and 0x140596CD0, reads its state byte
atomically. Its recorded body has compiler barriers; a changed copy of it counts as a helper of your own, where they are refused. See 0x14057D390's notes.

## Item functions around the "has inventory" flag, and other small shapes (2r-n5kt, 2026-12-22)

- A getter that returns int for a flag gives `and eax, imm; je`; one that returns bool gives `test`.
- `if (pData && (flags & x)) return true; return false;` and `return pData && (flags & x);` differ (item flag getters).
- A seed getter and a roll helper with an `unsigned long long` product give the image's `imul r64` and its order (0x1402DF5E0).
- An `unsigned char` parameter of an inline function instead of an int adds the `movzx` at the call (0x1400A6CF0).
- A 64-bit local count that is returned as unsigned int swaps rsi and rdi (0x14013C310).
- The local declared first gets rdi (0x14032F660). Two min/max boxes that reuse the same two outer locals give the image's stack slots (0x14069BDD0).
- An item place that keeps a pointer member avoids the /GS cookie.
- A 64 byte matrix copied through a local struct of `__m128[4]` loads with movaps and stores with movups (0x14069BDD0).
- **An 0x28 or 0x30 byte object at the wrong end of a /GS frame** (0x1402DCA90, 0x14049C160; 2r-8osc): give the type its storage as `alignas(8) char aStorage[..]`,
  as the library's optional and function types do; inside a union the array doesn't count. An extra `{ }` round the object lets the other branch's local share its slot.
- **A temporary and the view it was made from in one slot** (0x1402DCA90): the callee that takes the temporary must be in the unit as `static __declspec(noinline)`.
- **A virtual call through a register whose argument is a flag** (`mov rcx,[rax]; cmp; setne dl; mov r8,[rcx+50h]; call r8`, 0x140481FD0): a local function pointer
  alone is folded away; it stays when the argument comes from an inline function with `if (g) return true; return false;`.
- **A range walked until the first difference, then both ends tested** (0x1403C4970): `std::mismatch(...) == std::make_pair(end1, end2)`.
- **`cdqe` where ours has `movsxd rcx, eax` in a quest flag's set** (0x14033BF00): the setter has its own `D2_ASSERT(pQuestFlags)`, folded away but still felt.
- **A static helper's stack slot, register or global that survives a call**: plain `noinline` tells the compiler nothing, `static` does (0x14032BC10, 0x1403C25C0).

## Stream searches with a kept table, and the block pool behind them (2r-iyeu, 2026-12-23)

The family: 0x140F9EE10, 0x140F9F240, 0x140F9E5B0, 0x140F9E9E0, 0x140F9FC40, 0x140FA00B0, 0x140FA0500 and 0x140F9F690 (one rank), 0x140FA1390, 0x140FA18D0,
0x140FA0900, 0x140FA0E40, 0x140FA24A0, 0x140FA29E0, 0x140FA2F20 and 0x140FA1E10 (a range of ranks), 0x140F39190 and 0x140F394A0 (the pool).

**The body of a callee in the unit**
- A callee's solved body as `static __declspec(noinline)` gives the caller its real register clobbers. How that body is written matters to the caller too: 0x140F394A0
  matches by itself in many ways, but its callers read `pContext->pTable` again after the call only when the body reads its first parameter through a reference
  (`Table* const& pTable = pThis;`). A lambda that takes the parameter by reference does that too, but breaks the body itself.
- A local whose address goes to callees shares its stack slot with others only when all of those callees are visible and don't let the pointer escape.
- A type id passed as a one-member struct instead of an int changes the callee's registers (0x140F394A0, 0x140F39190).

**Vanishing loops**: a helper that adds up 0..n-1 is worked out late, so it leaves no code but settles the order of things.
- A check on it (`if (VanishingLoop(2) != 1)` and a write that never runs) at two places at once solved 0x140F39190, where no single place did.
- `nIndex | VanishingLoop(1)` as an array index stops the compiler from moving the index's zero extension out of a loop; that one move had changed every register
  of 0x140F9F690 (38 lines to 4). In 0x140FA1E10 `(unsigned long long)n & 0xFFFFFFFF` did it (141 to 26); there the `|` gives a sign extension.
- `(nIndex | nZero) * nStride` turns `imul ecx, r10d` into `imul r10d, ecx`. Take `nZero` outside the loop: made inside it, a `nop` stays behind.

**Two writes that must stay apart**: `*pOut = x; return; } *pOut = 0;` on an int is merged into one store. `*(unsigned int*)pOut = 0` in one of them keeps both.

**Registers and order**
- A value held in a one-member struct and read through a `const unsigned int&` keeps its load where it is written instead of at the first use.
- A variable that holds the shared invalid index, as an index object and set again at the end of the block, gives the second load of the global (0x140F9EE10).
  With `operator!=` on plain numbers it took ecx, as an object eax.
- One spilled local (the end of a row) in a one-member struct with a reference has a lower priority for registers; the 8 byte and the int types want it plain.
- `return true;` at the end of each arm of a big forced-inline helper gives one save region for the late registers and one restore block.
- Copying a key's position through a local by value stores the third float first; `const volatile unsigned int*` on one read keeps a second load of a search's result.
- An index in a one-member struct, read from the size before the array changes, gives the order of a growing array's `Add`.
- An unused parameter that is assigned as a local puts that value in the parameter's home slot (0x140FA1390).
- A parameter read through a `const volatile T*` parameter takes r8 ahead of the copy of `this` (0x140AD3110, 0x140AD3210).
- A grown size worked out behind a `const unsigned int&` to the count keeps `lea ecx, [rdi+1]` and `lea edx, [rcx+8]` apart (0x140E68BA0).

**Values**
- `memset(&x, 0, 8)` gives `xor eax, eax; mov [x], rax`; two int members set to 0 side by side become one 8 byte store of the function's shared zero.
- A one-float struct copies with movss, a plain float through an int register. `Zero()` that returns a local by value gives the default of the int pair and triple.
- `mov al, 1` before a free and again after it: the result is set by the release helper on both ways.
- 0x140F39190 matches as C++14 only; with `std:c++17` it is 12 lines off.

## EnTT adds, container pieces and refused barriers (2r-cx7a, 2026-12-22, third)

- **`registry.emplace_or_replace<T>`, and a pool's `emplace` with default values, come from the header** (0x1404F2480, 0x1404F0670). A plain array component
  is `struct { int a[9]; }` and not `= {}`: EnTT pushes `T{}`, and with the initialiser the growth function changes too. The members of a
  component's constructor are written in the order the stores have (size, data, first character, capacity in 0x1404F0670).
- **Two functions called `emplace` in one unit confuse the judge** ("emplace is marked 0x1404CAC50 but the original uses ..."). Write the pool as a struct
  over `basic_sparse_set` with the vector and the `sigh` as members, and give its own function the marker (0x1405B1600).
- **The growth function's temporary**: declare it `__declspec(noalias)` when its body can't stand in the unit because a dropped argument is inside it; stores
  before the call then stay where they are (0x1405B1600, 0x140851660).
- **std::rotate on message slots** (0x140C19590): eight floats cleared by a loop give the /GS cookie and the `xmm` zeros. When two registers are swapped for the
  whole function, put one loop condition into an `int` local read by reference; asmclimb finds which.
- **`delete p; p = nullptr;` as one inline function that takes the pointer by reference** changes the registers of everything after it (0x1407AC050).
- **RapidJSON members**: `alignas(8) char aX[8]`, one for each FindMember result, gives the cookie, the slots and the zero immediates (0x14090B8E0, not solved).
- **`nHash &= nBuckets - 1; &pp[nHash]`** as two statements gives `and rax, rcx`; in one expression the operands are the other way round (0x1405A93F0).
- **bzip2 as published** matches with its callee `static __declspec(noinline)` (0x140B64310).
- **What replaces a refused volatile or barrier.** A member read once: `ReadOnce(x)`, a local and an empty loop (0x140456760, 0x1400DAF10). Half a struct read back from the
  stack: copy it as `struct Half { char a[8]; }` (0x14094AAB0). A value loaded into a register before a compare: `if (a - b == 0)` (0x140F6AD30).
- **Mix two near misses.** When a walk moved the difference somewhere else instead of removing it, try random subsets of the edits between its result and its start
  (`contrib/permute/inter.py VA BASE HIT OUT`): 0x1400DAF10 came out in the first 24, after hours of single edits.

## Temporaries, unrolling and single returns (2r-cx7a, 2026-12-22, fourth)

- **All spill slots 8 bytes further down or up**: look at the type of a temporary, not at the spilled variables. Four floats in a `struct { float a[4]; }` (4 byte
  alignment) leave the slots where a union with `__m128` (16 byte alignment) moves them by 8 (0x14104AE00). `__m128 v = { x, y, x, y }` and such a struct both
  give the `movss` / `shufps 0E1h, 0C6h, 27h, 39h` chain; `_mm_setr_ps` gives `unpcklps`.
- **A loop of four that the original doesn't unroll**: one empty loop in its body stops the compiler from unrolling it (0x14104AE00); tried on longer loops too.
- **A pointer and its counter kept side by side** (`shl rbp, 5` next to `cmp ebx, 4`): the array has two dimensions, `a[4][2]`, not `a[8]` with `i * 2`.
- **Nine comparisons in a row and one shared true and false exit**: one `return a && (m(0,0) || m(0,1) || ...)`. Written as `if (...) return true;` the saves are
  restored in the other order (0x140374A70).
- **An `else` that uses the start value of a variable** (`movzx edx, bl` from `mov ebx, 22h`): one variable holds the default for both uses (0x140122040).
- **emplace_or_replace whose emplace is a function of its own** (0x1404F2220): the body in an inline function that takes the pool by reference, called from the
  target with `Assure()` as its argument. Written in the target itself two registers were swapped.
- **Zeros written as immediates between other constants**: float members (`0.0f`), not ints (0x1405B11F0, not solved).
- **Pointer and stride pairs** (PopcornFX streams): a struct with a constructor for each pair makes the compiler load each parameter where it is first needed
  (0x140E53CA0, not solved).

## 2026-12-22, chat 2r-8osc: copies of destructor code, strings built in two steps, two UI callees

- **Several copies of the same destructor code in one function** (0x14034FC30): `return` in two places is merged into one copy at the end. The original's
  separate copies came from leaving the scope in different ways: the first by `break` out of the loop that holds the object (then `return false` after the
  loop), the second by `return bHit` inside, the last by `goto done` to a `return bHit` behind the loop. When only the arrangement of such copies differs,
  try every mix of return / break / goto for the exits before anything else.
- **`cmp type,2; je; test type; je; cmp type,1; jne`**: `if (type == 2) return false; switch (type) { case 0: case 1: return mode == 0; } return false;`
- **A Blizzard string that is value-initialised in place** (0x14047A600, `new (p) Entry()`): its constructor first sets the 16-byte capacity (0xF) and the
  bit, ends the text, then sets the real capacity. Written with a base class (pData, nSize, nCapacity:63, bNotOwned:1, aBuffer[16]) and `aMore[N - 16]`
  in the template, that leaves the original's extra `movups` of zeros over size and capacity; any shorter constructor drops it.
- **`(ticks - epoch) * 100` in a loop** becomes `ticks * 100 - epoch * 100`; the original (inlined at link time) keeps the subtraction. A loop that runs
  once around the product (`for (i < 1) n += ticks * 100;`) keeps it.
- **An empty comparator passed as `{}` under C++17** gives `xor r9d,r9d`; `Less()` reads a byte of the frame.
- **`mov dl,1; mov rcx,rax`** after a call: put the call's result in a local first, then pass the local.
- **eastl::optional assignment** (0x14048E280): `if (has) v = x; else { v = x; has = true; }` gives the store before `jne`, `if (!has) has = true;` a cmov.
- **0x1405FE710 and 0x1405FE7B0 are matched** (disable / enable a button). They leave r10 and r11 alone, and their callers keep values there: put both in
  the unit in namespaces as `static __declspec(noinline)` (0x14048E280 does). Released callers that keep a byte in r10b or r11b across them can be tried again.
- **Point helpers**: `Point r(*this); r.x += t.x; r.y += t.y; return r;` with member-wise copy and assignment under C++17 gives the interleaved loads
  (x, shift.x, shift.y, y) that plain int code never gives. A frame number assigned and stored in both arms of an if (`nFrame = a; cur = nFrame;`) gives the
  store before the next expression; stored once after a `?:` it comes one instruction later.

## 2026-12-22, chat 2r-8osc: element swaps, flags cleared in pairs, string constructors with two branches

- **A 12-byte element swapped field by field into the stack but copied back in blocks** (0x14035D400): a member-wise copy constructor with the default assignment.
- **Two flags cleared by one word store that later loads are not moved over** (0x1403E74E0): `bool ab[2]` cleared in a loop. The time test
  `cmp rcx,rax; jae` is `time + K < GetTime()` with GetTime `__forceinline`.
- **A lookup whose index is worked out before a byte is read** (0x1403C8900): the act lookup in an inline helper of its own with the index in a local, and
  the version byte in a const local before the next call, under C++17.
- **String constructors with an empty and a non-empty branch, each with its own reserve call** (0x14048EFC0): write both branches out, the length as
  `n = 0; if (*sz) n = strlen(sz);`. A choice between two colours goes through a pointer local.
- **Parameters fetched in a helper that returns its string by value** (0x14049FBA0, two registers short): one `||` expression keeps the per-branch tests;
  separate ifs merge them.
- **An early `return 0` instead of a nested if**, and an event array member with its own constructor plus `= {}` (0x140351370, two instructions short).

## From a Codex draft to a match (2r-c104, 2026-12-22)

Sixteen functions matched from Iblis-Codex bodies in one evening, most of them never attempted. What made the difference:

- **Keep Codex's helpers as they are**, asserts and shape included. `if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0;`
  with the assert in `PATH_GetXPosition` gives the original's second `xor` (the path pointer known to be null); `?:` or no assert doesn't (0x140112BC0).
  The nested `STATLIST_FindStatListByFlag` beat every flattened version (0x140351EA0).
- **A helper that has a call in ours and none in the original**: `__forceinline` it before anything else (0x14023C470, 0x1401BEE50).
- **Registers saved in home slots where ours pushes, in a function with a stack cookie**: put the verified body of the callee that gets those
  parameters in the unit (0x14024D610 with 0x14024D380). Match the callee first.
- **A global pointer loaded one store too early**: keep it in a small local struct in the inline helper (0x1400B66D0).
- **Two tables filled inside a loop** stay in the loop as one `int a[2][4]`; as two arrays they are hoisted out (0x14016C7E0, not finished).
- **`ecx` and `edx` swapped in a last `|=` / `&=` of a flags member**: take a pointer to the member first (0x1400CE410).
- **`cmovl ax, cx` where the original has `cmovl eax, ecx`**: name the limit and use an `if` instead of `?:` (0x1401BEE50).
- **Two 16-bit loads that ours reads as one 64-bit load**, or a value recomputed where ours shares it: an empty loop in the helper before (labelled;
  0x14038DCF0, 0x1403D5110).
- **Two constants stored as one 16-byte constant**: `_mm_storeu_si128` with `_mm_set_epi64x` (labelled; 0x1403122E0, not finished).
- For functions with a switch, a diff that stops at the first `$LN` label hides the rest: compare to the end of the section.
- **A helper's argument that the original compares as a full int** (`movsx edx, word [..]; cmp edx, r8d` where ours is `cmp word [..], dx`)
  came from a parameter by reference: `const int& nSkillId` in the inlined skill search (0x1402CA040).
- **`mov r9d, 0xffffffff` where ours is `lea r9d, [rax - 1]`** (rax known to be 0): the constant is unsigned, `0xFFFFFFFF` (same function;
  also `mov eax, 0xffffffff` against `mov eax, edi`, 0x1401D28B0, where the class index is unsigned as well).
- **A global read once before two calls and again only after a call between them**: the link knew the first callee leaves it alone. A
  local, set again after the other call, gives it (labelled non-original, 0x1401D28B0).
- **Six table look-ups that ours calls**: `__forceinline` on the data-table getter with its assert (0x1401BC8D0).
- **`mov esi, eax` beside `mov edx, eax`** (a byte count kept twice, compared as `cmp rsi, 0x20`): the caller has the byte, the inlined
  helper takes an `int` and compares it with `sizeof(value) * 8`; the bit test `lea edx, [rsi + 0xff]; bt` is
  `1 << (static_cast<unsigned long long>(nBits) - 1)` (0x14035A640). `nValue |= 0xFFFFFFFF << nBits` with a 64-bit count gives `mov rcx, rdi`.
- **A zero register shared by a 32-bit store and a loop's variable** (`xor ebp, ebp; lea edx, [rbp + 9]; mov [..], ebp`): the variable is
  64-bit (`unsigned long long nLayer = 0`), even where it is only used as a word later (same function).
- **Flags set before every `return pUnit`**: a `switch` whose cases each do `if (pUnit) pUnit->dwFlags |= ..; break;` and one `return pUnit;` at
  the end, not a shared `if` after it (that shares the code) and not a `return` per case (that moves the pushes) (0x14032CA00).
- **A pointer getter with `je; add rdx, 4; jmp; mov rdx, 0`** and no `lea`/`cmov`: `if (T* p = ..) return &p->x; else return nullptr;` with the `else`
  written out (0x1402DF840). Its seed roll stores the low word first.
- **A packet and its copy in one home slot**: build it in a scope or helper of its own, copy it out, and let the send helper take it by value (0x14031C300).

- **Values kept across a loop in the caller's slots of the 9th and 10th argument** (`mov [rsp+0xf8], r11d` where nothing reads those arguments): the function has
  these parameters, and something read them before the first test. `int nSource = (szFile != nullptr) + (nLine != 0); nSource = 0;` as the first statement
  (labelled) frees their slots. The types count: only `const char*, int` (or another 8 byte and 4 byte pair) gave the original's order (0x1403612D0).
- **`mov rax, [r10+r13*8]` where ours walks a pointer** (`add r12, 8` beside the counter): copy the counter first in the loop, `const unsigned int nIndex = i;`, and
  index with the copy. An index compared with `!=`, or a 64-bit one, stops the walk as well but changes the compare (same function).
- **`xorps; movups [rsp+0x30]` where ours is `movdqa`, and 16 unused bytes behind it**: the struct is 32 bytes and the store of its second half was dropped. The
  room's coordinates have the tile rectangle after the subtile one (`D2DrlgCoordsStrc`, 0x20).
- **Coordinates read as 32-bit values where ours reads 64 bits and shifts**: write the helper's `D2_ASSERT(pCoords)` even though it folds away. It does what the
  empty loop does and leaves no `nop` behind, so try the helper's own asserts before the loop (0x1403612D0).
- **A position whose reads aren't repeated after a store through it**: a 16 byte struct passed by value (the caller hands over a copy's address).
- **A test's second half duplicated in both arms** (town check, then the range check): `if (a && b) { continue; }` instead of `if (!a || !b) { ... }`.
- **The same local read again after a helper took it**: read the position's members into locals *after* the helper call, not before (42 differences to 27).
- **The skill level cap, `cmp r,[max]; jl; mov r,[max]`** (table at +0x14E0; 0x1500 in build 95032): the body of 0x14024B450, inlined into about 100 open functions. The game's
  source is plainly `Min(Max(nLevel, 0), GetMaxLevel())`; the retail build's profile said the limit is never reached, so it kept a jump and read the limit again.
  On its own this compiler makes a cmov of about 60 ways to write it. **Include `Source/Include/D2R/SkillLevel.h` and call
  `SKILLS_CapSkillLevel(nLevel, pDataTables)`** (your data tables struct needs `pLimit_1500` at 0x14E0, the verified tree's name for it): it does the second read as volatile, which the
  owner allowed on 2026-12-22 for this check only. Never write the volatile yourself, and don't use the header for another limit. With it 0x1403FD4D0 and
  0x1403FD7C0, both stuck there, came out equal. `if (!pUnit || !pSkill) return 0;` first is the shape that worked in the caller's helper.
- **Two saved registers swapped, one of them the unit parameter** (rbx/rdi, rsi/rdi), everything else equal: take the parameter as a one-member struct
  (`struct UnitArg { D2UnitStrc* p; };`, labelled non-original; it comes in the same register), and if that isn't enough hold the level or the skill in one as well.
  This settled 0x14048AD80 and 0x140366EF0. A local copy of the parameter in such a struct did nothing.
- **A skill id read before the skill list is tested**: `const short nSkillId = ...;` as a local in the caller, not as the helper's argument (0x14048A1B0).
- **A level read into a register that is tested after the table look-up**: use the whole `SKILLS_GetSkillLevel` helper even where its bonus part folds away (0x140362940).
- **Arguments a callee never reads, set in ours and not in the original**: check them, list them in `build/ltcg_dropped_args.json`, and pass `nullptr` or 0 (with a
  comment). Passing the real values keeps them alive and turns the saved registers round (0x14024BF80, 0x14024C1C0 with 0x14024BE40).
- **A value held in r8 across a call** (0x1402D3300): the callee's verified body in the unit as `static __declspec(noinline)`.
- **Two calls ours merges into one** (the item's stat or the unit's): put the choice in an inline helper with two `return`s (0x14024BF80).
- **Constants 1 and 100 kept in registers and compared with `cmovl`**: `Max(a, b)` and `Min(a, b)` as templates taking and returning `const T&` (0x14037C380).
- **`and [mem]; or [mem]` where the original changes a flags word in a register**: an empty loop in the branch that sets the flag (0x140414830).
- **Reducing what a random search found**: take its changes back one group at a time (difflib opcodes) until only the needed ones are left. Of 17 changes in
  0x140414830 two were needed: the empty loop and the order of two declarations.
- **Adding a unique modifier** (0x140413930): the count is declared in the `for`, the pointer before it; the getter tests the data pointer in an `if`.

## 2026-12-22, chat 2r-8osc: temporaries bound to a reference, and what 0x1405FE710 / 0x1405FE7B0 opened

- **Stack slots in another order than ours** (0x140C62290, solved): an object returned by value and bound to a reference (`T&& t = f();` or
  `const T& t = f();`) gets a temporary's slot, above the named locals; `T t = f();` and `T t(args)` get a named one, below. When only `[rbp-x]` offsets of whole
  objects are swapped, try this before anything else. The reverse holds for a raw buffer: a class with an empty constructor instead of a char array (0x140486530).
- **`mov rax,[obj+n]; mov rcx,[rax]` for `*obj->pp` as the first argument**: declare the callee as a member function (`(*obj->pp)->f(x)`); the plain function loads both into rcx.
- **A callback class whose storage array is a direct member** is placed with the buffers (high); inside a union it is not.
- **Both bodies of the button functions in the unit** solved 0x14061C080, 0x140C71870, 0x140CD19E0, 0x140CC0920 and 0x140C62290 at once or nearly. Copy the namespaces from
  0x140CD19E0's candidate.cpp (search for `Known_1405FE710`). About 40 more callers are untried.
- **A flag stored after two branches** (0x140C71870): store it in each branch; as a function's result it is stored after the next test is read.

## PopcornFX arrays: the push that works `n + 1` out twice (lane 11)

- **Sign:** `cmp esi,[cap]; jb; lea ecx,[rsi+1]; test ecx,ecx; jne; lea edx,[rcx+8]; jmp; mov eax,ecx; lea edx,[rcx+8]; shr eax,1; add edx,eax; cmp edx,ecx; jb`
  and later a second `lea eax,[rsi+1]` for the size, with a call to a grow function (0x1407A5400 for 16-byte elements) between them. Ours moves one
  `lea` up in front of the first compare.
- **The original's form:** the new room comes from a small function, and the overflow check follows the call instead of sitting in its second branch:

      static unsigned int Grown(unsigned int n) { if (n == 0) return n + 8; return n + 8 + (n >> 1); }
      ...
      unsigned int nNeeded = nIndex + 1;
      unsigned int nNew = Grown(nNeeded);
      if (nNew < nNeeded) return -1;
      if (!sub_00000001407A5400(this, nNew)) return -1;
      ...
      nSize = nIndex + 1;

  The check for the first branch folds away late, and until then it keeps the compiler from sharing `n + 1`. No steering is needed
  (0x140ED5520, 5.4 KB, equal on the first compile; the loop inside an inlined 0x140E82FB0 too).
- **Settings of three and four numbers** (0x140E83BE0, 0x140ED8F80 construct them): `struct { Range { T tMin; T tMax; } tRange; T tStart; Entries tEntries; }`.
  The join 0x140E82CD0 is a free operator that returns by value, `operator<<(const Vec3Settings&, const Settings&)` (result, left, right in rcx, rdx, r8),
  and its body must be in the unit, or every temporary gets a stack slot of its own. A handler's copy constructor clears both fields before it sets them.
- **An infinite start value** stored as four `mov dword` from eax is `_mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000)))` inlined, the twin of 0x140E57290.
- **`movdqu` where ours has `movdqa`** on the settings' cleared handlers: leave out `alignas(16)` on every settings struct. Some functions need it, some don't.

## PopcornFX named tables, their registries and the reload functions (2r-n5kt, 2026-12-23)

- **Counted objects** (0x140EB9A20): `__declspec(novtable)` structs, the table pointer stored by a small base struct in between. A count set with a
  relaxed `std::atomic<int>` store, then a plain `n0C = 0`, keeps the two dword stores apart.
- **A register that is saved and never used** comes from a local copy the compiler takes out late. In a destructor write
  `if (pShared) pShared->Release();` without a local. In a lock guard it's the other way round: `EnterCriticalSection(pSection)` through the member,
  not through the constructor's parameter, gives that spare register its place in front of the others (0x140EB8F60).
- **Bucket lookup** with `mov ecx,[n]; dec ecx; mov r10d,eax; mov rax,[buckets]; and rcx,r10`: the hash is kept as `const unsigned long long`, compared
  as `(unsigned int)nHash`. With `unsigned int` ours loads the buckets first. A second test of the node after the loop: `while (p && !(…)) p = p->pPrevious; return p;`.
- **Text checks of a node** go through a local (`const Text* p = tText.pShared; if (p) return p->Length(); return 0;`), and `HashOf(Data(), Length())`
  as an inline helper asks for the length first.
- **Registry constructors** (0x140EB7D00, 0x140EFE370, 0x141008BC0): define every callee that gets the temporary's address in the unit, and define the two
  memory hooks `static` together with their recorded setter 0x140775150, so that the hook's load moves above the stores.
- **Name lookups** 0x14077FB70, 0EA0, 0FB0, 10A0, 14D0: 0x14077FC80's unit is the template.
- **An out-pointer declaration** (`T* f(T* pOut, …)` with a named local) in place of a return by value frees or keeps home slots (0x140893820).
- **A virtual call's load form** can depend on the language version: try `// iblis: std:c++17`. `push_back` instantiated by itself:
  `template void std::vector<T>::push_back(T&&);` (0x140854FF0).

## Flags in home slots, held vectors and inlined out-parameters (2r-cx7a, 2026-12-22, fifth)

- **A small by-value struct whose slot the image reuses for a saved register** (`mov [rsp+0x20], rbp` where ours pushes, in a function with a stack
  cookie): give the struct a constructor. `struct BindFlags { bool bLocal; bool bReuse; BindFlags(bool, bool) ... };` turned five pushes into the
  image's home-slot saves (0x1407AADE0). A plain struct, an `unsigned short` or a copy in a local did not.
- **SSE code equal but for the order of the instructions**: pass each loaded vector through a one-member struct before using it
  (`Simd t; t.v = v; const Simd& r = t; return r.v;`). Holding the three loads made 0x140740480 equal. First load everything the image loads early
  into locals, then transform. A zero loaded from memory instead of `xorps` is a constant global.
- **`__m128` members give aligned stores to the frame but `movups` into a pool**; four floats with `alignas(16)` give `movaps` in both (0x14069A8C0, still open).
- **A store the image has after a later load**: `__restrict` on the out-parameter lets the compiler move it (0x140ADCE80).
- **FMOD's getters** (0x140CFBC90): `validate(handle, &object)`, then on an error zero every out-parameter and return it, else `return object->getX(...)`
  with the member inlined. Written in one function, the result ends up in eax instead of ecx. In the validate helper read the generation first, as
  `(unsigned short)nId` of a local copy of the handle, then the index, then the player.
- **A search with a lambda over a hash map** (0x1412E7D20): iterators by value, the predicate an object holding a *reference* to the captured value, also by
  value, and `__forceinline` copy constructors and destructors on every level of the copied pair.
- **`Find(unit, id)->field` where a missing entry reads address 0x28**: the first two exits of the image's lookup are separate `return 0;` statements (no
  data; wrong state), and the list walk is an inline helper of its own, called for each list (0x14041A510).
- **`std::min(a, b)` order**: `mov eax,a; cmp b,a; cmovb eax,b` is `std::min(a, b)` with the member first (0x140ADCE80).
- **A point-in-rectangle test that extracts y twice**: the rectangle is copied once (`const Rect b = a;`) before the inlined Contains (0x14063CF50).
- **EnTT `each` for a component with no members** (0x140897B70): 0x14054DE70's unit with the component argument gone, and the registry's own `emplace`.
- **A constructor skipped when the allocation fails**: an inline placement `operator new(size_t, const Tag&) noexcept` around `GetAllocator()->Allocate`; a
  named local for its result moves the vtable store (0x140BBE410, one swap left).
- Open, one line each: the guard byte's `add cl,4; sub cl,4` (0x140115DC0, 0x1414DF870); loops the image does not unroll and ours does (0x14103BB20); one SIB
  byte after a copied string (0x1408DDD60).

## EnTT adds down to the last store, callee bodies in the unit, dropped stack arguments (2r-iyeu, 2026-12-23)

- **`get_or_emplace` / `emplace` for one component** (0x1404EDAF0, 0x1407BB360, 0x14069B910, 0x1404E84A0, 0x1404E8380, 0x140696F90): write the storage as
  `struct Storage : entt::basic_sparse_set<entt::entity> { std::vector<C> tInstances; entt::sigh<…> tConstruction; C& Emplace(…) }` and return
  `tInstances[index(nEntity)]`; the checker can't name an instantiation with a `decltype(auto)` result. The vector gets a `std::allocator<C>`
  specialisation on 0x14066C7B0 and a declared `_Emplace_reallocate` (or a declared `push_back` where the image calls one).
- **Zeroing a component's fields says what they are.** `xor eax,eax` and a store from eax next to `rbx` stores from another zero: `bool a[4] = {};` (an
  array cleared as a block) or four `bool` members with `= false` in a row (merged later); a plain `int = 0` takes the zero that is already in a register.
  Two of these choices were worth 36 of the last 43 points of 0x140696F90.
- **A rotation made in a member initialiser**: `Quaternion q = FromAxisAngle({0,1,0}, a);` with the helper returning `{ v.x*s, v.y*s, v.z*s, cosf(h) }`
  keeps the multiplied values in registers across the `cosf` call; a constructor that stores x, y, z first does not (0x140696F90).
- **One store out of place in a value-initialised component**: move the fields between in-class initialisers and the constructor's body. For 0x140594B20 the
  first hash has its initialiser in the class, everything else is set in the body of a member struct's constructor, and the outer struct's constructor
  is `= default` so that the block is still cleared first.
- **16-byte aligned constants copied with `movaps`** (0x1404E8380): name them (`static constexpr Vec4 kMin = {…}`, `alignas(16)`, four floats) and copy them
  into the members. Literals in every member load each constant again, `__m128` members store with `movups`.
- **A small callee's solved body in the unit** changes its caller, because the compiler then knows which registers the callee leaves alone:
  0x141057490's body makes the later calls load both stack arguments before storing either (0x14103A7D0, 0x14103BD00, 0x14103B970), and 0x14050ED80's
  body puts `mov rdx, rax` before the branch (0x14054EB00). Try it whenever only the register or place of a value next to a call is off.
- **A copy that nothing destroys and whose address is the callee's result** (0x14054EB00): a union with an empty constructor as the room, and
  `push_back(std::move(*Copy(&tRoom.tValue, &t)))`.
- **An array of structs as filler inside a component** brings a stack cookie the image does not have: write the fields one by one.
- **Four floats into a member**: plain `a[0] = fX; …` in the constructor rather than an `__m128` local (0x14104B030).
- **A dropped stack argument** (0x1410031A0): fit the call without the argument, with a plain constant for it in the final source. Structs of one member for the
  pointer and for the flags gave the register order.
- **Reference-counted block converters** (0x14103B970, also 0x14103AD90, 0x14103A7D0): a factory with an early `if (!p) return nullptr;`, a `Ref` whose Release copies the
  pointer to a `Block* const` first, a result returned by value, and the size as a product over `aSize[2 - i]`.

## Scopes, keys by value and threaded jumps (2r-8osc, 2026-12-22)

- **Two temporaries in one stack slot across an `if`/`else`**: `p ? Loc("A", 1) : Loc("B", 1)` with a key struct made in each arm gives each arm its own slot. Pass the
  key **by value** through a second inline function (`Loc(StringView tKey) { return Get(&tKey); }`): both arms then share the slot, and the `lea rcx` of the merged call
  moves up before the test (0x140C4DE00).
- **A temporary and a later local in one slot**: the rest of the function belongs in an `else { … }` (or its own block). After a plain `return;` the locals
  are in the same scope and the frame grows (0x140C37830).
- **Locals in the wrong stack order**: bind the one that belongs higher to a temporary, `T&& t = T();`. Give the struct an own empty constructor, or `T()` also clears its padding (0x140C37830).
- **`xor sil, sil` missing before a later `test sil, sil`** (our jump was threaded past the test): write the second arm as `if (bFlag && …)` after the first instead of `else if` (0x140487F60).
- **`mov ebx, 0-register` before the null test, then the load**: `if (!p) return 0; return p->n;` in a helper. `p ? p->n : 0` makes a jump, and `int n = 0; if (p) n = …` can swap two saved registers (0x140C4DE00).
- **`mov r8, len` before `cmp len, 2`** in an inlined compare with a literal: the literal's length goes through an int and a reference (`ToInt`, 0x140C69BF0).
- **`cmovne` on the other register of a pair**: `T* pNext = a; if (flag) pNext = b;` instead of `flag ? b : a` (0x140CC5590).
- **A static whose constructor call sets no `rcx`**: an inline constructor that calls a static member function (the link dropped `this`); its atexit destructor can be copied from the verified one (0x140CC72C0).
- **A bit set in a buffer, `movsxd` then a 64-bit add**: `const long long nBit = (long long)(nQuest * 16) + nState;` with the buffer's pointer in a local first (0x140C7F090).

## Register rank, stores before loads, reads kept over calls (2r-8osc, 2026-12-22, second batch)

- **Which variable gets rbx first**: a local that is the only member of a small struct and is used through a reference (`struct Hash { unsigned long long n; }; Hash t; …& n = t.n;`)
  is ranked before the parameters, in order of its first assignment. Message hashes in rbx/rdi with `this` in rbp were exactly that (0x140651CA0).
- **A load that ours moves up before stores to the same object**: do those accesses through a reference to a copied pointer (`T* pCopy = p; T*& r = pCopy;`). A reference to the
  parameter itself changes its rank too (0x140651CA0).
- **`test/setg/test/jle` on a count**: `bAny = pList ? pList->n > 0 : false; bOpen = bAny ? stored : false;` and `if (bAny) f(false); else f(true);`, not `f(!bAny)`.
- **A global's pointer read once and kept over calls we know nothing about**: read it into a local at the place of the first reload (0x140CCA430, before the hashes of the next message).
- **`movzx edx, [global]` before the store of the pointer that is passed too**: read the global into a local before the store (0x140CBB910).
- **Two loop counters 8 bytes apart, both stepped by the record size**: write `pThis->aItems[i].x` everywhere and `&pThis->aItems[i]` for the call, no reference or pointer to the item (0x140CCA430).
- **`cmp edi, 7; jae` before a loop that starts at a computed value**: the start value comes from an inline function with several returns (0x140CBB910).
- **A format string fetched before the arguments are made** (`lea r8, [rdi+1]` before `mov rdx, rax`): put it in a local first (0x1401A8660).
- **A time compared with a clock that may be off**: `inline bool HasPassed(t) { return t < GetServerTime(); }` loads the time before the second clock call (0x140CC8870).

## Bitfields, callbacks that answer, and callees the caller can see (2r-cx7a, 2026-12-22, sixth)

- **Read where the calls end up before anything else** (0x1402B6440): three callbacks jumped to one `test al, al`, so all three return bool. Written as void, the source
  can't reach the image's registers whatever else you try.
- **`test al, 1` in one place and `shr rax, 8; movzx ecx, al` in another** on one 64-bit value: a struct of bitfields (`bFloor : 1; bWall : 1; n2 : 6; nKind : 8`), returned by
  value from the inlined getter. It gave the whole block of loads its registers; masks and shifts on an `unsigned long long` never did.
- **A grid cell read through a member function** (`pGrid->GetIndex(nX, nY)`) instead of a local grid pointer swaps which of the two objects gets the first saved register (0x1402B6440).
- **`cmp byte [global], 0-register` moved above a store through a pointer**: the link knew that nobody takes the global's address. Declare it file-local,
  `static char g_X;   // 0x...` (0x1401AC480).
- **Values and a small constant kept in xmm0, xmm1 or rdx over a call**: the compiler saw the callee. Put its solved body in the unit as
  `static __declspec(noinline)` with its marker (0x140F2AA80 with 0x140F2B600).
- **A smart pointer around an atomic count** (0x140ECA350, 0x14131A6C0): `std::atomic<int>` with `++n` and `n-- == 1` reserves the home slots the image leaves free, and an atomic
  flag read gives `mov eax, [m]; test eax, eax`. A member `std::atomic<int> n { 0 }` at the end of a derived class is the last `xor eax, eax; mov [m], eax`, after the base's constructor.
- **rbx saved in the third home slot, ours in the fourth**: one local too many has its address taken. Use the member the constructor just set (`pRep`), not a `const` copy (0x14131A6C0).
- **Element moves inside a backward copy**: `--pLast; --pTo; pTo->MoveFrom(*pLast);`; the one-line form subtracts in the other order (0x140BE4FA0).
- **All parts of a struct loaded before the first is stored, the first load above a flag test** (0x1400A7020): an optional's assignment from a value handed on through a
  reference (`T tCopy = tValue; T& tSame = tCopy; return tSame;`), with the empty case first.
- **A clear loop with list and index in each other's registers**: hold the list in a sub-object and loop through a local reference to it, `Items& t = tItems;` (0x14146C1A0).

## Stack slots, copies in memory and a type of its own (2r-8osc, 2026-12-22, third batch)

- **Which locals share a stack slot, and which slot is highest** (0x1401A6950): only locals whose scopes do not overlap share one, and a `char` buffer joins the first group it fits.
  To move a group, change what the buffer may join: a block around the wrong partner *and* the buffer's use keeps them apart. A dead `pData = nullptr` in an inlined destructor stays only
  if the object's scope goes on past a later call.
- **A local at the bottom of the frame where ours sits in an argument's home slot** (0x140C70D60): the original's object is bigger. An event of one pointer became a struct of six words,
  and `movzx; jmp; mov edx, 0; test edx, edx` for its test came right with it.
- **`lea rdx, [tmp]`, one arm writes tmp, reads it back and stores it again** (0x140C5E050): `MoveBy(!b ? Copy(-t) : t)` with a `const Point&` parameter and `Copy` returning its argument by value.
- **`mov r8, rax` (unit) and `mov edx, [rax]` (type) in STATES_CheckState**: `const int nType = pUnit ? pUnit->dwUnitType : 6; switch (nType)` as D2MOO has it, not an early return (0x140C4BB50).
- **Copies of the counter that is passed by address** (0x14049FFB0): the original keeps the counter in a register and stores it before each round. Write `k` and `j` apart: read the count first, then
  `++k; nAt = k; j = k;`, and take `k = j` back after the call that got `&j`.
- **`xor edi, edi; test rdi, rdi; je` after a cast in a loop** (0x14049FFB0): use the cast's result under one name everywhere (`AsToggle(pButton)`), not a second local of the other type.
- **An iterator that is copied before each use** (`mov rdx, rbx` at the loop's head and end, 0x140C70D60): `if (nNext != nEnd) for (i = nNext; nNext != nEnd; i = ++nNext)`, with nNext a one-member struct used by reference.
- **`lea rcx; [mem]` in the arms, a widget in rbx and strlen's -1 in rdi** (0x140484A20): the labelled button in a one-member struct used by reference, inside a `__forceinline SetLabel(pButton, key)`.

## Window, session and monster functions (2r-l10m, 2026-12-23)

Each of these made at least one function equal; the address is an example.

- **Search loops**: `T* pFound = nullptr; for (...) { if (hit) { pFound = x; break; } } return pFound;` instead of a `return` inside the loop gives the
  image's shrink-wrapped loop and full epilogues (0x1405FEBE0, 0x140BA2A30, 0x140BA73C0).
- **In-place construction**: `#include <new>` instead of an own placement `operator new` removes a null check in construction loops (0x140BA6390,
  0x140596970, 0x1402755C0).
- **The widget cast**: `return pWidget && IsKind(pWidget->GetType(), GetWanted()) ? pWidget : nullptr;`, with `IsKind(pType, pWanted)` a loop helper of
  its own (0x140CCB2B0, 0x140C3D810, 0x140C8D240, 0x14065C440).
- **Tail calls next to a local whose address is taken**: put that part in an inline function of its own. The local moves to the caller's home area, the
  registers are pushed instead of homed, and the tail calls come back (0x1404A25B0).
- **Copy loops**: a `Copy(pFirst, pLast, pTo)` helper keeps the empty-range check that the same loop written in place loses (0x1404A20B0).
- **A flag tested in both arms**: `if (a && !b) {...} else if (!a && b) {...}` compares the flag in memory in each arm; nested ifs load it once (0x140C71050).
- **A text view built by hand**: `t.pData = s; const n = Length(s); t.nSize = n;` stores the pointer before the length is counted (0x14065C440).
- **cmovae and cmovb**: `!(a < b) ? b : a` and `a >= b` give different conditions; try both (0x14061ABF0, 0x1404A20B0).
- **Two verdicts on one comparison**, returned as int (`if (n == 1) return a >= x; return a >= y;`), give one merged `setae al; test al,al` (0x140CB3EF0, equal but
  waiting for the body of 0x14047D030).
- **Order of loads at the top** follows the order in which fields are read into locals, also for fields that are tested much later (0x1404ACE10).
- **A field read again through its owner** (`pUnit->pMissile->nLoops = n` instead of `pMissile->nLoops = n`) frees the pointer's register for the value
  (0x14017A6E0).

Unfinished sources, scripts and next steps: `docs/handoff/lane10.md`.

## What the verifier sends back most, and what fixes it (verifier, 2026-12-23)

The bytes were equal in all of these. Fix the source before you submit, and it goes in the first time.

- **A barrier or a hand-written volatile in the target or its own helper**: find it equal without. In a copied-in callee a barrier may stay only if it's labelled
  and the source gives the address where the original reads the memory again.
- **A reference count read plainly**: declare the field `volatile long` or `std::atomic` when the same function changes it with a lock, and read the field, not
  a cast (0x14103BD00). When the lock is in another function, name that address beside the field (0x140773C00 waits for one line).
- **A callee declared differently from its recorded definition**: `match.py` says INCONSISTENT. Run it again just before you submit, because the tree's names and
  types change every few minutes.
- **An unused argument**: count from 0 with `this` as 0, and declare it in the callee's own definition. A value that a call site sets is a real argument.
- **A static written out by hand** (guard, header, footer, atexit): only where a real `static` isn't equal. The destructor is then only named by address, so say so.
- **A `x = x;` line, an unused local, a read of something uninitialised**: these come back even when the bytes agree.

Rules, open reviews and scripts: `docs/handoff/verifier.md`.

## Callables, info records and views (2r-l18v, 2026-12-23)

- **A callable built on the stack with its table stored last**: base class with the bound call, the real virtual class derived from it, one class per message (0x1410740C0).
- **A small record filled by a virtual call sits in the wrong stack slot**: a constructor with an empty body on the record moves it (0x14106CB90).
- **Lock, clear, unlock with swapped registers**: call EnterCriticalSection and LeaveCriticalSection directly and keep the pointer in a local; a guard class changes the registers (0x1410679C0).
- **A field read again right after a conditional store to it**: pass the whole string by const reference to a small inline function (0x141065080).
- **`movaps xmm, mask; andps xmm, [p]`**: `_mm_and_ps(mask, pPoint[i])` with an index; a moving pointer loads the point first (0x140FABD40).

## Fresh functions, libraries and last differences (2r-l12x, 2026-12-23)

Each of these made at least one function equal; the address is an example.

- **Try `// iblis: std:c++17` as soon as the structure is right.** It changes how an allocator call is set up (`mov rcx, rax` first, table in rax) and finished a function that
  several chats had left at three instructions (0x1404A3C70, 0x1412B27C0).
- **An allocator or other global whose load moves above stores through pointers**: the link knew that nobody takes its address. Declare it `static` with its marker (0x140518AE0).
- **An argument's home slot reused for a saved register or a temporary**: copy the parameter into a local first and use the copy.
- **memset by its own name**, not by address, or small clears are not inlined; small constant tables as `static const` in the file, not `extern`.
- **A flag and the text next to it in a nested struct with its own Init** keep their stores interleaved; written one after the other in the outer constructor they swap (0x140CB5290).
- **EASTL adjust_heap** with top, size and position as three parameters settles r8 and r9 (0x140AFA9E0).
- **A size subtracted twice**: the count of 1 as a constant the compiler learns late, `size_t k_ = 1; size_t& k = k_;` (0x1404810C0).
- **A value loaded before a branch where ours loads it inside**: copy it into a local struct that holds a one-element array (0x1412FCC50).
- **Packet handlers**: `D2_ASSERT(nPacketSize == sizeof(Packet)); Packet tPacket = *pPacket;` with a packed struct, then the unit by its id (0x140308330).

Unfinished sources, scripts, more forms and next steps: `docs/handoff/lane12.md`.

## Shared texts, format structs and calls the compiler can see through (2r-l16f, 2026-12-23)

- **A pointer that stays in a register over a call that got the address of its holder** (`mov rdi,[rbp-28h]; test rdi,rdi; ... call; lock xadd [rdi+8]`): the compiler saw that
  the callee doesn't write it. Copy the matched callee in as `static __declspec(noinline)`; `__declspec(noalias)` on a declaration doesn't do it (0x1407A6F20, 0x140E7ECD0).
- **A stack cookie that the original lacks, with a local struct over 8 bytes and no pointer in it**: give the struct a constructor of its own (0x140E7ECD0).
- **`mov dword ptr [..], 1010101h`** is four bools set one after the other: `t.b0 = t.b1 = t.b2 = t.b3 = true;`. A bool test chain with `and ecx, eax` and one `test`
  at the end is `b0 & b1 & b2 & b3 & (n == 0)`.
- **A frame 16 bytes larger than ours with the locals at the same places**: a callee has a fifth and sixth argument that nobody sets. Look whether it uses
  [entry rsp+28h] and [entry rsp+30h] as scratch, then ask for the unused argument entries.
- **A reference count read again after `lock xadd`**: `if (p && p->Drop()) p->Delete();`. Read once: `if (p) p->Release();` (0x140772180).
- **Text view with the pointer read first**: the null in an `else`, not set before (0x140EE4F80). More in `docs/handoff/lane16/levers.md`.

## Skill states, summoned pets and the monster AI starter (2r-l17k, 2026-12-23)

- **A value from a getter with a default stays loaded early**: `SetType(pUnit, GetUnitType(pTarget))`, where the getter is `if (!p) return 6; return p->dwUnitType;`,
  keeps `mov ecx,[target]` before the test. `pTarget->dwUnitType` passed directly sinks the load to its use (0x14041AE50).
- **`mov eax,ecx` kept across a type test**: the second setter gets its data through a getter that calls `GetUnitType(pUnit) != 0`; a direct
  `pUnit->dwUnitType != 0` lets the compiler put a constant 0 there (0x14041AE50).
- **`mov eax,-1` before the null test** of an owner id: `int n = -1; if (p) n = p->dwOwnerGUID; return n;`. With an `unsigned int` local or two returns the
  registers come out differently; try all three (0x14040F700, 0x1403F95B0, 0x14040AF10).
- **The value passed for a dropped argument steers the scheduling**: pass one the image already has in a register, or one of the same length. Try 0, -1, the game,
  the unit and the skill (0x14036AFD0, 0x1403F95B0).
- **Dropped stack arguments**: read match.py's "compiled without N dropped stack argument(s)" line, not the instruction diff. The room the frame keeps is
  handled there (0x1403F95B0).
- **A record's field that feeds a call read before a struct is filled**: `const unsigned int nCalc = pRecord->dwCalc;` in its own local gives the image's `r8d` first;
  and `const int nDuration = Eval(...);` with the member written after the next field is read gives its order (0x1403DB1A0).
- **`if (p) { ...whole body... }` against `if (!p) return;`** changes the order of later argument loads, also far from the test. Try both before permuting
  (0x1403DB1A0, 0x1404023C0).
- **A clamp to -1**: `if (n > 0) t.x = n; else t.x = -1;` with `n` in its own local, not a ternary (0x1404023C0).
- **A verified callee's body in the unit (labelled copied-in) changes the caller**: the compiler then knows which registers it leaves alone and that a local whose
  address it gets doesn't escape, so values stay in registers or stores move past the call as in the image (0x14040F340, 0x1403690A0).
- **`mov eax,ebp; mov [rsp+rax*4+x]`**: index with `static_cast<unsigned int>(i)`.
- **`mov edx,0FFFCh; and word`**: two steps, `n &= ~1; n &= ~2;`.
- **A list that is emptied one entry at a time** (0x1403F5EB0): `while (pLast) FreeCurrent(pUnit);` with `FreeCurrent` forced inline and getting the control from the
  unit again gives the image's repeated tests. The branch for the last entry comes out of line when the unlinking is the `if` and the reset the `else`.
- **bc::function made from a plain function**: the capture is stored first, then the table pointer (0x1403F5EB0).
- **A pet or table count checked twice** in the image is a signed test in the caller and a clamp of the byte in an inline helper (0x14041AE50).

Unfinished sources, scripts, the unused-arguments table's routine and next steps: `docs/handoff/lane17.md`.

## PopcornFX class registration, the rest (lane 11, 2026-12-23)

43 of about 60 are submitted. What is left, and a tool that drafts them from the image: docs/handoff/lane11.md and contrib/classreg/.

- **Class pointer and first member swap rdi and rsi**: the class record holds two arrays and two positions with constructors of their own, in this order:
  `szName; szCategory; Place tTitle; Place tDescription; int nSize; int n1C; MemberList tMembers; MemberList tOther;`. That form needs no trick (0x140F197C0, 0x140F0EAD0).
- **The join of named values** (0x140E837C0 inlined): a method `Join(const IntSettings&)` with a local reference to its own list, `EntryArray& tMine = tEntries;`,
  `__forceinline` in the larger functions.
- **Settings that only carry the flag 16**: a constructor of their own that takes an enum, clears `szCaption`, then `p60`, and sets `nFlags = 16` last (0x140F0EAD0).
- **A category set in the middle of the chain** is a method on the member, `->Category("X")`; it loads the class pointer again.
- **Temporaries that should not share a stack slot**: MSVC gives them separate ones when their address goes through a cast, a loop or a holder. When the original
  shares one slot for the values of many calls, those calls take `const int&` or `const float&` and get the constant directly. An inline wrapper by value in between costs
  a slot each (0x140F04AD0, 1,700 lines off to 0).
- **When the compiler's inlining budget runs out**, a long chain ends in calls to functions that are inlined everywhere else: 0x140E82F80 and 0x140E82EE0 (join),
  0x140EE54D0 (named value), 0x140EE7900 (caption), 0x140EE7940 (kind), 0x140EE7980 (flag 16), 0x140EE7B00 and 0x140EE7B50 (a number's start and lowest value),
  0x140E82F10 (apply), 0x140779190 (destructor). Write each as `static __declspec(noinline)` returning by value, with a body that is equal at its own address. As a
  constructor, or only declared, the caller doesn't use the registers they leave alone. **Two of the small ones wrong by a few stores was all that kept the last lines of the
  caller apart.** Take over all the bodies from 0x140F04AD0.
- **Two overloads of one operator with different addresses** in one unit confuse the marker check, which reports the wrong address. Give one of them another operator
  (`>>` for settings of the same kind, `<<` for any others). It changes no code.
- **`operator<<` instead of a method** fixes the order of evaluation under C++17: the left settings are finished first.
- **Text settings** (0x90 bytes, built by 0x140779670): the copy constructor is `= default` with `__forceinline`, over members that have copy constructors of their own;
  0x140EE53A0 is the join, with its body in the unit. A null start value is `TextSettings(Text())`.
- **Type names must agree with the tree**: a record that another function already names (`Object_140EFAA30`) can't be given a second name. match.py says equal and the
  verifier refuses it (0x140EF9530).

Later the same day (2r-cx7a): 0x140EF3F20, 0x140EEFE80 (9,586 bytes) and 0x140E7C880 (7,378 bytes) are equal and submitted. What was still missing:

- **One vtable symbol per member class.** Every member class is a type of its own whose vtable the linker folded with others: `g_X`, `g_X_Second`, `g_X_Third` for one address. That includes the
  enum members (one class per enum): with one class for all four, the compiler keeps the vtable's address in a register (0x140EEFE80).
- **The settings destructor is called for the first few objects and inlined for all others**: the original's inlining budget ran out at the end of the function. Ours decides all or none. Put the
  fields into a base without a destructor (`IntSettingsData`) and derive one type per way of freeing: `IntSettings` (inline), `HelperFreedSettings` (calls 0x140771EF0), `CalledSettings`
  (`~CalledSettings();   // 0x0000000140779190`). The objects freed last are the ones made first; match them by stack slot. A template `With<Result>()` returns the type that is needed.
- **A stack cookie, and the parameter copied to a slot of its own**: the settings hold their limits as an array (`int aLimits[3]`, or a struct with `int aValues[2]`), not as single ints.
- **`mov [+8], kind; lea traits; mov [+30h], name`, where ours has the name first**: a base constructor without the traits parameter, all in the body: vtable, value,
  `if (bList) nKind = nKindIn | 0x80000000; else nKind = nKindIn;`, name, `pTraits = this + 1;`, class, index, category. Only for the member that differs; others keep the usual form.
- **`mov [+78h], 0` before the vtable's `lea`**: the start text is a small class (`StartText`, as in 0x140F11880), not a `void*`.
- **`mov r9, rax; call 0x140EE7B50; mov rdx, r9`**: the bodies of 0x140EE7B50 and 0x140EE7B00 in the unit, `static __declspec(noinline)`, returning the pointer they got. With both defined,
  the float values also share one stack slot; with one of them only declared, they take two.
- **An inlined constructor that ours calls near the end** (`lea rdx, "CPU"; mov r8d, 1; call`): `__forceinline` on the settings constructor and on PushBack.

## The Codex pairs of d2game/unit: 15 of 21 in one evening (2r-cx7a, 2026-12-23, seventh)

Most of these matched within three rounds once the source was written from the Codex body with D2R's own helpers. What moved the rest:

- **A flag that stays a value (`shr r15d, 31; mov [slot], r15d; test r15d, r15d`)** instead of becoming a sign test: read it through a helper with a null test,
  `if (pUnit) return (pUnit->dwFlags & nFlag) != 0; return 0;`. The null test is dropped late, after the compiler would have folded the compare (0x140330A50).
- **Two bits of one byte tested one after the other** (`test al, 8; jne; test al, 10h; je`), ours merged to `test al, 18h`: one `if (...) return true;` per bit, and `return` the last one, each
  through `inline unsigned int CheckFlag(p, nMask)`. `a || b` in one return merges (0x140330F30, 0x140331140, 0x14034B3E0).
- **`mov ebx, 95; cmp eax, ebx; cmovl; cmp ebp, ebx; cmovl` with a copy of the value kept in ebp**: `Min(n > -100 ? n : -100, Min(nMax, 95))`. The lower bound can't be reached any more, but it keeps the copy (0x14034B3E0).
- **An empty loop between two steps of one expression swaps eax and ecx for all of it** (0x140377040: between `% 10` and `- 5 + nLevel`; 0x140330F30: before a setter). Try it by hand at each step before a long search.
- **A type test that loads the type into eax**: `Fights(const D2UnitStrc& t) { const int n = t.dwUnitType; if (n == 0) return true; return n == 1; }` (0x1403507F0, 0x140352710, 0x140352350).
- **A parameter passed as a small class with a constructor** changes which registers go to home slots (0x14032EBF0). Copying the parameter to a local moves an 8-byte local to the home slot (0x14032EF00).
- **A volatile register used after a call** (`cmp [rbx+8], r8d` after `call 0x14032BC10`): the link knew the callee. Its verified body goes into the unit as
  `static __declspec(noinline)` with its marker (0x140332DA0, 0x140377780).
- **`cmp rcx, rbp` against the zero register for a count, not `test rcx, rcx`**: loop over a reference to the span and return `static_cast<bool>(pRoom->tClients.n)` (0x14032BCF0).
- **The pointer read, then `i = 0`, then the count**: a local for the pointer, the count read in the loop's condition (0x140377780). A span copied by its two members, not as a struct, avoids `movups`.
- **A found pointer tested at the loop's top and never again after it**: `for (i = 0; i < 43 && !p; ++i)` (0x140377780).
- **An inlined function that ours calls**: the diff shows a call with one argument too many or a block that is missing. `__forceinline` it (0x140352350, 0x14032A3A0).
- **A stack cookie from a struct with a `char` array of 4 as padding**: make the padding an `int` (0x14032CCC0).
- **Flags set to zero before the level id is read**: declare them before it. Declaration order decided the register of the zero (0x14032CCC0).
- **A shared `return` in two places** (`count <= 0` returns, `count == 1` joins the other arm): write the call twice, `__forceinline`; the compiler merges them (0x140352350).

For build/ltcg_dropped_args.json: 0x000000014032C630, argument 0 (rcx): none of its three call sites (0x14030C243, 0x1403774E4, 0x14037798A) sets rcx, there is no tail call or pointer to it,
and the callee writes rcx before it reads it. Makes 0x14032BCF0 EQUAL (source in queue/attempted).

For the owner of the judge: `strip()` in tools/ltcg.py gives up when taking out a dropped argument makes a *short* jump too long (a loop head's padding grew from 2 to 5 bytes, 0x140372930). The compiler writes such
a jump in its long form, as the image has it. Growing it in the same loop that shortens the others makes 0x140372930 EQUAL, unwind data included (source in queue/attempted; tried locally only).

## Zero registers, clamps and frames with a cookie: skill functions (2r-l13k, 2026-12-23)

- **`xor ecx, ecx` in the image, `xor cl, cl` in ours, for a byte argument that is 0 when the unit is null**: write the choice in the call, `f(!pUnit ? (unsigned char)0 : pUnit->nVersion, n)`.
  A getter with an early `return 0` gives the byte form (0x14042CC00, 0x1404260D0).
- **`cmovl eax, ecx` before a 16-bit store, ours `cmovl ax, cx`**: the clamp is a MIN(MAX()) macro, so the inner choice is written twice: `(v > a ? v : a) < b ? (v > a ? v : a) : b` (0x14042CC00).
- **A plain struct below another one in a frame with a cookie**: only a struct with a bare `char` array is moved up; an array inside a union does not count. Two such objects in a fixed
  order are members of one struct.
- **An assert whose failing path calls the function before it once more**: the flag setter above tests the pointer (`if (p) p->flags |= x;`), the assert belongs to the next getter.

## Statics made on first use, and tables filled at run time (2r-l14a, 2026-12-23)

Handoff with sources: `docs/handoff/lane14.md`.

- **The guard's block stays in place in the original, ours moves it to the end or cuts its loops and branches in pieces.** With a plain `static`, or with both helpers under their plain
  names, the compiler takes the block for one that hardly runs. Allowed only where the plain `static` isn't equal, with a label that says so: write the guard out as the compiler does,
  `if (g > _Init_thread_epoch) { _Init_thread_header(&g); if (g == -1) { new (&tObject) T(...); atexit(Destroy); crt::_Init_thread_footer(&g); } }`, with
  `extern "C" __declspec(thread) int _Init_thread_epoch;` and the footer declared in a namespace. Name the destructor's address in the label. 25 property tables, 0x140089D50, 0x14066C7B0, 0x140759B70.
- **A table of rows filled at run time where ours merges stores of two rows:** the rows are 16-byte aligned (`typedef __declspec(align(16)) Row AlignedRow; extern AlignedRow g[];`). Fill them
  field by field, and the closing row by placement new of `{ nullptr, 0, 0, nullptr, {} }` (0x1405FBC60 and 24 more).
- **`movaps` or an ordering of stores that only an aligned object gives, where the recorded declaration has no alignment:** `extern __declspec(align(16)) void* g;` and then the recorded
  `extern void* g;   // 0x...` on the next line. Only when the address is a multiple of 16; say both in a comment (0x140089D50).
- **A callable whose first word is a tag and whose rest is cleared with it:** `unsigned long long aWords[5]; F() : aWords{} { aWords[0] = 1; }`.
- **Two zero registers where ours clears with one:** write four pointer members, not an `__m128i`.
- **`mov r9,[rcx+8]; call r9`:** the function pointer is read from the vtable by hand and then called, not a virtual call.
- **The thread's slot is read through `_tls_index` and the tool can't fold it** (guard in a loop, or the load moved): `// iblis: tls:exe` on a line of its own compiles the
  unit with /GA, which gives the image's form directly (0x140111680, 0x1400CBE80). Only where the unit isn't equal without it: `match.py` checks that in the logged run.
  - Seven functions in the image read `_tls_index`: five of Microsoft's prebuilt runtime, and 0x1414AA2B0 and 0x1414AA770, which call through control flow guard's check
    and so come from an object built with other switches. No other game function reads it, so the line fits any of them.
  - It isn't a project flag. The link probably folded the index late, after the instructions were ordered: in 12 of 1,315 recorded functions that order shows: with /GA the
    compiler puts a store ahead of the epoch's offset (0x140600F10) or picks other registers (0x1404CCCF0). Those stay without the line, and `tools/pgo.py` and
    `tools/tlssched.py` handle them. A message there that `_Init_thread_epoch` is at a wrong address only means that two instructions are in the other order.
  - With the line `tools/pgo.py` still moves the initialiser inline, and nothing else: there is no index left to fold (`tools/tls_test.py`).

## Reload functions down to the last register (2r-n5kt, 2026-12-23)

Each closed at least one of the PopcornFX functions that load a resource or swap in its new contents.

- **The returned pointer and the last release share a register** (0x140EFF060): put the counted result in a scope of its own, read `pResult = tResult.pShared;` as the
  last line in it, and test it after: `if (!pResult) return nullptr; return pResult;`. Without the test the return value is loaded after both releases.
- **All callee-saved registers one place round, or one saved that is never used** (0x140EFF060): hold the pointer in a one-member struct through a reference in the
  destructor (`struct Held { T* p; } tHeld; tHeld.p = pShared; Held& t = tHeld; if (t.p && t.p->Drop()) pShared->Kill();`). It moved the whole function from 0.91 to 0.98.
- **One shared copy of a lock's release with several ways out** (0x140F24FB0): move the settled cases to an inline helper with a `return nullptr` each, and let it return the
  entry only when there is more to do.
- **The early exit also moves the register saves** (0x140EB88B0): read the source pointer into a local, store it, then test the local. The null case jumps straight out,
  and the saves and the -1 for the counts go up to the start.
- **A second null test after a release** (0x140EFF060, 0x140F24FB0): give the object an inner scope that ends before the "nothing loaded" lines.
- **A swap through the wrong register** (0x1410159F0): make the swapped fields a struct of their own with its own `Swap`.
- **A hidden return pointer plus an unused tag argument** (0x1410095B0): declare a free function with the out pointer written out, and pass a named local as the tag.
- **A temporary for a `const&` that the original releases through the known pointer**: build the entry by hand, AddRef, call, then Release the pointer you already hold (0x140F24FB0).

Unfinished sources, scripts and next steps: `docs/handoff/lane15.md`.

## Null tests that stay, 32-bit minus one, conditions through a helper (2r-8osc, 2026-12-23)

- **A null test the original keeps although every path there has a pointer** (one byte off: a `je` that goes to the test instead of past it):
  `if (pFound > nullptr)` for the caller's test, with the search written as plain nested loops that return the pointer (0x1401EED60). `if (pFound)`
  is threaded away on one path or on all of them, whatever the search looks like (30 shapes tried).
- **`cmp ecx, -1` where ours compares with the register that holds strlen's -1**: compare unsigned, `nId != 0xFFFFFFFFu`. The 32-bit constant is not the
  64-bit one, so the two aren't shared (0x1401EED60). The same goes for a `mov r12d, 0FFFFFFFFh` kept over calls.
- **`cmp qword ptr [g], 0; sete al; test al, al; je`** in a chain of conditions: put the whole chain in an inline helper with early returns whose last line is
  `return IsIdle();`, itself `return !g;` (0x140CC15A0). A barrier does it too, but the verifier refuses barriers.
- **Two registers swapped over a saved time**: make the deadline a small struct with `bool HasPassed() const { return Now() >= nTime; }` (0x1401EED60).
- **A two-int point the original builds in memory** (`mov [slot],edx; add ecx,..; mov [slot+4],ecx; mov rax,[slot]`) where ours has `shl rdx,20h; or rdx,rax`: an empty
  loop between the two member stores of a local point (0x140C323B0).
- **A callback made from an aggregate is copied once too often**: give the captured struct its own constructors, so the temporary is built in the parameter's
  place; if copy and move are two functions with their own addresses, use two block types (0x140CC15A0).
- 0x1400648B0 is `String_1400357E0::assign` in the tree now: declare it as that member.

## The order of stack places, worked out (2r-l20v, 2026-12-23)

Found on 0x140F0A630 (PopcornFX, 160 stack objects) and small test functions. It predicts our compiler's order without an exception there. Scripts: `contrib/classreg/lib/stackorder.py`.

- **The rule.** First the objects are listed by alignment (large ones count as 16), then by their real `sizeof` (not the padded place), then by references per byte (most first), then by
  creation. Then that list goes through the MSVC library's `std::sort` by references per byte, most first. Temporaries with a destructor are listed newest first and laid after the others.
- **Up to 32 objects** `std::sort` is an insertion sort, so equal ones stay in order of creation. **Above 32** it partitions, and equal ones get shuffled, always the same way.
- **So when a big function has the right instructions and swapped places**, look for a wrong `sizeof` (`alignas(16)` on a 0x88 byte class made it 0x90, and that alone moved 90 objects), a wrong
  number of references, or an object too many. Rewording expressions doesn't help.
- **A struct with an array member** (`int a[4]`) is laid after the others. Named fields (`x, y, z, w`) aren't.
- **`movdqu` for all cleared fields where the original has `movdqa`**: one `_mm_` intrinsic anywhere in the function does that. Take it out before trying `alignas(16)`.
- **Temporaries share places** when every function that gets their address has its body in the unit. A callee that is only declared keeps them apart. Both occur in the registrations: 0x140F04AD0,
  0x140F1F1B0, 0x140EDEBE0 and 0x140F02EF0 share, 0x140F0A630, 0x140F13CB0, 0x140F27500 and 0x140ED0830 don't.
- **`operator+` between calls loses the left-to-right order** that C++17 gives `<<`, `>>` and `->*`. Take `->*` when a third joined operator needs a name of its own.
- **Two constructors of one class with addresses of their own** confuse the marker check: put the default one in a base class.
- `KEEP_PLACE` in the large registrations (a value's address kept in a local, labelled) is allowed there only, after ordinary forms fail. It isn't a tool for other near misses.

## Registers through references, arguments nobody reads, late loads (2r-8osc, 2026-12-23, second)

- **An index loaded once as int, then widened** (`mov eax,[m]; cmp rax,..; test eax,eax; movsxd rcx,eax`) where ours starts with `movsxd rcx,[m]`: the inlined getter takes
  `const int& nChild` (0x1404A0890).
- **A found widget ranked below the panel it was found in** (whole function one register off): `Widget* pFound; Widget*& pButton = pFound; pButton = Find(...);` (0x140C90850).
- **Pass nullptr for an argument that LTCG dropped**, not a live value: a dropped `this` still counts as a use here and moves every register (0x140651640, 57 off to 0). Say in the
  source that the original value isn't known.
- **The current object read again at the end of the branch, before the last store**: keep it in a variable of its own and refresh it between the call and the store:
  `Widget* pImage = Cast(...); pCurrent = pThis->pLayout; pThis->pImage = pImage;` (0x140C80380).
- **`c = *a++; if (!c || c != d) return c == d;` in an endless loop** is the shape of the inlined name compare whose first letter is a constant in edx (0x140C45460).
- **memset of a buffer's rest, memset of the next buffer, then the text and a stored 0**: a constructor that clears both arrays, `memcpy` of the text's length and `sz[n] = 0;` (0x140CB2090).
- **A std::function-like object whose vtable is stored last**: base members in the init list, the vtable in the constructor's body (0x140CB2090).
- **An event's hash compared after the call that makes it**: compute the hash first, then read the event (0x140CB0F30).
## Published C libraries: what the link changed (2r-l23w, 2026-12-23)

Found on PCRE 8.41 (59 functions equal with its source as published). Worth trying on every library, and the first three on game code too.

- **Give an extern array its real size.** `extern const unsigned char table[];` and `table[8704]` compile differently: registers, loads and even the order of a loop. Three
  functions went from 0.69 to 0.92 alike to equal by that alone. The size is in the library's source, or the distance to the next global in the image.
- **A callee's body decides which registers survive the call.** When the original keeps a value in rcx, rdx or r8 to r11 over a call, copy the recorded body into the unit, marked and `noinline`. Usually one small leaf is enough
  (`next_opcode`, `char_has_othercase`). A greedy search over "prototype, body, inlined" for each callee finds it in a minute (docs/handoff/lane23/pcre/climb.py).
- **A small function of another file can be inlined** (`_pcre_ord2utf`), and a const of another file is folded. Put the body in as a plain static one, and the const as a define.
- **One callee inlined at one call and kept at the others:** forced inline body for the one, the recorded `sub_` name for the rest (0x141265420).
- **Function pointers that the program never changes** (`pcre_malloc`) are folded into what they point to: call malloc's address directly.
- **Macros with the same name defined twice** in one file: keep each definition where the file has it, or the wrong one is used silently as a function call.
- **A marker needs a plain declarator:** `extern int (*p)(void);` and `extern T t[A][B];` aren't read. Name the function or row type in a typedef first.

## Every best source compiled as the other C++ standard (2r-cx7a, 2026-12-23, eighth)

All 3,619 sources in queue/attempted were compiled again with `// iblis: std:c++17` added (or removed). 122 come closer, about
20 of them by a lot, and most of those are done within minutes once the standard is right. **Compile both standards at the start of
every attempt.** What C++17 changes, seen in the functions it solved:

- **Arguments stay in registers.** When one argument of a call is an inlined function with branches (a null check that folds away
  later, `Client(pUnit)`, `UNITS_GetX(pUnit)`), C++17 evaluates all arguments into temporaries first, right to left, and only then
  stores them. C++14 sinks each load to its use. The sign in the original: a row of loads into r8..r11/ebx/r15, then the stores
  (0x14036F340, 0x140318550). So keep `GAME_GetUnitTypeOrInvalid(pUnit)` / `GAME_GetUnitGUID(pUnit)` with their null checks even
  where the caller has already read through pUnit: `pUnit->id` loses the effect.
- A packet sender inlined with `Client(pUnit)` as its first argument reads the fields before the null check and skips everything on
  a null unit (0x140318550). The checks belong to the getter, not to the sender.
- `Alloc()->Allocate(..)`: `mov rcx,rax` first, then the arguments, then the table in rax (0x14007C0A0, known before).
- **A packet with its own slot**: `D2GSPacketSrvA3 tPacket = {};` (0x14036F340). Without `= {}` two packets of 21 and 24 bytes share a slot.
- **Copy loop with one pointer and a difference** (`sub rax,rbx; movups [rax+rbx],xmm0`): a separate inline template
  `Copy(pFirst, pLast, pDest)`, not the loop in the caller (0x14007C0A0).
- **`mov eax, N; je; mov eax, [mem]`** for a capacity: a method with `if (!IsHeap()) return N; return nHeapCapacity;` (0x14077D2D0).
- **Begin loaded before the hint, the size after it**: begin and size are a span member with its own begin() and end() (0x1408982E0).
- **Variables whose address is taken in one branch only** (0x1403502C0): copies made before the branch, passed by address, read back at its
  end; the outer pair as references to locals keeps `if (a < 0) { b -= a; a = 0; }` a branch instead of cmovs.
- **An unused parameter whose store stays**: `void* pUnused = pGame; (void)pUnused;` (0x140350D20).
- **A flag tested with `test byte ptr [..], 80h`**: a getter returning int from a bit-field, not a bool (0x1403DD790). **`mov eax,[p+48h]; and eax,8`**: a getter
  `if (!p) return 0; return p->flags & 8;` returning int (0x14039C410).
- **A pointer read late, straight into the argument slot** (`mov rax,[r8]; mov [rsp+30h],rax`): the inlined helper takes it by const reference; one helper
  of two was enough (0x1402A48C0, 1,126 bytes).
- **An address computed before the branch that uses it** (`cmp; lea rdx,[rbx+20h]; je`): name it in a local before the `if` (0x1403B1DD0).
- **`lea eax,[rdi-1]; test eax,eax`** after `lock xadd`: a helper that returns the new count, `long n = _InterlockedExchangeAdd(&x, -1); return n - 1;` (0x1405041F0).

First round over that list: 25 functions taken, 10 matched, 15 left with what differs in their notes (0x14036F340 was solved the same way before the
scan).
Still open and closer as the other standard, not worked yet (distance now, with the other standard); take any:

1412CD100 (10, 9.25), 1401022B0 (12, 9.25), 140188130 (10.5, 9.5), 1407ACD00 (13, 10), 14131C640 (13, 11.25), 1401039D0
(18.5, 13.75), 14088A860 (18, 14), 140277170 (16.75, 14.5), 14003A050 (19, 15), 14077B740 (21.25, 18.5), 141014B60 (20.5,
18.75), 140C9A370 (24.25, 19.25), 14074D130 (22.75, 20), 140557170 (24, 20), 14022D520 (22, 20.25), 140939790 (26, 21.5),
1405F7710 (25.25, 22.75), 1402633A0 (25.75, 22.75), 1403A1C30 (31.25, 24.5), 140888FB0 (32.75, 25.75), 140C92CC0 (29.75, 26),
1409B0CB0 (35.75, 29.5), 1404CB990 (35.75, 30), 1405DA680 (51, 30.25), 140F3ECF0 (35.5, 31.25), 1403EC6E0 (37.25, 32),
14054C7F0 (37.5, 33), 14039CDD0 (41.75, 33.5), 140B591C0 (38.75, 34.5), 14063D0D0 (38.75, 34.75), 14010A9A0 (41.5, 38),
14130BC20 (45.5, 38.75), 140F409B0 (46.25, 38.75), 14027F8C0 (44.25, 39.25), 14010BB00 (47.25, 42.5), 14010B4C0 (47.25,
42.75), 140AB7120 (48.75, 44.5), 140368060 (53.25, 47.25), 1406A0CF0 (54.5, 50), 1408CD220 (57.5, 51), 140B863D0 (60.75, 56),
140B86940 (60.75, 56), 14018E130 (61.5, 56.25), 1401BBD20 (71, 59.75), 140319210 (69.75, 62.75), 140EF3F20 (200.75, 62.75),
140E85E30 (83.5, 75.5), 140BD9F50 (86.25, 76.25), 1400F79B0 (119, 81), 1400F8A90 (355.25, 83.25), 140C025A0 (150.75, 84.5),
1403A9520 (130, 101.75), 140EEFE80 (2092.25, 1426.75)
## Objects returned by value, shared exits, helpers in a constructor (2r-8osc, 2026-12-23, third)

- **`lea rcx,[tmp]; call Ctor; movups xmm0,[rsp+..]` into a member** where ours reads the copy through rax (temporary assigned directly) or with movaps (a named local): build the
  object in an inline function that returns it by value, `pThis->tTabs = MakeTabs(...);` (0x140CCA220).
- **`mov rcx,[p+10h]; test rcx,rcx; lea rax,[rcx+220h]; cmovne rbp,rax`** with rbp the function's zero: early return in the getter, `if (!p) return nullptr; return p->a;`. The
  conditional expression gives cmove the other way round (0x140C484A0).
- **A shared pointer parameter released at one exit** where ours has a second copy of the release: nest the conditions instead of returning early (0x1406233D0).
- **`mov rax,[rcx]; mov rdx,arg; call [rax+8]`** on a callable kept in place or behind a tagged pointer, where ours loads the function first: an empty loop at the start of its
  call operator (0x140C48060).
- **Saved registers nobody uses in a constructor** (r12, r13 and r15 saved, never touched): a getter returning the conditional address of one of two members needs a named local for it,
  `const String* pText = b ? &tOther : &tText; return pText;` (0x140623630, 38 off to 0).
- **A one-member move of a pointer** (`load; store 0 to the source; store`) in an init list: a small static `Release(void*& p)` (0x140623630).
- **A flag kept in a register over several exits**: an `int` local is not threaded where a `bool` or `char` is (0x140C8E4D0, still open because the original's is a byte).

## The string's append and assign (2r-9zy1, 2026-12-23)

- **A stand-in parameter struct or a removed test that only fixes register order may mean the function is a member.** 0x1400648B0 (`assign`) and
  0x14005EEE0 (`append`) matched as free functions only with a one-member struct by value and a dead `_ReadWriteBarrier`. As members of
  `String_1400357E0` that copy through inline helpers which test the length themselves (`Copy(to, from, n) { if (n) memcpy(..); }`), with the
  buffer read once into a local after `reserve`, both match plainly. Before a trick, try the function as a member with its small helpers inline.
- 0x14005CDB0 is that class's constructor from text and length. LTCG dropped the `this` it returns, so its unit is a void function.

### Vector streams and small SSE loops (lane 25, 2026-12-23)
Found on PopcornFX's constant-with-stream functions (0x140E2AF30 to 0x140E2CB20) and the strided one-operand functions. The library wraps
`__m128` in a class, and how that class is passed decides registers and order.
- **Loads in xmm2, xmm1, xmm0 (counting down), then op and store in turn:** a wrapper struct around `__m128`, the vectors in a local array `Float4 x[3]`,
  loaded one by one, changed in place through a function that takes the wrapper **by value**, then stored one by one (0x140E2C330, 0x140E2B3C0).
- **Scalars that take turns between xmm2 and xmm3:** the same with `Float4 s[n]; s[i] = Op1(Load1(p, i), Load1(q, i)); Store1(...)`.
- **A load that is not folded into the operation** (`movups xmm0,[rcx]; movaps xmm1,xmm2; subps xmm1,xmm0`): advance the source pointer right after the load
  (`x = Load(pSrc); pSrc += 4; Store(pDst, Op(c, x));`) (0x140E2B120).
- **An add, mul or xor whose operands won't swap back** (the original keeps the first operand's register): give the wrapper a user-written copy constructor and pass by value
  (0x140E2AF30), or change the value in place through a pointer to a one-element array, `Op(&x[0])` (0x140ED1620, the absolute value `(x ^ s) - s`).
- **Sum of a stream and a constant** is written stream first, `Op(x, c)`; the compiler swaps it by itself.
- **The last of several stores comes too early:** store through `*pDst++` for each instead of `pDst[0..3]` (0x140E2CC20).
- **An integer mask on a float** (`mov eax,[r8]; and eax,0xBF800000; or eax,0x3F800000`): `(x & 0x80000000) | 0x3F800000` through `_mm_cvtsi128_si32` and
  `_mm_cvtsi32_si128`; a cast of the pointer gives other registers (0x140E46310).
- **A fill loop that must not become `rep stosd` or `rep stosq`:** store with `_mm_store_ss(_mm_cvtsi32_si128(v))` or `_mm_storel_epi64(_mm_cvtsi64_si128(v))`, and
  keep the end twice (`pLast = p + n; pEnd = pLast;`) (0x1407944C0, 0x140794920).
- **Counts set to zero before the vtable is stored:** a base class without virtual functions that holds them, first base of the class with the vtable (0x140FD1380).
- **Four matrix rows copied in xmm0, xmm2, xmm0, xmm1:** four separate stores of a by-value wrapper, not a struct copy (0x140FD1380, 0x140FE2700).
- **Two vtable stores around the captures of a callable:** interface first, captures as the second base class; name every slot with its address (0x140569390, 0x14089D110).

## Large PopcornFX registrations: the original's own forms (2r-l20v, 2026-12-23)

What brought 0x140F13CB0 and 0x140EDEBE0 to zero differences and 0x140ED0830 to two, with ordinary code. Start from
one of their recorded sources (queue/). KEEP_PLACE and other stand-ins aren't needed with these forms.

- **Callbacks are pointers to member functions of a class with two bases** (16 bytes, function and adjustment):
  `typedef bool (Class::*MemberCall)();`. The raw constant and its copy then get the places they have in the original.
  A late call takes the pointer by value or as a `const` object that holds it; try both.
- **The handlers are Don Clugston's FastDelegate**: a memento {object, function} that its constructor zeroes, a closure with
  `CopyFrom` and `Bind`, a handler around it. Settings clear their handlers again in the constructor's body, and a new handler
  is built as an object and assigned (`tHandler08 = MakeHandler(0, pfn);`).
- **An array's PushBack constructs through a pointer walk** (`for (; pFrom < pEnd; ++pFrom, ++pTo) new (pTo) Entry(*pFrom);`).
  This alone keeps every name entry at its own stack place, where dozens of straight copies let them share. A pair of
  numbers filled by a loop (`int* p = &x; for (...) *p++ = n;`) keeps its place the same way.
- **The compiler goes through a threshold by size**: in a big enough function it stops cleaning up the first settings object of a
  chain and stops sharing places between the settings. The sign: nine 16-byte stores before the first join instead of four, or a
  frame that is too small by a multiple of a settings object. Reach it with the handler's own small steps (one more assignment
  or `Clear()`, a `Bind` of its own); measure how far away it is by adding calls at the end that are removed again.
- **The field's address goes into a local before the allocation** in `Add` (`void* pMemberValue = pValue;`) for some member types and not for
  others. That decided `lea r12` before or after the allocation and every rsi/rdi choice after it.
- **A member's name is a small class with its own assignment**, not a bare pointer: it moves the kind's store before the name's.
- **Pieces that are in place early and called later** in one function: a `__forceinline` copy for the first and the real function,
  `static __declspec(noinline)` with its own address, for the second. `static` matters: the compiler then knows which registers it leaves alone.
- **Join with `<<`, `>>` and `->*` under C++17**: their left side is evaluated first. A function call or `|` turns the order round.
  Two operators of one name need the external one declared in a namespace, or its address marker is mixed up with the other's.
- **A dropped argument moves the scheduler's windows**: about every 80 instructions some neighbours swap, all the way down (0x140ED0830). Calling the function
  without that argument proves it (2 of 3,065 differ, `lea rdx` for `lea r8`), but the checker has no rule for it yet.

### Loops that leave nothing behind (2r-l23w, 2026-12-23)
A loop the compiler deletes still changes how it numbers and orders what is left. When only operand order, registers of a commutative operation or the form of an
index are off, it is worth a search: put `for (int nOnce = 1; nOnce; --nOnce) {}` before one or two statements of the function or its inlined helpers and compile each place
(`docs/handoff/lane23/tools/au.sh VA source seconds workers` does it, and drops the loops that aren't needed). It is a labelled steering loop: nothing volatile, no code, a comment that says so.
- PCRE's fast_forward_first_n_chars (0x14126EF50, 2,259 bytes), six bytes off for half a day (two loads of `|` and `==` the wrong way round): two empty loops, found in 50 seconds.
- **`[rax + r9]` in the last of several alike search loops where ours has `[rax + rcx - 1]`** (0x1407CF530): counting a literal's characters with a loop whose result nobody uses, before the first.
- **The first test of a `for (;;)` turned round** (0x140757200): one empty loop at the head of its body.
- **A copy loop `mov rcx, to; sub rcx, from; mov [from+rcx], rax`** where ours counts both pointers up: an empty loop before the copy (0x1407CFAC0).
More from the same evening:
- **`setne` in the not-found branch only, `movzx ebp, sil` in the found one:** take the reference first (its constructor tests the pointer and adds a user), then
  `const bool bKnown = tObject.p != nullptr;`, then `if (!tObject.p) tObject.Set(Make(..));` (0x1407CF3C0).
- **No null test after a pool's allocation, `memset` and the constructor called without one:** `void* p = Alloc(); memset(p, 0, sizeof(T)); new (p) T;` with <new>'s own placement new (0x1407CF3C0).
- **A vector's data pointer kept in a register to the end, where ours loads it again:** walk it with `for (auto& t : *this)` and begin()/end() members (0x1407CFAC0, 750 bytes to 782).
- **A local whose address goes to a function that doesn't keep it** (a destructor called out of line): `__declspec(noalias)` on the declaration keeps its members in registers, as link-time code
  generation did (0x1407CFAC0, the same in the recorded 0x1407CDF10).
- **RapidJSON:** use the published text as it is, with its stream wrappers and `ParseResult::Set`; `if (isKey) { if (!handler.Key(..)) .. } else if (!handler.String(..)) ..`.

## Sprite runs, the movie player, and second arguments nobody reads (2r-8osc, 2026-12-23, fourth)

- **The D2CMP run-length blitters** (0x140C28C10 and its family) are Iblis-Codex's FastCmp.cpp bodies. Where ours keeps the old source pointer and folds `[p+7]` into the reads, test the
  byte before moving on: `char nCode = *pSrc; if (nCode < 0) { ++pSrc; ... continue; } ++pSrc;`. The clipped ones end the run with `continue`, not with an else.
- **`mov [rsp+10h], rdx` at entry for an argument that is never read, and a local at that same address later**: the image keeps an address-taken local in the argument's home slot. Pass the
  argument itself where the local's address goes (0x140C2B550: the clock; 0x140C2B860: a length by reference). If the slot only takes a spill later, `void* pUnused = pUnused_p; (void)pUnused;`
  gives the same store (0x140C2B290).
- **A shared `xor al, al` before `cmp [flag], al`** and an epilogue in the middle of the function: `return false` written in each arm, not once after the if and else (0x140C2B860).
- **A loop head tested at the top with a `jmp` back** where ours is turned round: put the first condition and its work in an inline `bool Take...()` and write `while (Take(p) && bGood)` (0x140C2B550).
- **Registers of an inlined helper**: take its arguments by const reference (0x140C2B550).
- **`mov [p], new` before `mov old, [p+8]` in a move assignment**: swap the counts in a helper of their own that starts with an empty loop (0x140C2B550).
- **make_shared by hand**: a counts base class whose constructor sets both counts with plain (not volatile) stores, `!pMemory ? nullptr : new (pMemory) T`, and `if (pCount > nullptr)`
  for each null test that stays after a write through the object (0x140C2B290).
- **`lea eax, [r-1]; test eax, eax` after the last `lock xadd`**: `const long nLeft = _InterlockedExchangeAdd(...); if (nLeft - 1 == 0)`.
- **Zeroing**: a named-field struct of 20 bytes without a pointer adds a stack cookie; the same fields inside the class don't. `memset(&nPad, 0, 20)` in the constructor gives `movups` and
  `mov dword` from eax. The order of clearing statements in a constructor is the last thing to vary, and it was enough for 0x140C2BA90.
- **Two libraries sit in the movie code**: mkvparser (Cluster::GetFirst, GetNext and the frame loop of libvpx's webmdec.cc are 0x140C2B860) and libvpx. Write them as published.
- **`lea rax, [local]; cmovge rax, rdx; mov edi, [rax]`** for a minimum: hold `std::min`'s result as `const int&` and put an empty loop before it is read (0x140C2D000, open).
- **Which locals share a stack slot**: a helper's locals all live in one scope at the place where it is inlined. Blocks in the target itself share; locals declared at the top of it don't.


## Lists of widgets, per-arm returns and small points (2r-8osc, 2026-12-23, fifth)

- **`setae al` (or `setg al`) after two arms have merged, then `test al, al`**: each arm returns the whole comparison, `if (nOrientation == 2) return a >= b * f;
  return c >= d * f;`, in an inline function. Written with the values picked first and compared once, the result is a jump (0x14063FCE0).
- **A member the original compares in memory and reads again later, where ours loads it into a register once and again on the path with calls**: the first test is an
  inline function with two returns (`if (p->nWay == 2) return true; return false;`) (0x14063FCE0).
- **An array's size read again after a loop that compares with it**: read it behind the loop through a reference to the array as one of const entries
  (`Array<const T>&`); a getter, a copy or an empty loop doesn't do it (0x140641200).
- **`mov rax,[p]; mov [x],eax; shr rax,20h; mov [y],eax`** for a returned point: copy it once more into a local (`const Point t = tFrom;`) before its members are used. A
  function's points by value, each through such a copy, give the packed form with `mov r10,[rax]; ...; shr r10,20h` as well (0x140641E40).
- **Two loads, then two stores of a point's members**: `const int nX = tFrom.nX; const int nY = tFrom.nY;` first (0x140641200).
- **The order of two loads in a sum the compiler sorts by offset**: read the first one into a local and add it through a const reference (0x140641200, 0x140641E40).
- **One register pair left in an index**: `long long n = nLast - 1;` as the member of a local class, used through a const reference (0x140641200).
- **An empty loop at the head of a loop's body** kept the compiler from holding 0 in a register for the whole function (0x14063FCE0).
- **`mov rcx,[rax]; mov r9,[rcx+8]; mov rcx,rax; call r9`** for a virtual call right after the object was fetched by a call: `// iblis: std:c++17` gives it from the plain source.
- **A string read through its constructor's result** (`call String; mov rsi, rax; mov rbx,[rax]`): the helper takes the string by value and the class has a declared move
  constructor nobody calls, so the copy is elided (0x140C284F0).
- **The default allocator's static, inlined twice**: without volatile the first copy has `lea rcx,[guard]` before the stores (0x140C284F0).
- **Growth of the game's arrays** with `cmovae rbx, half` over 1: it is still `n = cap + cap / 2; if (n < cap + 1) n = cap + 1;`, the compiler takes `cap` out (0x14063FCE0).
- **The register of a "handle has expired" flag** (`sete cl` where ours has `sete dl`, and the owner moved to r8 or r10 instead of the handle): the handle in a local of its
  own and the entry in the parameter's variable, `EntryRef* const pSound = pRef; Source*& pSource = reinterpret_cast<Source*&>(pRef);`, labelled as not original.
  Five sound engine functions came equal with it (0x140CD81B0, 0x140CD8D30, 0x140CD8FB0); in 0x140CD8E30 passing the handle to the virtual call was enough.
- **FMOD's handle lookup**: write `nHandle & 0xFFFF` at each use instead of a local for the serial (0x140CD81B0, 0x140CD8FB0, 0x140CFC4B0).
- **FMOD Ex is written as published**: `SystemI::validate`, then the member function; `getDriverInfo` calls `getNumDrivers` (0x140CFAC90, and that alone put the register saves
  where the image has them), `set3DListenerAttributes` keeps a listener struct (0x140CFAF80). The list search is a function of its own (0x140CFABA0). C++17 for `mov r8,[rax+90h]; call r8`.
- **A store that has to stay in front of the next load** (`mov [r15],r14; mov rdi,[r15+8]`): read the second member through a reference, `T* const& pHeld = pRep; T* const pOld = pHeld;` (0x140CD93C0).
- **make_shared's block**: the object in a union with an empty destructor, so the block's own deleting destructor stays the small one; allocation through a function with an early
  `return nullptr` gives `jne` over the null case, a class operator new marked noexcept gives `je` (0x140CD93C0, 0x140CDB160).
- **A use count dropped in a constructor** (`mov rsi,[rbx+88h]` right after it was zeroed): the shared pointer is assigned an empty one (`tShared = SharedPtr<void>();`), not reset (0x140CDB160).
- **EASTL's make_heap and sort_heap**: the source in 0x1403C74E0 is the pattern, with its buffer for the stack cookie (0x140CDBC90).
- **A save restored before two zero stores, not after them** (`mov rsi,[rsp+70h]; mov [rsp+78h],r12d`): the state read next is a plain int, not a std::atomic (0x140CD8800).
- **`lea eax,[rcx+3]` after a roll of 3 to 5** (`mov rax,rcx; shr rax,20h` before the multiplication): the range helper, `return nMin < nMax ? nMin + RollLimited(pSeed, nMax - nMin)
  : nMin;` called with (3, 6), not `roll % 3 + 3` (0x1404A5C30, 0x1404A41A0, 0x14044C750).
- **Monster AI state read before the distance is copied**: `const int nState = pAiControl->dwAiParam[0]; const int nDistance = nSeenDistance;`, the seen distance being the variable
  whose address the target search takes (0x14044C750). If the search is on one path only, start with `int nSeenDistance = nDistance;` and copy it back after (0x1404AD3A0).
- **A nested choice that ends in a switch** (`mov ebp,2; ... jmp case`): write the choice as one flat chain, `if (bCombat && roll > a) nState = 3; else if (bCombat) ...`; the
  compiler threads the jumps (0x1404AA540).
- **`lea edx,[r8+5Ah]; jne; lea edx,[r8+5Bh]`** before one call: two calls, the unequal case first, `if (n != 2) f(pUnit, 90, 0); else f(pUnit, 91, 0);` (0x14044D170).
- **Two stores of constants merged into one quadword sit at the second field's place** in the source order: move the fields that lie next to each other together and try the rest (0x1404624E0).
- **`mov byte [q+31h],1` stays before `mov byte [q+13h],2` in one arm where ours hoists the second store above the test**: the first field belongs to a record of its own, reached
  through a cast pointer into the outer one (0x14044E6D0).

## Monster AIs with several rolls (2r-ai7z, 2026-12-23)

- **A roll through the unit and one through a kept `pSeed` pick different registers further on**, though each compiles to the same instructions: in one function the original mixes them.
  When a chain of rolls sits in r9/r11 instead of r10/r11, change one roll at a time to `AI_RollPercentage(pUnit)` (0x140451B30: one roll fixed the next two).
- **"Skill A or skill B, 50/50"** has two forms: arguments set before the compare and two calls is `if (roll < 50) { UseSkill(A); return; } UseSkill(B); return;`; one call with
  `movzx eax; jmp` in each arm is `if / else`, then `return`. One function can hold both (0x140451B30).
- **A bonus held to 0..120 with `mov edx,78h; cmovg ecx,eax; cmp ecx,edx; cmovl edx,ecx`**: `n = n > 0 ? n : 0; int nBonus = 120; if (n < 120) nBonus = n;`. `?:`, std::min and std::clamp
  put the 120 in eax (0x140451B30).
- **A coin toss used as a parameter** (`SetAiParam(pUnit, 2, 0, (roll & 1) + 6)`): the toss is a local of its own before the call (0x1404A83D0, equal).
- The stored `best.cpp` of 0x140451B30 and 0x14040C4E0 is the one the judge measured closest, so it differs in a few helpers from what their NOTES.md call the candidate. In 0x140451B30
  the helpers RA to RH are leftovers of a search and unused: drop them, and use `AI_RollPercentage(pUnit)` for the roll against wAiParam[1] in the open block.

## Console commands, string streams, containers (2r-cx7a, 2026-12-23, eighth)

- **Walking a hash map** (0x141297200 and its family): `begin()` is `if (!ppBuckets) return end(); Iterator<Node> t(ppBuckets, ppBuckets + nBuckets); return t;`, the constructor ends with
  `if (!pNode) ++*this;`, and `operator++` is `if (pNode) pNode = pNode->pNext; if (!pNode) SkipEmpty();`. Where the node is read first, `if (pNode > (Node*)nullptr)` keeps the test.
- **The library's string stream on the stack** (virtual base): a `__declspec(novtable)` class that stores its own vtable through an inline `SetVtable()` in the buffer's initializer. A union around
  the stream takes it out of the /GS buffer class and so changes the order on the stack: needed in 0x141296CD0, wrong in 0x141063660.
- **Releasing a shared pointer**: `nUses.fetch_add(-1) == 1`, then `nWeaks.fetch_add(-1) + -1 == 0`, with `std::atomic<long>` counters: the second gives `lea eax, [r-1]; test eax, eax`.
- **A struct of 12 bytes passed by value** (`#pragma pack(push, 4)`, a pointer-sized number and an int) is built in its argument slot (0x141296CD0).
- **Fields of an array kept in registers across the String constructor or an array's destructor**: `__declspec(noalias)` on their declarations (0x141296830).
- **`shr eax, 2; test al, 1`**: `(bool)((nFlags >> 2) & 1)`.
- **Copying a range into new memory**: `CopyRange<T>(first, last, dest)` with `new (pDest) T(*pFirst)`, called from an `Assign(first, last)` member; reference counts through a helper that tests
  for null (0x140888FB0, 0x140557170).
- **A pair read again from memory after it was built**: a small array of pointers to it (`apPairs[2]`) that the lookup takes (0x14003A050).
- **A deleting destructor of a class with many members** (`// 0x<VA> thunk vdtor:<Class>`): one small member type per destroyed member, and a local copy of the pointer in the unique pointer's
  destructor (0x1410797A0).
- **A pool picked by size**: an inline member with an early `return` per size (0x1407ACD00). A table of slots behind a class with `operator[](unsigned int)` (0x140188130).
- `class id == n` with an unsigned id, `const int n = Remaining(pUnit);` before the compare, and the getter that tests the unit type, then its data, in two separate `if`s settled the last
  registers in 0x1401039D0 and 0x1400F79B0. Try C++14 and C++17 for each source.

## The game's quicksort: one template, about 30 instances (2r-8osc, 2026-12-23)

A function of 500 to 1,300 bytes that calls itself once, halves its third argument (`sar r, 1`) before that call, compares the range with
32 elements at the top and has an insertion sort at its end is the string library's sort (first, last, depth, comparison). `0x140CDB840` is the
plain example (median and heap sort are calls), `0x1407E2C00` the one with both inlined (calls of a median of three and of the heap step).
Matched from it: 0x1400E9270, 0x140177240, 0x14024FA80, 0x1403C6EB0, 0x1403C70E0, 0x140714760, 0x1408520B0, 0x1408522D0, 0x140862DF0, 0x1409A8950,
0x140AF7DA0, 0x140AFA650. Copy the source, change the entry type and the comparison. What decides the bytes:

- **The four running pointers are set before the median is found**, so they live across that call in saved registers. Declared after it, everything shifts.
- **`mov rcx, r12; add r12, n` before the swap with the left equal end**: `Swap(*Next(pLeftEqual), *pLeft)` with an inline `Next` (or a local copy, then the
  increment, then the swap). Where the original reads through `[r12]` and adds later: `Swap(*pLeftEqual++, *pLeft)` (0x1409A8950).
- **The pivot**: `T* const pPivot = pLast - 1` in most; when the original addresses it from the end again after the median, write `pLast[-1]` and `pLast - 1` each time.
- **A swap that goes field by field** (`movzx`/`mov` pairs, no 8-byte `mov`): the entry is a pair; swap its members one after the other (0x14024FA80, 0x1408522D0).
- **Registers of a swapped 4- or 8-byte value the other way round**: `typedef int Entry` against `struct Entry { int n; }`. Both occur (0x140177240 is the plain int,
  0x140714760 the struct). The same for a string compare's two characters: a one-member struct for each first read (0x1407E2C00, 0x1407E3B30).
- **The insertion sort's copy of a comparison with members**: the copy comes after the test for an empty range, so that test is outside: `else { if (pLast > pFirst) InsertionSort(...); }` (0x1409A8950).
- **`lea r9, [the compare function]` at the recursion while the body calls that function directly**: the comparison is a function pointer that link-time code generation
  resolved. The original still stores the unused argument in its home slot; 0x140714760 shows a labelled way to get that store, without which every stack slot moves.
- `if (pLast > pFirst)` and not `pFirst < pLast` ahead of the insertion sort.
- **The same key loaded again for every comparison, no reuse between two tests in a row**: the comparison takes its entries by value (0x1404CFD30, 0x140472850).
- **Entries that are counted or owning pointers** (0x140862B20, 0x140620D20): moves in the insertion sort and the heap, raw pointer swaps in the partition. A heap loop
  that lowers the hole before it destroys the value: `if (nHole-- == 0) break;`.
- **Last registers wrong everywhere**: hold the pivot pointer, or the old pointer in the entry's destructor, in a one-member struct (0x140472850, 0x140620D20, labelled).
- The same library's merge sort (four calls of itself, a merge function, an insertion sort for 32 or fewer) is 0x14047E9E0.
- **Open, all of this template**: 0x1400795B0, 0x1400F2910, 0x14059FEF0, 0x140748A60, 0x1407CB9A0, 0x1408A4100, 0x140AEEA00, 0x140C95130, 0x140CA4A10, 0x141462060.

## Taking registers and layout from the shape of small things (2r-8osc, 2026-12-23, sixth)

- **`if (a || b) return false;` with a by-value argument to destroy, laid out at the end of the function**, where the original has it first: write two ifs, `if (!a) return false; if (!b) return false;` (0x140CD7240).
- **`mov rbx, rsi` for "no count" beside a `lock cmpxchg` loop**: the temporary takes the count first and clears it when the last user is gone; then the object is read only if a count is left (0x140CD7240).
- **A pointer stored before the old one is read**: read the old one through `T* const* const pp = &p;` (0x140CD7240, as in 0x140170660).
- **An 80-byte entry cleared with five `movups` and then given only its string's pointer and capacity**: `new (memset(p, 0, sizeof(T))) T`, and a string constructor that sets only those two (0x140CD4E50).
- **`cmp rcx, r8; je` right after a search loop that already knows the answer**: the end is written out again (`p != list.pData + list.nCount`), not kept in a local (0x140CD5650).
- **Two calls that differ in one constant and share their tail**: when ours becomes one call with `setne`, let one of them test its result (`if (r != 0) return r; return 0;`) (0x140CD5E00).
- **A global read between two groups of stores to an object**: the first group in an inline member that also reads the global and returns it (0x140CFAA10).
- **`jne` to the loop's end against `jne` over the call**: `continue;` against an `if` around it. An aligned listing hides this, since it drops branch targets (0x140CD5180).
- **A slot of the stack shared by three small locals**, which our compiler keeps apart: one union for them (0x140CD5180).
- **Both vtable stores of a stream's destructor stay** (`mov [rsp+rcx+30h], rax`, then `mov [base], rax`) though the stream is dead: ours drops the last one when the stream's scope ends before the
  function does. Build it in raw storage at function scope, `alignas(16) char aRoom[sizeof(Stream)]` with placement new, and call its destructor by hand (0x1412A21E0 with alignas(8), 0x1412ABD90). No
  volatile. Where the stream lives until the end of the function, a plain struct around it is enough and also puts the String's test behind the stores (0x1412DC990).
- **A register that the prologue saves and nothing uses, and parameters kept only on the stack** (0x1412BAE90, a logger's constructor): `pRegistry->Add(this)` went through an inline member of the
  base class (`Listen()`). The pointer to the base object was a value of its own there. That one change fixed every register of 2,148 bytes.
- **The address of a member kept in r13 across a loop** (`lea r13, [r14+88h]` ... `mov [r13], rbx; mov [r13+8], r12`): the member's class holds three plain fields that its constructor sets one by one,
  not a nested class for the two sizes (0x140FC40F0).
- **A text's pointer read once and reused for the free, across calls that get the text's address**: the link knew that they don't change it. Read it into a local before the calls and free that local
  (0x1412ABD90, `LookupKey`).
- **A stack slot that a call's result shares with a later temporary**: the callee's body was known to the link. Define it in the unit, static and noinline (0x140E7C880; open for 0x141471200, which needs 0x14146A650).
- A constructor whose arguments go through `Make(const Args&...)` evaluates them in the other order than one with `Make(Args...)` (0x1412BAE90).
- (2r-l31k, 2026-12-23) **Client missile functions (D2Client/UNIT, 0x140117000..0x140130000) start with the class-id lookup**
  `test rcx, rcx; jne; xor r14b, r14b; mov edx, 0xffffffff; jmp`: write `unsigned char v; unsigned id; if (!p) { v = 0; id = ~0u; }
  else { v = p->nDataSet; id = p->dwClassId; }` and pass `(int)id` (0x140103C00, 0x14010DAF0, 0x14010DDE0, 0x14010E4B0). A ternary
  puts the non-null case first; `int` with `-1` gives `lea edx, [rcx-1]`. Exception: where the original loads `mov ebp, 0xffffffff`
  before the test and passes `mov edx, ebp`, the -1 is reused later (a castId default `p ? p->dwOwnerGUID : -1`): use `int` and -1 there
  (0x14010E150, 0x140106940). The callbacks that take (pMissile, pTarget) need the unused second parameter, or the spills land in the
  wrong home slots. Getters as early returns (`if (!u || u->dwUnitType != 3) return 0; d = u->pMissileData; if (!d) return 0;`),
  `SetElapsed(u, Remaining(u))` through a `MissileData(u)` helper, and no `#pragma function(ceilf)` (it stops the jump threading)
  matched 0x1400FEB30 and 0x1400F84C0 from older releases. 0x14010F610's body is inlined at the first failure of the split-missile
  functions and called at the later ones (0x14010DAF0).

## Monster AIs, second part (2r-ai7z, 2026-12-23)

- **A skill id tested as a word and read again on one path** (`movzx ecx,w; test cx,cx; js; ... movzx ecx,w; movzx r8d,b; movsx r9d,cx`): two calls in an if / else-if chain that share what
  follows. `int bUsed = 1; if (near) UseSkill(i); else if (roll) UseSkill(i); else bUsed = 0; if (bUsed) {...}`. One condition with `||`, or two full copies, keeps the id as an int
  (0x1404A5090, 0x1404A55B0, both equal).
- **Two "idle 10" ends that the original has once** and ours lays out twice: a `goto` to the last one from the inner block (0x14046B940, equal).
- **`mov eax,esi; cmp rax,rbp; cmovne esi,eax` on the null path of a target getter**: `if (!pPath) pTarget = nullptr; else pTarget = pPath->pTargetUnit; if (pTarget == pUnit) return nullptr;
  return pTarget;` (0x1404A5090).
- **A mode read once** (`mov r9d,[rax+0Ch]` used far below) is a local of its own; the type of the difficulty (byte, int, 64-bit) changes registers everywhere, so try all three before
  anything else (0x1404A55B0 needs the byte and rolls through the unit).
- **nDifficulty in ecx**: no solved AI has it. 0x1404A8F20, 0x1404A0CF0, 0x14044C190, 0x1404A7A90, 0x140466FD0 and 0x140447500 do, so they probably wait for one cause.

## Client UI small shapes (2r-l32k, 2026-12-23)

- **A range's top, `lea r8,[low+1]; cmp low,high; cmovl r8,high`**: `int nTop = nHigh; if (nLow >= nHigh) nTop = nLow + 1;`. The usual
  `nTop = nLow + 1; if (nLow < nHigh) nTop = nHigh;` gives `cmovge` with the two values in each other's registers (0x1401C75D0).
- **A short string built from a C string with one capacity store per arm** (`lea rax,[s+18h]; mov [s],rax; mov [s+8],0; mov byte [rax],0`,
  then in each arm `mov [s+10h], 8000000000000010h; call reserve`): one sequence, `n = *p ? strlen(p) : 0; nCapacity = ...; reserve(n);
  if (n) memcpy(...); pData[n] = 0; nSize = n;`. Two arms written out get their identical capacity stores hoisted (0x14008CD70).
- **A hash map walk whose skip loops end in `test node,node`** (0x140143380): Begin() computes the end inside `if (ppBuckets)`, and
  `Next()` is `if (pNode) pNode = pNode->pNext; if (!pNode) SkipEmpty();`, with the loop on `it.pNode`.
- **`mov r11d,-1; test p,p; je; mov r11d,[p+8]`** for a unit id: `inline int GetUnitId(Unit* p) { int n = -1; if (p) n = p->nId; return n; }`.
  `p ? p->nId : -1` puts the -1 in a block of its own (0x14013D890, 0x14013BB60).
- **An address relative to the image base** (`lea rax,[rip-...]` to 0x140000000; `add rbx,rax`): `(char*)&__ImageBase + nOffset` with
  `extern "C" IMAGE_DOS_HEADER __ImageBase;` and the offset as `unsigned long long` (an `unsigned int` offset moves the registers),
  0x140073D70.
- **A quest bit test that reads `test byte [p+i],1` for state 0** while the other states load `g_dwBitMasks[n & 7]`: define the mask
  array in the unit with its initializer and marker, as 0x1403C8E20 does, so the compiler folds `g_dwBitMasks[0]` (0x140150170).
- **Two out-parameters whose scaled copies share their slots** (`[rsp+50h]` read, the scaled min stored to `[rsp+54h]`, the scaled max
  back into `[rsp+50h]`): `int nScaledMin = nMin * p / 128; nMin = nMax * p / 128;` and pass `&nScaledMin, &nMin`. Separate scaled
  locals, blocks or a helper all keep four slots (0x1401C6330).
- **`mov rcx,rax; xor eax,eax; test rcx,rcx; je` before an optional call** (the result defaults to null in rax): an inline helper
  `T* p = nullptr; if (pInventory) p = Get(pInventory); return p;` called with the first call's result. A ternary or an `if` in the
  caller tests rax directly (0x1401C36C0).
- **A rbx save in the rdx home slot (`mov [rsp+10h],rbx`) in a one-argument function**: give it an unused second parameter
  (0x140166450). Which home slots the saves take also follows the body: 0x1401C3BC0's `[rsp+18h]`/`[rsp+20h]` came from writing its
  item flag tests as four separate `if (ITEMS_CheckItemFlag(...)) return nullptr;` with a forceinline value-returning check.
- **A missile's speed set from its frame count** (0x14017A050, SkillDesc random missile): the D2R setter writes the short at unit+0x68 with
  `MINV(MAXV(n,0),0x7FFF)` macros (as 0x14017D1D0) and then announces the unit to the event registry (`sub_140244490()+0x168`), all inside
  `if (pRecord)`; an inline Min/Max pair narrows the last cmov to `cmovl ax,cx`. Write the clamp of the range as `range = range < 1 ? 1 : range;`:
  `if (range < 1) range = 1;` lets the compiler prove both operands positive and turns `cdq; idiv` into `xor edx,edx; div`.
- **`sar eax,8; sub eax,2; shl eax,8`** survives as `((x >> 8) - 2) * 256`; written with `<< 8` it folds to `and eax,0xFFFFFF00; sub eax,0x200`.
- **Two out-params in separate 8-byte slots** (`[rsp+30h]`, `[rsp+38h]`, the second reused by a later 8-byte event struct): declare them in a
  block that ends once they are copied into the spawn struct, with the struct declared before the block and cleared by `memset` inside it
  (a `= {}` assignment there makes a temporary).
- **A temporary passed by const reference, built from a by-value 8-byte argument at the top** (`mov rax,[arg8]; mov [rsp+48h],rax`
  before the null tests, then `lea r8,[rsp+48h]`): a small struct with a constructor, `const Ctx tContext(pArg);` as the first statement
  after the first early return (0x1401C6BA0). Passing the parameter's own address uses its home slot instead.
- **A by-value struct argument copied with `movaps`/`movdqa` onto itself**: make the callee's parameter `const T&` and pass a temporary
  (0x1401D9C10, an optional {value, bool} with a constructor). Reading the member the call also takes (`nMode`) into a local after the
  temporary is declared gives the image's argument order.
- **A 32-byte-buffer string built from each name of a list** (0x140143190, loop twin of 0x1401435C0): drop the constructor's first
  `capacity = ...` store and keep it only in the two arms, or the loop hoists it.
- **Unit id read before a list search's first null test** (`mov edx,[rbx]` before `test rcx,rcx`): `const int nUnitId = pUnit->nUnitId;`
  before the inline FindUnit (0x140073F70). The game-mode test `bt ecx,eax` with 0xA1 is `nMode == 0 || nMode == 5 || nMode == 7`.
- **0x1401C2990 overwrites its first stack argument** before reading it, so callers in the image don't store it: 0x1401C8E40 and
  0x1401C7020 wait on the table entry 0x1401C2990:4 (asked the verifier, Dec 24).

## Missile getters and the server missile helpers (2r-l39k, 2026-12-23)

- **Each missile getter reloads `pUnit->pMissileData`** (skill, then level, each with its own `mov rax,[rbx+10h]; test rax,rax`) when the
  getter is written `if (!pUnit || pUnit->dwUnitType != 3) return 0; D2MissileDataStrc* pData = pUnit->pMissileData; if (!pData) return 0;
  return pData->nSkill;`. The positive form `if (pUnit && type == 3) { ... }` lets ours load the data pointer once. This alone made
  0x1403A5480, 0x140399640 and 0x140399200 EQUAL; in 0x1403A14A0 it also fixed a register swap through the whole body.
- **`mov eax,[rax+48h]; and eax,8; je`** on a path's flags is `if (!pPath) return 0; return pPath->dwFlags & 8;` (verified 0x14039C410's
  PATH_HasEnteredNewSubtile); with it 0x140399640's frame came out right too.
- **Owner lookup with the null case first** (`test [rdx+128h],400h; jne call; xor r8,r8; jmp`): `return !(pUnit->secondaryFlags & 0x400) ?
  nullptr : sub_000000014032BC80(...)`; the `if (!...) return nullptr;` form puts the call first (0x1403A23D0, 0x140398FC0).
- **ceilf the compiler knows is pure** (data pointer reloaded after the call, type not): `#include <math.h>` and redeclare
  `extern "C" float __cdecl ceilf(float _X);   // 0x0000000141518C38` for the marker (0x140399200).
- Ring/fan helpers that fill a D2MissileStrc: compute owner, skill and level into locals before the memset when the original does
  (0x1403A23D0). The verified tree names: unit +0xE8 nOwnerType, +0xEC nOwnerId, +0x128 secondaryFlags, +0x12C dwOwnerGUID (the cast id),
  D2MissileStrc +0x68 castId, +0x70 nInitFunc, g_ringX/g_ringY at 0x1416307E0/0x1416303D0.

- **Missile "center" helpers that predate the getter lesson** (SrvDo10 BlizzardCenter 0x14039A7F0, SrvDo25 EruptionCenter
  0x14039CC20): the old best sources were 7 and 4 bytes off. Two changes made both EQUAL: the class id getter returning
  `!u ? 0xFFFFFFFF : (unsigned)u->classId` (gives `mov edx,-1`; `if(!u) return -1;` gives `lea edx,[rbx-1]`), and the
  early-return skill/level getters above. 0x14039A7F0 really tests `!row && row->sub < 0` (the original reads row+0x3A when
  row is null). Try the same two changes on other released missile helpers that stop at a `lea edx,[reg-1]`.
- **Area-damage missile hits are one family**: 0x1403A07F0 (matched) is a working template for 0x14039FEB0 (types, damage
  block, callback storage, `ApplyArea(..., OptionalArea())`). 0x140397910's second argument is dropped: pass `nullptr`.
  OR the result word before the hit flags where the original does. Drop declarations the unit does not call (an unused
  `SetStat` marker clashed with STATLIST_SetUnitStat).
- **A D2MissileStrc of 0x98 bytes** in the unit-search callback 0x1403A3980 (sibling of 0x1403A3350): `= {}` on an 0xA0
  block calls memset; 0x98 gives the original's nine movups plus one qword. Set `dwFlags = 0x20` before taking the
  owner into a local, or the flag store moves.
- **Home-slot order fixed by a local copy of a parameter** (0x1403AA5F0): `D2GameStrc* pLocalGame = pGame;` moved a
  local into rcx's home where the original has it. The target helper there is `path ? path->pTargetUnit : nullptr` with
  the `t == u` test outside, in its two uses.
- **Second round on these helpers (2r-l39k, 2026-12-24): nine more EQUAL by writing D2MOO's MissMode.cpp body cleanly** on the early-return
  getters instead of patching the released source (0x1403A2990, 0x1403A2B60, 0x1403A3F80, 0x14039D550, 0x14039B4F0, 0x14039E920, 0x14039C9E0,
  0x1403A52B0, 0x14039B380). What each still needed:
  - `// iblis: std:c++17` settled a pure register rotation (r12/r15 for r15/r13) in 0x14039B380. Try it on every missile unit that is
    off only by registers; it costs one compile.
  - **A thin inline wrapper that takes its numbers by `const int&`** around the create call makes the original's late copy
    (`mov r12d,r9d` of a missile id read much earlier) and puts the cast id on the stack (0x1403A52B0). By-value parameters gave neither.
  - Cast id: class id and cast id getters both returning `int` with `-1` share one register for the -1 (0x14039B380). `unsigned` in one of
    them loads it twice. Saving and restoring it: `UNITS_GetCastId(p)`, `UNITS_SetCastId(p, n)` around the call, each with its null
    test, not one `if (!p)` around both (keeps `mov rdx,<unit>` where the other form passes a zero).
  - Position getters without `D2_ASSERT(pUnit)` where the original goes on using the missile with no null test (0x1403A52B0); with
    it where a folded test is needed (0x14039C9E0).
  - `const short& n = pRecord->nHitSubMissile[0];` as a local reference sinks the `movsx` to its use (0x1403A3F80).
  - `mov eax,2; jmp` laid out after the `ret`: two separate `return sub_0000000140399200(...)` statements (0x14039B4F0).
  - A second `cmp type,3` after a null field pointer: the target getters return a pointer to the field, and the value getter tests that
    pointer; one tests the type through `UNITS_GetUnitType(pUnit)`, the other directly (0x14039E920).
  - `UNITS_GetUnitType(pOwner), UNITS_GetUnitId(pOwner)` in the AllocState call (0x1403A2B60).
- **A dropped register argument in a call that also passes something on the stack still moves our code**, whatever value is passed: the
  setup counts while the compiler schedules. Seven to ten bytes are left in 0x140399820 (callee 0x140399640), 0x14039FA70 and 0x14039F620
  (0x140397910), 0x1403A2DD0 (0x1403BD1C0). All else in them is equal. tools/regargs.py on lane24-left-out refuses these ("takes a later
  argument on the stack"), so they wait for a version of it that handles such calls; don't spend variants on them.
**More from the larger missile functions (2r-l39k, 2026-12-24)**
- `MISSILE_SetFlags(p, MISSILE_GetFlags(p) | 4)` through the two getters gives `mov ecx; or; mov`; a plain `|=` doesn't (0x14039A5E0).
- D2MissileStrc with member initialisers (+0x78, +0x8C, +0x90) followed by a memset, and the params declared after the record test (0x14039A5E0). The order in
  which the params are assigned decides the stores: nMissile right before nTargetX in 0x140399CF0.
- SUNIT_IsDead switches on `UNITS_GetUnitType(pUnit)` and ends with `if (flags & 0x4000000) return 1; return 0;` (0x140399F20).
- 0x14039BAA0: the range formula sits in an inline helper that looks up the owner itself (game, missile, calc, class id, level).
- Parameters by `const int&` move an argument's evaluation: before the setter's own type test (0x14039EF70), or right to left in the create wrapper (0x1403A9DA0).
- 0x14039EF70: with everything else right, two stores addressed from the wrong base register (`[rdi+4]` for `[rbx+2Ch]`) went away with one empty loop
  (`for (int nOnce = 1; nOnce; --nOnce) {}`) at the start of the inlined TargetY pointer getter. Try one loop at every statement of the helpers and the body by machine
  once only registers, bases or operand order are left.
## Missile functions, third round: callbacks, area damage and hit lists (2r-l39k, 2026-12-24)

- **Unused parameters show in the home slots** (0x1403FF9B0, 876 bytes): everything right but the stack places, with a local in the frame that ours keeps in a home slot. The original had only r9's home left for locals, so
  the function has a third parameter that it never reads (`Unit* pTarget`, as every missile hit callback has). Adding it moved 20 instructions into place at once. Look at which homes hold locals before anything else.
- **Early checks nested, not returned** (same function): `if (nLevel > 0) { ...; if (nLevel < pTables->nLevels) { ... } } return 1;` gives registers saved late (rsi, rdi, then r12, then rbp and r14) with every exit through one
  `return 1`. With `return 1;` in each check all of them are pushed at the top.
- **A found entry compared with the end again after the loop** (`cmp rbx, rcx; je`): the end as `Entry* const& pEnd = v.end();`. As a plain local our compiler jumps from the loop straight to the found case.
- **`mov edx, -1` for a missing unit's class id, ours `lea edx, [reg-1]`**: the getter returns `unsigned int` (0x1403AA060, 0x1403A25D0, 0x1403A6030). `unsigned int` for a -1 field of a default entry also gives it a store of its own.
- **`movzx eax, byte ptr [x]; and eax, 8; jne`, ours `test byte ptr [x], 8`**: the inlined test returns `int` (`return pRecord ? pRecord->nFlags & 8 : 0;`), not `bool` (0x1403A6030).
- **A missile's hit list** is at +0x50 of its data: two ints (a point, or a unit's id and type), a format byte at +0x58 (1 point, 2 unit; 0 none), then range, flags and a collision mask. 0x140293FE0 gives its point, 0x140396F30 its
  unit, 0x140396FF0 hands each unit it touches to a callback (vtable word and 0x408 bytes, `alignas(16)`, capture written first). The sources of 0x140396FF0, 0x14039D290 and 0x1403AA060 have the callback, the unit list (78 in
  place) and the damage struct ready to copy.
- **A result that the original keeps partly in r11 and partly on the stack** (`mov r11, rax; mov [rsp+50h], rax; ...; sub edx, [rsp+54h]; sub ecx, r11d`): the subtraction in a `[&]` lambda with one empty loop in it (0x1403ACD70,
  open). The callee's body as `static __declspec(noinline)` lets r11 live across the second call.
- **A type or id that ours replaces by the constant it was just compared with** (`mov [rsp+34h], 3`, original `mov [rsp+44h], edx`): the unit pointer is captured by reference in a lambda (`[&]`) somewhere in the function.
- **DATATBLS_ApplyRatio** with `const int&` for multiplier and divisor, and the maximum as `a >= b ? a : b`, solved 0x1403A7AF0. Tried over the 43 released sources that have the ratio, it changes only 0x140338B40 (45 to 39
  instructions off); in the others the helper's form isn't what differs.
**Missile packets: lambdas, repeated getters and flags (2r-l39k, 2026-12-24)**

- **The original takes addresses of its parameters' home and stack slots, ours copies them to new locals at the top** (0x1403A1210, 644 bytes, from many off to equal at once): a real `[&]` lambda captures the parameters. Where the
  lambda's body is a function of its own with a named closure, create `const auto fnCaptures = [&]() { return Builder{ tPacket, nBatch, ppMissiles, pSource, pTarget }; };` and call the body through
  `reinterpret_cast<const Builder&>(fnCaptures)`.
- **A constructor called per element of a local array**: declare it in the struct with its marker on the member (`Entry();   // 0x...`). The same works for `void operator()(...) const;   // 0x...`.
- **Three getters in a row that test the unit's type** (0x1403A14A0): try each getter's form apart, not one form for all. What decides: `if (!(type == 3)) return 0; int nValue = 0; if (pData) nValue = ...; return nValue;` gives
  `mov eax, zero` before the test and a second zero for the early exits; the unit's type stays in a register only when one of the getters reads it through the inlined `UNITS_GetUnitType` (`if (!p) return 6; return type;`);
  `return pData ? &pData->nField : nullptr` in the nested form gives a `cmov` that the direct returns don't.
- **A flag that ours keeps in the shared zero register**: as the only member of a small struct with a default value (`struct TownFlag { int bInTown = 0; };`) it gets a register of its own (0x1403AD180, 25 to 7 bytes off).
- **A reloaded pointer tested again** (`rpTarget` read once per use): `if (rpTarget) { id = GetId(rpTarget); type = GetType(rpTarget); } else { id = 0xFFFFFFFF; type = 6; }`.
- When many registers are renamed, rank the variants with register names masked first: the right shape shows long before the registers fall into place.
**Missile functions, fourth round (2r-l39k, 2026-12-25; 0x1403AAEA0, 0x1403AA890, 0x140398BD0, 0x1403A4DB0)**
- **-1 defaults share a register with other -1s in ours**: declare the small getters `UNITS_GetClassId` and `UNITS_GetCastId` as `unsigned int` with `return -1;`. The constants then get their own registers (0x1403AA890 went from 16 instructions off to equal).
  Name level, missile id, `const int nCalc` and owner as locals in that order before the formula call.
- **`D2DamageStrc` (0x180)**: head and tail are plain structs that the constructor clears (`D2DamageStrc() : D2DamageHeadStrc{}, tTail{} {}`), the list and the callback construct themselves. With `// iblis: std:c++17` and the list's allocation
  pointer read through a one-member struct, `const DamageAllocationRef t = { pData };`, two swapped registers come right (0x1403A4DB0). In some functions head and tail stay uncleared.
- **A /GS buffer on the wrong side of a struct**: `void* aStorage[0x81]` and not `char aStorage[0x408]` (0x1403AAEA0). A 12-byte object that the callee fills gets the original's slot as `long long aWhere[2]` (0x1403AA890).
- **`mov r8, a; cmove r8, b`**: `T* p = a; if (!a) p = b;`. **`cmovs` that stores back to the parameter's home**: `n = n < 0 ? 0 : n;` on the parameter itself (0x140398BD0). The operand order of a `lea` for a sum turns when one side comes from a struct.
- **A new cast id**: `if (!pGame) return ~0u; const unsigned n = pGame->nCounter; const unsigned nId = n == 0x7FFFFFFEu ? 1 : n + 1;` with an unsigned field.
- **`cond; jne L; test b; je end; jmp call; L: test b; jne call; send; call:`** is `if (cond || b) { if (!b) Send(); Call(); }` (0x1403ADB20).
- **`mov edx, [unit]; cmp edx, 3` with the data pointer in rcx, ours the other way round**: test the type through `UNITS_GetType(p)`, whose null answer is 6, and not `p && p->dwUnitType == 3` (0x1403A3B70).
- **A flag pointer kept in a register (`lea rsi, [unit+124h]`)**: a getter that returns `const unsigned int*` after a null check, for reads and for the write (0x1403ADB20).

## Quest callbacks that start or join a game, party screen, portals (2r-l39k, 2026-12-25)

- **Callback 13 (player started game) and 14 (player joined game)**: this build puts a loop over the three difficulties in front of the 1.14d body
  that takes the quest's items (`QUESTS_DeleteItemEx` with the difficulty as its optional byte). Loop first, then the Iblis-Codex body as it is, and
  an object with an empty destructor in scope for the order of the assert blocks. These matched this way, most on the first or second compile:
  0x1403B1500, 0x1403B2830, 0x1403CB450, 0x1403CED60, 0x1403EA100, 0x1403EC820, 0x1403EFEF0, 0x1403F1760, 0x1403F1AB0. Copy the header of 0x1403B1500.
  - The optional byte: an inline helper with the struct as its own local (`D2OptionalByteStrc t(nDifficulty); QUESTS_DeleteItemEx(..., &t);`). A delete
    without a difficulty needs a helper of its own too, or the saved registers move.
  - The player's flags of the current difficulty: assert the player and its type, then `pPlayer->pPlayerData->pQuestFlags[pGame->nSlot]` in one expression.
- **A constant argument that ours copies from the compare (`mov r8d, ecx` for `movzx r8d, di`)**: only one of the calls has the constant. Pick the
  message index in a variable, `if (a && !b) n = 3; else if (c) { ...; return; } else n = 2;`, and call once after it (0x1403F0A50).
- **An inventory loop whose rbx is restored right after it**: `if (p) { do { ... } while (p); }`, and an assert on the item in the "next item" getter (0x1403C27B0).
- **An item's page**: `if (type == 4) { if (!pItemData) return 0xFF; return pItemData->nInvPage; } return 0xFF;` returning int; the body location the same way as unsigned char.
- **`sub_0000000140333350` never reads its game**: pass nullptr where the image sets no rcx (0x1403BDEF0, as in 0x1403BE070).
- **A 64-bit counter beside a 32-bit one in a loop that fills an array**: one `int nItems` used as the index and in the condition; two variables don't match (0x1403BF7F0).
- **A portal comes back in the room's variable**: `D2GAME_CreatePortalObject` gets the address of the same local that held the free room (0x1403D0020).

## Reading the Debug program first: spawn, explosion and missile functions (2r-l39k, 2026-12-25)

The Debug program of 91923 inlines nothing, so it shows every helper, its null checks and the order of the locals. With it, functions of 850 to 2,240 bytes in MonsterUnique.cpp and MonsterSpawn.cpp
matched in one to five compiles. How to work with it:

- No 7z here: join the parts and unpack them with Python's `py7zr`. `tools/debugdis.py VA` finds the twin; without a pairing, look for it through pointer tables (the neighbouring slots), through source-file asserts, or
  through the Debug twin of a caller, whose calls come in the same order.
- Write each helper exactly as the listing has it: `if (!p) return 0; ...`, `x ? 0 : 1`, a local for every value that Debug stores before a call. Values that Debug computes before the call and the release computes later are
  still locals. `mov eax,[off]; mov ecx,[x]; add ecx,eax; mov eax,ecx; mov [x],eax` is `x += off`.
- **BC_ASSERT leaves nothing in the release, but a real assert (a call with text, file and line) does**, even when it can never fire: `D2_ASSERT(pCoords)` in `DUNGEON_GetRoomCoordinates` on `&tCoords` keeps the struct in memory
  (`mov edx,[rbp-2Dh]`), while without it the compiler reads it as two 8-byte halves (`mov r9, qword; shr r8, 20h`) (0x1403E3D80).
- **A callee that gets the address of locals: put its matched body in the unit as `static __declspec(noinline)`** with its marker. The locals live in registers again after the call, share their slots with later ones and the frame
  shrinks by 16 bytes (0x1403E3D80 with 0x1403E51F0).
- **A dropped register argument that moves the setups of the others**: pass `nullptr`, not the real value. The load of the real value changed the order of `lea r8` and `mov rdx`; `xor ecx, ecx` doesn't.
- **Four rolls in a row on one seed** (0x1403E3D80): the 64-bit product with `>> 32` (high half stored first). Whether the helper returns the value or reads the low half back from the seed decides the order of the last two stores, and
  it may differ per roll. `if (roll & 1)` through a helper that returns `bool` gives `test dl, 1` and `and dl, 1`; an `int` keeps a copy.
- **A cast counter reached through a reference** (`const unsigned int& nCounter = pGame->nSkillUseCounter; n = nCounter == 0x7FFFFFFE ? 1 : nCounter + 1;`) puts the game in the last saved register (0x1403DEAC0).
- **`UNITS_GetClassId` with one shared -1** (`mov esi, -1; mov eax, esi`): `unsigned int n = -1; if (p) n = p->dwClassId; return n;` (0x1403DEAC0).
- **A table getter whose null path stands first** (`ja; mov eax, 0BCh; jmp`): early returns (`if (id >= count) return nullptr; return &p[id];`), not a nested if (0x1403DCFE0).
- **Zeroes passed for dropped stack arguments take the zero register away from what follows**: for shaping only, compile with uninitialised stand-ins and look at the rest; put the zeroes back before you submit (0x1403DEAC0).
- **`const int n = (a ? 0 : 1) + (b ? 0 : 1) + (c ? 0 : 1); if (n > 0)`** keeps three tests in their order (0x1403CFB40).
- **Bit masks from the constant table**: `static const int g_aMasks[]` with its values in the source gives `test byte, 80h` as the link did; an immediate 0x80 gives `cmp; jl` (0x1403E1120).
- **`__FILE__, line` as arguments nobody reads** let the pass for dropped stack arguments run on 0x1403612D0.
## Lane 39b, Dec 27 to 29 (monster modifiers, player trade)

- `// iblis: std:c++17` for units whose containers call `Alloc(size, 16)`.
- A constant table of the same source file: define the real table in the unit, `__declspec(selectany) extern const T g_X[N] = {...};` with its address line above it. The compiler then folds sums and moves loads past stores as the original does (0x1403E0870, 0x1403D9360).
- Function tables are the quickest way to Debug twins: pair a whole table of code pointers in both programs. The unique modifier table is 0x141574260 in Release and 0x1499CFDD0 in Debug, 45 entries.
- `CheckTypeFlag` written `if (flags & n) return true; return false;` gives separate jumps per path; with `? true : false` you get a shifted bit.
- `const int nLast = Count(nVersion) - 1;` ahead of the clamp changes the register of the clamped value (0x1403D9AB0, not equal yet).
- 0x14032BC10 leaves r8, r9 and r10 alone: when the original keeps a value in one of them across that call, define its body as `static __declspec(noinline)` in the unit (0x1403C5CE0, 0x1403C5910).
- A size used twice (`movzx r10d` then `lea rsi, [r10*8]`): keep it in a local `const unsigned long long nBytes` and write both uses from it (0x1403C5CE0).
- Stores into a new packet that come out in an order no assignment order gives: build a const local with braces and assign it whole, `*pRequest = tRequest;` (0x1403C5910).
- A flag word that is stored and then tested: `const unsigned int dwFlags = p->dwFlags = F(...);` (0x1403C5910).
- PlrTrade.cpp: Debug 140DB70E0 = Release 0x1403C2E30, 140DB8080 = 0x1403C3300, 140DB8910 = 0x1403C3E30, 140DB8C70 = 0x1403C40C0, 140DBB010 = 0x1403C5CE0. The trade record is a client's +0x6B8.
- Scope guards with rollback lambdas (0x1403C40C0): the destructor is `if (bActive) { fn(); bActive = false; }`. With only `fn();` the return value is zeroed before the last rollback and two registers swap.
- An array's `push_back` of a 16-byte struct that must copy from the stack (`movups`) after its fields were just stored: copy through pointers to `struct { unsigned long long a, b; }` taken at the top of the function; any typed copy lets the compiler forward the fields (0x1403C34B0).
- The empty loop `for (int nOnce = 1; nOnce; --nOnce) {}` at the start of an inlined constructor puts the loads and zeroes ahead of the stores (first seen in 0x14030A5B0, again in 0x1403C34B0).
- `push_back(int(p->nId))` binds to the member itself; `const int nId = p->nId; push_back(nId);` gives the copy on the stack.

## Curse skills, bone armor, psychic hammer (2r-l39k, 2026-12-30)

- **Two `cmov`s of one compare, `mov ebx, 0; sub eax, d; cmp edi, d; cmovg ebx, eax`**, where ours subtracts in a copy: the getter's result goes into a `const` of its own, `const int nFirst = Get(..); int nValue = nFirst; if (nFirst > 0)`, and both
  are written `nValue <= nDamage ? 0 : nValue - nDamage` and `nValue <= nDamage ? nDamage - nValue : 0` (0x140415B00).
- **A six-turn loop with a 32-bit counter that ends in `jl`/`jge`, a walking pointer for two arrays 0x18 apart and `mov r8d, [diff + ptr]` with the difference on the stack**: an `int` index gives a 64-bit counter, an `unsigned int` one gives `jb`.
  Walk pointers instead: `int* pValue = tArg.nAuraStatCalc; ... for (int i = 0; i < 6; ++i, ++pRecordStat, ++pValue, ++pRecordCalc) { pValue[-6] = ..; *pValue = Calc(*pRecordCalc) }` (0x140410790). If the difference comes out 0x18 off, start
  the other pointer the same six places on (`pRecordCalc = p->dwAuraStatCalc + 6`, read `[-6]`, 0x14040FAC0).
- **The two `lea`s of such a loop in the wrong order**: the pointer read first in the loop is set up first. Step the record's own pointer by the element size and read its member, `pWalk->wAuraStat[0]`, and that `lea` comes second (0x14040FAC0).
- **`mov ebx, [flag]` at the loop's end and `cmovne ebx, 1; mov [flag], ebx` inside**: `int bUpdate = tArg.bFlag;` as the first line of the loop body, set, then written back (0x14040FAC0).
- **A struct that is needed by one part only, with the stack slots of the parts before it shared**: put the struct and everything after it in a block of its own (0x14040FAC0).
- **The game pointer and another parameter have their saved registers swapped**: send one of the calls that takes `pGame->nItemsTxtVersion` through a small inline helper with the version as a byte parameter, and copy the last argument into a local
  just before the call in the loop (0x14040FAC0).
- **SUNIT_GetTargetUnit has a path getter of its own**: `D2UnitStrc* pTarget = PATH_GetTarget(pUnit->pDynamicPath); if (pTarget == pUnit) return nullptr; return pTarget;` with `PATH_GetTarget` testing the path for null. It gives one register for path
  and target and one shared null exit (0x1403FC180, 0x140412E70).
- **min of max**: `D2_Min(nLevel > 1 ? nLevel : 1, nMax)` through reference templates differs from the plain `(n > 1 ? n : 1) < m ? (n > 1 ? n : 1) : m`; the plain one gave the two bare `cmov`s (0x1403FC180).
- **An unused parameter that keeps a home slot ours doesn't have**: read it into a value that nothing uses, `const T* pUnused = pParam; pUnused;`, which frees the slot. An optional's constructor sets the flag first and the value in its body (0x1403C2E30).
- **`std::none_of` with a by-reference lambda, and a parameter boxed in a one-member class**; copy the captured parameter to a local first inside the lambda (0x1403C53B0).
- **A stack argument loaded early**: declare the last one `long long` and narrow it into a local at the top (0x1403E1580).
- **One register for the `-1` of both the unit id and the class id getters**: both return `unsigned int` and `-1` (0x140396C90).
- **The unit moved into `rcx` before a client getter's type test**: `if (UNITS_GetUnitType(pUnit) != 0) return nullptr;` (0x140395750).
- **A 2-D `extern` array isn't tied to its marker**: use a struct with an inner array. DATATBLS getters used twice want `__forceinline` (0x140423860).

## Sweeps over old near misses: shifted offsets, noalias, a callee's body (2r-l39k, 2026-12-30)

- **The same three repairs over all stored near misses solved a handful in minutes**: a pad changed by the offset difference that the two listings show (0x140C3DB40: a member less; 0x14040BC90: 0x38 less in the tables), `__declspec(noalias)` on
  the one callee that gets the address of a local (0x1403D8060, 0x140424D50, 0x140412E70), and `contrib/splice_callees.py` with one body at a time instead of all at once (0x1403CB250 with 0x1400DD5D0 alone).
- **Coordinates stored one by one**: `Coord t; t.x = GetX(p); t.y = GetY(p);` plus `noalias` on the callee that gets `&t`. Without it the store of x makes the compiler read the unit's type again for y (0x140424D50).
- **A result struct bound to a const reference** (`const Point& tSize = pWidget->GetSize();`), the other members of the next argument stored right after that call, `noalias` on what gets their address (0x140C7B8C0).
- **A type test through the getter** (`UNITS_GetUnitType(p) != 1`) instead of the field changes a jump's target (0x140412E70).
- **An old source's text argument**: 91923 passes a real text (`"[INTERNAL] Failed agent request"`) where the older build passed the empty one (0x1412DDA60).
### Lane 39k, Dec 30: what solved the last thirteen (a function is easiest when a neighbour of the same class is already matched)
- **A global reloaded after every store through a parameter, where the original keeps it in a register**: the link saw that nobody takes its address.
  Declare it `static T* g_...;` in the unit (0x1401D8830: 98 differing lines to 7 with that alone). Reloads after calls stay as in the original.
- **Two messages (or other temporaries) in different stack slots although each is dead before the next**: no destructor and no inner scope; declare both in
  the function's body, build each by an inlined constructor and free each by hand (0x1401D8B30).
- **A point returned in one register with `and rax, 0xffffffff00000000; or rax, rcx`**: pack it by hand, `x | (y << 32)`, and return the 64-bit value seen as a point (0x1401D8830).
- **A callee that takes the address of a local and keeps no pointer**: put its verified body in the unit (`static __declspec(noinline)`); the dead stores after the call then go (0x1401D8830).
- **`return p ? p->x : d;` against `if (!p) return d; return p->x;`** in an inlined getter decides register swaps and block layout; try both for every getter (0x1403675E0, 0x140323250).
- **A loop over an array by index can be a pointer loop**: `++i, ++pp` with its own pointer, set inside `if (n > 0)` when the load sits after the count test (0x1402E9950).
- **Constant tables** (masks, ratios) belong in the unit as `const`; two tables the link folded to one address need two arrays (0x14035F3C0).
- **`x % n` rolls**: a result variable set to 0 first, then the roll inside `if (nMax > 0)`, gives the original's store order (0x140323250).
- **A virtual call through a loaded pointer** (`mov r9,[r8+8]; call r9`): take the slot into a local function pointer first (0x1401D7DE0).
- **A new object cleared field by field**: memset, or assignments in an inlined constructor called on the raw memory; placement new adds a null check.
- **A child vector scanned from `mov rcx, [this]` after a store to another member**: pass the vector, not the owner, to the inlined loop (0x1401D8B30).

## Monster behaviour functions: rolls, seeds and small layout switches (2r-l39k, 2026-12-30)

- **The game's limited roll, exact**: `if (nMax <= 0) return 0; if (((unsigned int)nMax - 1) & nMax) return SEED_Roll(pSeed) % nMax; return SEED_Roll(pSeed) & (nMax - 1);` as a `__forceinline int`, where
  `SEED_Roll` writes high, then low, through `*(unsigned int*)((char*)&nSeed + 4)` and `+ 0` and returns `pSeed->nLowSeed`. The unsigned test and the signed mask keep the two `lea r, [n-1]` apart. Every
  percentage of a monster's think function goes through it with 100, and the coin of the random path type with 256 (0x140451B30, 0x1404476B0, 0x140453480).
- **One roll of several in other registers than the original's** (0x140451B30, 2,711 bytes, stuck at 57 lines): the roll inside an inlined walk helper took `&pUnit->pSeed`; written with the function's own
  `pSeed` at that one place, all of it fell into place.
- **`mov rX, [target]; mov rY, [target+8]` with the second load after the next constant**: an inline helper that takes the target and reads `pTarget ? pTarget->dwUnitType : 6` and
  `pTarget ? pTarget->dwUnitId : -1` into two locals, not the fields in the argument list (0x14036A470).
- **A skill or list search that the original enters by a jump to its test**: after `p = pInfo->pFirst;` a null test of its own, `if (!p) return nullptr;`, before `while (p) { ... }` (0x14036A470).
- **A pointer to the member vector first, then the value**: `PetStates* pStates = &pElement->tStates; const int nId = p->nState; Push(pStates, nId);` gives `lea rdi, [rax+8]` before the loads of the vector;
  with the address in the argument list the first loads go through rax (0x14046E440).
- **A list by one state or another**: `pList = Find(first); if (!pList) pList = Find(second); return pList;`, where Find's loop returns inside and nullptr at its end (0x140286DF0).
- **`mov eax, -1` instead of a register that already holds it**: `if (!pUnit) return 0xFFFFFFFFu;` as an early return in an `unsigned int` getter (0x1401D4F30).
- **remove_if and erase by hand**: remove_if with `pNext = pFirst + 1` before the test, then a separate source and target loop, with the end read once (0x14027A310).

## The skill level cap in plain source, and more on monster behaviour (2r-l39k, 2026-12-30)

- **The skill level cap needs no volatile** (`cmp r,[max]; jl; mov r,[max]`, table at +0x14E0). 0x14043F140 has it twice and came out equal, without `D2R/SkillLevel.h`, from the
  source the Debug build shows. All three parts matter:
  1. Min and Max are macros that name their arguments twice: `#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))`, `#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))`,
     `return D2_MIN(D2_MAX(nLevel, 0), DATATBLS_GetMaxLevel(UNITS_GetVersion(pUnit), 0));`
  2. The limit comes from a `__forceinline DATATBLS_GetMaxLevel(version, class)`, so the table getter's assert is there twice too. The original keeps the second one in places
     (`jl; dec cl; cmp cl,2; ja; mov r,[max]`): 0x140185280, 0x140306390, 0x140318D70, 0x1403532C0, 0x1403695F0, 0x14036C9D0, 0x1403FF640, 0x14043FD20, 0x140466510,
     0x140C1CE40, 0x140C517D0, 0x140C54310 are open and have it.
  3. The getter reads the limit through the table's `operator[]`, which returns a reference: `(*pTable)[0].aMaxLevels[nClass]` with `struct { Row* pRows; size_t nRows; }` at
     +0x14E0. With a plain `int*` the compiler reads the limit once and keeps it in a register.
- **An argument that is a constant beside a zero**: `xor edx,edx; mov r8d,-1` instead of `lea r8d,[rdx-1]` means the callee's parameter is `unsigned int` (0x14043F140).
- **Look for a spawn point** (0x14045E510): the Debug build's 0x140D8C3A0 is inlined whole; make it `__forceinline`, roll with the room's seed at +0xA0, take the room's eight ints at
  +0x80 by one struct copy. The behaviour's early exits must be nested (`if (near) { if (...) { ...; return; } if (...) { ... } } Idle(...)`) with one Idle at the end: with an Idle in
  every exit the game pointer keeps a register over the loop and everything moves.
- **`unsigned char` version passed on with no second `movzx`**: the record check takes a `short` id and tests `nId < 0` first, `if (nId < 0 || nId >= count) return -1;` (0x14045E510).
- **Finding an AI command** (Anya 0x14046B500, 0x14046AF10): get the AI control from its own inline getter with early returns; written out in the search, two registers change places.
- **Only the order of the cold blocks differs**: hold the thing in a small object whose destructor does the work (0x14046E440, `ScopeObject`).
- **A local whose address goes to a pure function stays in a register over the call** when that function is declared `__declspec(noalias)` and really is pure (0x1403BACE0, in 0x140465A10).
- **-1 kept in a register outside a loop**: `UNITS_GetClassId` as `unsigned int` with the early return `if (!pUnit) return 0xFFFFFFFFu;` (0x14046AAE0).
- **Stat lists searched by flag, null held as a register at the end of the loop**: a separate inline `FindFlag(pFirst, nFlag)`, called after two separate early returns (0x140461680).
## Lane 39k: the state check, look-ups through the list, function objects (2r-l39k, 2026-12-30)

- **The state check in its original shape** (tables +0x298, stat list flags +0x1C, bits +0xAF0, table bound, unit types 0/1/3) is two helpers, each with separate early returns:
  `STATLIST_CheckState(pStatList, nState) { if (!pStatList) return 0; if (pStatList->dwFlags >= 0) return 0; return pStatList->aStates[nState >> 5] & (1 << (nState & 31)); }` and
  `STATES_CheckState(pUnit, nState) { switch (UNITS_GetUnitType(pUnit)) { case 0: case 1: case 3: if (nState >= GetDataTables(pUnit->nVersion)->nStates) return 0; return STATLIST_CheckState(pUnit->pStatListEx, nState); } return 0; }`,
  with `UNITS_GetUnitType` returning 6 for null. It places the shared `xor eax,eax` right after the null list's test (0x14013EC10, 0x14041F970). `return (...) != 0;` fits other callers (0x140438AA0). Sources in the queue: 0x14013EC10.
- **A skill look-up goes through the list**: `SKILLLIST_GetSkill(pUnit->pSkills, nSkillId, nOwnerGUID)` with `if (!pSkills) return nullptr; for ...; return nullptr;`. The same loop written on `pUnit->pSkills` keeps a second null test
  or loses the `xor edx,edx` (0x1403D4660).
- **`UNITS_GetUnitType(pUnit)` with an `if (!pUnit) return 6;` line instead of the member read** gives the `mov rcx, rax; test rax, rax` copy of a just returned unit (0x1402C72B0).
- **A table version held in an `unsigned long long` local before the index is worked out** gives `movzx edx` early and `mov rax, rdx` at the look-up; the tables' getter takes it by `const unsigned char&` (0x1402CEF80).
- **Function objects made with std::bind** are vtable, function, bound arguments and one unused pointer (0x28 bytes); fill a separate `MinionBind` first and copy its arguments as a struct (0x1403DC960, 0x1403DAC10).
- **Getter with early returns plus a separate setter** (`PATHINFO_Set(GetPathInfo(pUnit), ...)`) keeps the pointer in rax (0x140453F10); a value stored through a pointer read before the call wants a helper `Set(p, f(...))` (0x14043D170).
- **`UNITS_IsDead(D2UnitStrc* const& pUnit)`** keeps a just returned pointer in rax (0x14036B580). `lea eax,[a+b]` operand order: put the offsets in a small coordinate struct (0x140386730). A mask pointer by reference decides an `or/and` loop's operands (0x1403FF640).
- **Old sources from build 95032 still have its layouts.** Offsets that moved: monster data +0x38 -> +0x30 (AI control), skill +0x44 -> +0x4C (owner), tables +0x2D0 -> +0x298, +0x11F0 -> +0x11B8, +0x1160 -> +0x1128, +0xF98 -> +0xF60,
  +0x258 -> +0x220, +0x15C0 -> +0x15A0, +0x1698 -> +0x1678, +0x1500 -> +0x14E0; stat list bits +0xB30 -> +0xAF0, item data +0x2A8 -> +0x278. Change the padding first: many of these are then a few lines off.
- **A list loop whose first test is a `jmp` to the bottom test** (`mov rbx,[rbx]; jmp L; ... L: test rbx,rbx; jne`), noted as impossible for 0x140248AB0: test the head by itself first, then `while`:
  `Node* p = pList->pFirst; if (!p) return nullptr; while (p) { if (...) return p; p = p->pNext; } return nullptr;`, in an inline helper (`__forceinline` where the function is nothing else). Solved 0x140248AB0, 0x1402CF1A0, 0x140184240, 0x140183FC0; the shape is also in 0x140183D60. Open functions with it: 0x1400A3EF0, 0x1400D6480, 0x1400E7550, 0x1402F3250, 0x1402F3490, 0x14043EA50, 0x140442250, 0x140466510. (The ones at 0x1409F9B20-0x140A0D050 are protobuf, middleware.)
- **Two -1 that are, or are not, one register**: the compiler shares a -1 only between values of the same signedness. `mov ecx, 0xffffffff` before `exit` while another -1 sits in a register: that other one is unsigned, so let its getter return `unsigned int` (0x1403AC460). `cmp [skill+4Ch], esi` with esi = -1: the owner parameter is `unsigned int` (0x140184240).
- **An assert without its own `xor r9d,r9d`** where a zero register lives across it: the in-unit FOG_GetReturnAddress leaf (0x14046BF50) also solved 0x14042EDC0.
- **The next cast id** (`g_0000000141D22448->+0x68`, 0x7FFFFFFE): the global goes into a local struct's member first (`struct { Settings_077F30* p; } tGame; tGame.p = g_...;`), the id is `const int`, the function returns `unsigned int` with `0xFFFFFFFF` for none. A plain local or the global itself gives rdx/ecx/eax for rax/edx/ecx (0x14016CEE0, 0x14016D240).
- **A quest bit's index in rax, then rcx**: `int nBitLocal = nQuest * 16 + nState; int& nBit = nBitLocal;` or the index from an inline helper by value and the buffer pointer as its own local (0x1403C9510).
- **A flags getter by record's id**: `MONSTERS_CheckMonStats2Flag(nVersion, nMonsterId, nFlag)` returning `(pRecord->aFlags[nFlag >> 3] & (1 << (nFlag & 7))) != 0` gives `movzx; and` and the home slot gap (0x1404236F0, 0x14038BC40).
- **`template MAX(const T&, const T&)` and one result variable used again** keeps signed arithmetic in one register (0x140338B40). An array's destructor test `!(nCapacity & 0x8000000000000000ull)` gives `movabs; test` in place of `cmp; jl` (0x140389D50). A bounding box's sizes are unsigned (`/ 2`), and so are COLLISION_CheckMaskWithSizeXY's (0x14036A8C0).
- A byte sum that must stay in `al` (`sub al,8; and al,3Fh; movzx eax,al`): pass the masked value to an inline setter whose parameter is `unsigned char` (0x140184240).
- **A portal's or room's place found in several calls** (0x1402D2E50, 0x1402F21E0): a position getter with the unit-type `switch` has the dynamic path's test after the switch (`if (pPath) return ...; return 0;`), and a test
  of two distances is returned as one expression (`return abs(x) > 50 || abs(y) > 50;`), which avoids a shared zero register.
- **A local whose address went to a call, then is used from a register and never written back** (0x1402D2E50): declare the callees that take addresses `__declspec(noalias)`, as 0x1401F75B0 has it. The compiler then keeps
  the one variable of the Debug build in a register after the call, and two locals whose lives don't overlap share a slot. Without it a second variable was needed and each local had its own slot.
- **Which home slots the locals get** (0x1402D2E50): the first local can take the home slot of the first argument; the original left both arguments' slots to the saved registers. A reference to the argument
  (`D2GameStrc* const& pGame = pGameArg;`) gives that. `/FA` prints the slots (`tCoord$ = 144`), which is quicker than reading them off the difference.
- **Order of stack arguments around the 5th** (0x1402D2E50): `mov r9d, 3` and the `[rsp+28h]` store before the first argument means the call sits in an inline wrapper with fewer parameters.
- **`if (!p) return false;` after the block that sets `p`, not inside it**, puts the shared `xor al, al` at the end of the function; inside the block it lands in the middle. `const` on a byte passed twice to an inlined
  table look-up can decide which register holds the table index.
- **`mov [rsp+18h], rbx` where ours pushes, in a function with a stack cookie** (0x1402F3250): define the verified callee in the unit as `static __declspec(noinline)`, keep the new state in a variable of its own
  (`int nNew = nState; if (...) nNew = f(); nState = nNew;`), and write the `!= 0` case first.
- **The skill level limit asserted twice** (0x140466510): `MIN(MAX(nLevel, 0), GetMaxLevel(...))` as macros around a `__forceinline` table getter; braces that end a local array's scope let its slot be used again.
- **Seed rolls**: with the union form, `tSeed.nLowSeed = pSeed->nLowSeed; tSeed.nHighSeed = pSeed->nHighSeed;` first and then the product of the union's own halves reloads both halves at the next roll (0x1404677A0, still open).
- **A flag change in the Debug build is a call to a setter that asserts the unit and then tests it** (`if (!pUnit) return; if (bSet) flags |= n; else flags &= ~n;`): that test, though the compiler removes it, ends a block.
  Written that way a load stays in front of the flags and a second flag change is a separate `or dword ptr [..], n` (0x1400CCF40: it stood at "equal only with __iso_volatile"). The same for the level-id getter
  `if (!pRoom) return 0; return pRoom->...->nLevelId;` (0x14032ACD0: the room's level is loaded before the test of the other one) and the class getters that return -1. Put the null tests of the Debug build into every inline helper first.
- **One or two bytes off, both in the offset of a conditional jump**: `contrib/vary.py` ranks such variants 0, so run `match.py` on all variants that rank 0. In 0x14010C8C0 nine forms of two getters gave three jump targets,
  and `if (!p) return nullptr; if (type != 3) return nullptr; if (!data) return nullptr; return &data->n;` for one with the plain `&&` for the other was equal.
- **Right instructions, wrong order around a filled struct** (0x14042C5F0, 0x14018DA90): permute the field assignments as a whole (flags and owner first, positions, targets, then skill and level), not only neighbours. A coordinate struct is filled
  directly (`c.x = GetX(p); c.y = GetY(p);`) and the callees that take its address are `__declspec(noalias)`; without that the store hides the path pointer from the second getter.
- **A dropped argument whose setup sits between two others that the original has in the other order**: an empty struct passed by value stands for it (`struct Unused {};`). Its load is scheduled late and match.py removes it like the others
  (reviewed table entry needed). 0x14032ACD0; it made 0x14039FA70 worse.

### Lane 39b, Dec 31 (skill descriptions, state checks, rescue portal)

- **`// iblis: std:c++17` changes evaluation order**: `x += f()` evaluates the right side first. When a sum's load sits on the wrong side of a call, try it before anything else (0x1401C4BA0).
- **`T* const&` parameters of small inline helpers** (`GetSkillLevel(Unit*, Skill* const& pSkill, int)`, `TableOf(Context* const& p) { return p->pSource->pTable; }`) fix `rax`/`rcx` choices for a pointer that is
  loaded twice, and register swaps of an argument (0x1401C79C0, 0x1401C9BB0, 0x14088E960). `const int& nId = nStat;` in a stat getter loads the id before the null test.
- **A decrement through a reference helper** (`inline void PopBack(unsigned int*& pEnd) { --pEnd; }`) puts the `add [mem],-4` before the loads of the call that follows (0x14088E960).
- **What stands for a dropped argument matters**: with the game pointer passed for an argument the link dropped, a neighbouring store moved; with `nullptr`/0 the bytes were equal (0x14033D380, 0x1400D4B00). Try 0, -1 and the live values.
- **A null-checked getter in three spellings gives three results**: `p = x->pInfo; return p ? p->n : 0;`, `if (!p) return 0; return p->n;` and the one without a local, `if (x->pInfo) return ((T*)x->pInfo)->n; return 0;`.
  The last keeps an extra `mov rcx,zero` (0x1400D4B00).
- **State check on a unit whose null path is a copy of its own at the function's end**: put the null test and the type switch in one helper
  (`HasStates(p)`: `if (!p) return false; switch (p->dwUnitType) { case 0: case 1: case 3: return true; default: return false; }`) and the mode test in another (`IsMode(p, 3)`) (0x140335070).
- **Dereferencing a pointer drops later null tests**; a null-checked class id getter keeps them (0x1401C79C0).
- **Nested `{ }` scopes let locals share stack slots**; const copies of address-taken values after an `if` give the "zero register or reload" pattern (0x1401C8060).
- **An outgoing argument area larger than the visible arguments** means dropped trailing stack arguments (0x1401CACE0).
- **Skill description code, Release 0x1401C0000–0x1401CB400, is in the same order as Debug 0x14084D000–0x140859800**: pair the functions by position.

### Lane 39b, Dec 31, second part

- **"without the dropped register arguments: not tried, argument N of F is "X()": more than a constant or a name"**: give the value a name (`const D2FileTimeStrc tTime = {};`) or pass 0/nullptr and match.py makes its extra copy.
  Without the dropped `xor ecx,ecx` a jump became short and the loop's alignment vanished (0x140CC3F70: 371 bytes before, 355 after). Read the line "compiled without N dropped register argument(s)" too: it can be the closest form.
- **A store before a loop that the original does after the empty-range test**: put `if (p != pEnd) { Finder t = { &tName }; for (; p != pEnd; ++p) … }` (0x140CC3F70).
- **Table look-ups by name** (0x1402A4E40): the Debug twin's plain source was equal at once where a condensed one was four lines off: an `int` hash from its own helper, `int nHash` as index, and the
  compare helper called with the text first and the record second.
### Client code lessons from lane 39 (Dec 31)

- **A four-character code that is stored and read back** (`mov [rsp+64h], 'PS4'` then `mov eax, [rsp+64h]`): the type is a union of an `unsigned int` and a `char[4]`, its constructor writes the four bytes one by one and the comparison reads the integer. The byte stores are merged late, so the read isn't forwarded (0x1402C2380).
- **All arguments and the method pointer loaded before the call of a nested helper**: compile with `// iblis: std:c++17` and reach the object through an inlined `operator->` (a smart pointer member). C++17 evaluates the object first (0x1402C2380).
- **A register that is off by a swap in a small loop**: try `continue`/early `return`, a named `const` copy of the index, or a conditional expression for the clamped length; they change only the allocation order (0x1402C2380).
- **A function that calls its own closure**: write the closure's body in the same unit; the caller's order changes when the callee's body is known (0x140261440).
- **Clearing a vector**: `DestroyRange(begin(), end())` and a small `Delete(T* p)` helper that takes the pointer by value fix a register swap (0x1402C1060).
- **A dropped fifth argument still reserves its stack place**, so a frame 0x10 too small can mean a dropped stack argument (0x14035C160).
### More client code lessons from lane 39 (Dec 31)

- **An assert at the head of a `for (p = pFirst; p; ...)` loop that ours leaves out** (`test rbx, rbx; je <halt>` once in front of the loop): the inlined getter copies its argument first, `D2ClientStrc* pClient = hClient; D2_ASSERT(pClient);`, as the Debug build's `mov rax, [arg]; mov [local], rax; cmp [local], 0` shows (0x1402E9170).
- **The original doesn't put saved registers and small locals in the home space, ours does** (frame 0x20 too small): it has a dead `char szName[61]; szName[0] = 0;` that only the Debug build uses (0x1402E9170).
- **Locals of two inlined helpers share a stack place in ours and not in the original**: declare one of them at the start of the function, outside the helper; its scope then covers the other's (0x1402E9170).
- **`mov rcx` in front of a `sete r9b`, behind it in ours, at a call with a dropped argument**: pass `nullptr` for the dropped one. `xor edx, edx` can't stand between the flags and the `sete` (0x1402E9170).

### Lane 39k, 31 December: data tables, inventories and pet orders

- **A caller of a small shared function that leaves some scratch registers alone** (0x14046DAE0): carry the callee's own verified body as `static __declspec(noinline)`. The compiler then keeps values in r11 or r10 over the call, as the game does.
- **`mov edx, -1` before the null test of a class id** (0x14046DAE0): write the getter as `int nClassId = -1; if (pUnit) nClassId = pUnit->dwClassId; return nClassId;`. The `? :` form puts the -1 in its own block at the end.
- **A distance helper the game inlines twice** (0x14046DAE0) needs `__forceinline` when its two position getters are force-inlined into it.
- **Version chosen in the call itself** (0x14024B6E0): `f(!pUnit ? (unsigned char)0 : pUnit->version, nId)` inside an inline record getter. A getter that takes the id as a parameter puts `mov edx, eax` first.
- **The game's own optional returned by value** (0x1402D4C90): raw storage, the flag member set before the value is constructed, and a tag type for "none". Its value assert isn't in Release. A position built by a force-inlined constructor is passed as a temporary.
- **`__declspec(noalias)` on callees that get a local's address** (0x14025F8A0) takes away the stack cookie, gives the rsp frame and the tail call. Mark it as non-original.
- **`alignas(16)` on a local array object with room inside itself** (0x14046DFA0) corrects a frame that is 0x10 short. A `push_back` by const reference wants a copy of the value: `+nState` or a `const int`.
- **Functions with a jump table** (0x14028C4A0): the side-by-side scripts cut them short and report a big difference that isn't there. Ask `match.py`.
## Arguments, packets, switches and small arrays (2026-12-31, lane 39k)

- **Values loaded into registers before the first store of a packet or a call's stack arguments** (`movzx edx,[..12h]; movzx r8d,[..10h]; ... mov [rsp+30h],dx`) mean that every argument came from an inlined getter:
  `Send(pTarget, UNITS_GetId(pUnit), GetEvent(nRow), PATH_GetTargetX(pPath), ...)`. With the field read written in the call (`pUnit->dwUnitId`) the compiler folds each load into its store. A getter with only `return p->n;` folds too;
  one with a null check or a named value (`unsigned short n = p->n; return n;`) doesn't. Took 0x1402F03A0 from 38 lines to 0 and 0x1402F0760 from 24 to 0.
- An aggregate built in place, `Append(UnitValues{ nId, Values() })`, stores its members in order and keeps the temporary argument alive to the end of the statement; a constructor call makes the temporary first (0x14020BCF0).
- A `switch` whose last cases stay in place instead of moving behind the `ret`: write the conditions as `if (x > 1) break;` and `if (y == 0xFFFF) break;` one by one, not joined with `&&` (0x14020CD70).
- Two equal small `char` arrays in one case: the one declared in an outer scope gets the higher slot when a string view's temporary shares the lower one (0x1401D2AE0).
- The key view of a string-table lookup built in its own scope shares its stack with loop spills; a string's own-storage flag as a 63/1 bit field gives `test [..],reg` instead of `cmp ..,0; jl` (0x1404776E0).
- Seed roll with writes per branch: `const unsigned long long lSeed = K * low + high; low = (unsigned)lSeed; high = (unsigned)(lSeed >> 32); return (unsigned)lSeed;`. An optional whose value is made with placement new into raw storage after the
  flag is set gives "flag first, then load, then store" (0x14027B100). A roll that returns the 64-bit seed keeps `& 1` in 64 bits (0x140475920).
- `__declspec(noalias)` on the maker of an optional together with C++17 settled a reader of saved stats (0x1403582D0). Mark noalias as non-original.
- An `alignas(16)` struct derived from the search struct, cleared with the base's size, gives the original stack layout (0x14046F580).
### From lane 39k, Jan 1 (build 91923, units and inventories)

- **The inlined inventory getter leaves a 4-byte stack slot.** Where `UNITS_GetInventory` (0x140236970) is inlined (`lock cmpxchg` on the count of the shared pointer at unit+0xA0), the original's frame is 0x10 bigger than a plain loop over `_InterlockedCompareExchange` gives, and everything above the small locals sits 0x10 higher. The count goes by reference, like std::atomic's compare_exchange: `inline bool CompareExchange(long* p, long& nExpected, long nDesired) { const long nFound = _InterlockedCompareExchange(p, nDesired, nExpected); if (nFound == nExpected) return true; nExpected = nFound; return false; }` with `do { nCount = p->nStrong; if (!nCount) return false; } while (!CompareExchange(&p->nStrong, nCount, nCount + 1));`. The dead write leaves the slot, and it also turned two swapped registers round in 0x1402D8700. Sources: 0x1402D13C0, 0x1402D8700.
- **Finding an unexplained slot:** put `volatile int v; v = 1;` at the start of each inlined helper in turn. Where the frame then equals the original but for that one store, the missing local is in that helper and has that size.
- **A local array as a struct (`template <class T, size_t N> struct Array { T a[N]; }`, as std::array is) gets another place in the frame than `T a[N]`.** Arrays that come out in the wrong order are worth trying both ways.
- **A bool argument read only after a big copy:** `const bool b = bAll;` placed after the copy keeps the argument in its home slot until then; used directly it was copied to the frame in the prologue.
- **Lambda scope guards in the item exchange functions:** the Debug build shows lambdas that undo a step on failure and are dismissed at the end. Written as `template <class Undo> class ScopeGuard` with `[&] { ... }` under C++17, 0x1402F1CD0 matched at once.
- **Debug helpers written one-to-one as inlines give large functions almost at once** (0x1402F14D0, 1,660 bytes; 0x1402D8700, 1,822). Where a Max by reference swaps registers, take it by value: `template <class T> inline T Max(T a, T b)`.

## Heap sorts, medians and constructors (2026-12-23, seventh)

Ten more functions of the quicksort family matched by these. The shapes are in `0x1409A98C0` (heap sort with the step inlined), `0x140BDD4E0`
(step called), `0x1409A9660` (median of nine inlined) and `0x1408A4100` (the whole sort).

- **A constructor changes how a small class is passed around.** The same bytes, a different result:
  - In a function with a stack cookie the compiler copies a parameter out of its home slot. A parameter whose class has a constructor
    (`Less(char c) : cUnused(c) {}`, an iterator's `Iterator(T* p)`) is left alone, so its home slot is free for a saved register. Frame 10h too
    big, or one push too many: try it on each class parameter (0x140748A60, 0x140BDCF90, 0x1414625C0).
  - A comparison of 16 bytes or more with its own copy constructor (`Less(const Less& t) : tContext(t.tContext) {}`) is really copied at each by-value
    step (`movups xmm6, [r8]` at the top, a copy per use). Without it the copies are propagated away (0x1409A98C0). The comparison function was also
    `__declspec(noalias)` there: that is what lets the copy move out of the loop.
- **The heap's loop counts down before the value is destroyed**: `for (;;) { T tValue(...); Adjust(...); if (nHole == 0) break; --nHole; }`, not
  `--nHole` in the `for` header (the `dec`/`sub` sit before the destructor's test).
- **A move's stores have an order of their own.** The string's move constructor matched only with the source's size and capacity reset first, then its
  pointer, then the terminator through that pointer (0x140079A90). The wrong order moves the base register's offset in a loop by one field, which looks
  like a loop problem. Shuffling independent assignments by script found it in 30 compiles; do that before anything clever.
- **A parameter used again.** When a local lives in a parameter's stack slot, keep the parameter in a `const` local and give the local as a reference to
  the parameter (`T*& pLeft = pSlot;`): 0x1408A4100.
- **Reading a type off its copy.** `movsd` of 8 bytes and `mov` of 4 side by side is a 12-byte struct (three floats); 8 bytes through `rax` twice, not
  `movups`, is two separate 8-byte members. A local struct over 8 bytes with no pointer in it gives its function a stack cookie.
- **A comparison through a function pointer** loads the pointer first (`mov rax, [r12]` before the arguments): copy it to a local, then call.

## Network code: settings, handlers and queues (2r-cx7a, 2026-12-23, second round)

- **A date in one stack slot with another temporary**: give the struct a real constructor that sets every field. As an aggregate (`T{ 2026, 10, 20, ... }`) it gives the same instructions and other slots (0x1412BC900, 54 bytes).
- **`movzx eax,[string]; neg al; sbb r8,r8; and N`**: the string is a named array (`extern const char g_...[17]` with its marker) and the length is `*sz ? 16 : 0` (0x1412BC900, 0x1412F6B60).
- **`lea rdx,[rcx+100h]; add rcx,rsi; add rdx,rax` before a `memcpy` inside one string** (cutting it to a length): the count is read through a const reference to a local, and so is the new length (0x1412B3CB0).
- **A weak pointer's lock that reads the count again on every turn**: `do { n = nUses.load(); if (!n) return false; } while (!nUses.compare_exchange_weak(n, n + 1));`. The holder that is made afterwards releases without
  testing its counts (0x14131BFE0).
- **`mov al,1; jmp; xor al,al; test al,al` for the log condition in an `else`**: write the three tests out in the `if`; the inline function makes a bool of them there (0x1412BE9A0).
- **A smart pointer's destructor that loads the counts from the stack again** (`mov rcx,[rsp+28h]` before each virtual call): `if (pRep && pRep->nUses.fetch_add(-1) == 1 && pRep->DestroyObject()) pRep->DeleteThis();`, not a
  `Release()` on the counts. `Reset()` as a swap with an empty one gives the two separate zero stores (0x1412BE9A0).
- **An inlined dnssd client function** (0x141301100): Apple's source as it stands reloads `*sdRef` after each call; the original keeps it in a register. Pass a local's address to ConnectToServer, copy it into `*sdRef` after the name
  test, and clear both at the end, `*sdRef` first.
- **`lea r14,[this+8]` kept for a later call**: the base is passed as `static_cast<IListener*>(this)` to a `void*` parameter (0x1412EBAE0).
- **Four pointers cleared in rising order after the block size**: `for (int i = 0; i < 4; ++i) a08[i] = nullptr; nBlock = 1;` (0x141294C10).
- **Constructor parameters read late**, one from the stack: an inline member that takes them by const reference (0x1412F6B60).
- Open: two log messages in the branches of one `if` share a slot only while the function has no local whose destructor has a branch (0x1412D2CB0).

### Monster lane notes (2r-l37k, 2026-12-23)

- **A global array's slot address kept as base + index with the field offset unfolded** (`lea r13,[g]; lea r14,[rbx+r13];
  mov rax,[r14+0x7ED8]`, then `[rbx+r13+0x80A8]`): index the global's own struct with a 64-bit local, `const long long i = nSlot;
  g.aSlots[i].pObject`, every time; a `Slot&` reference or an `int` index folds the offset into the base (0x140495260).
- **Volatile registers kept across a widget's GetRect call** (r9d/r11d/xmm2 alive over `call 0x1405F8000`): define GetRect in the
  unit `__declspec(noinline)` with its type in an anonymous namespace, and inline its first level by hand at the call sites (0x14061F1D0,
  0.55 to 0.81; released with the rest in its notes).
- **An alignment nop before straight member copies** (`nop word ptr [rax+rax]` where a move assignment's vector part rejoins, with no
  loop there): the first members after the join are an array (`unsigned short a[4]`), not four named fields. Its copy loop is unrolled,
  but the label keeps the loop's alignment, and the epilogue restores move with it (0x140211190).
- **A constant kept in a callee-saved register and later overwritten** (`mov r14d,-1; mov edx,r14d; test rsi,rsi; je; mov edx,[rsi+4]`,
  then `mov r14d,[rsi+4]` far below): a local `int nClassId = -1;` that the first use leaves alone (`GetClassId(pUnit)` inline) and a
  later `if (pUnit) nClassId = pUnit->dwClassId;` assigns before its own use (0x14035FAB0).
- **`cmovb ebx, eax` / `movzx eax, bl` for a clamped table index**: `const unsigned char n = x >= 5 ? 0 : x;`. `x < 5 ? x : 0` gives
  the inverted `cmovae` (0x14035FAB0).
- **Out-parameter slots one 8-byte slot off** (`[rsp+78h]` where the original has `[rsp+70h]` for a pointer filled by a call): put
  the two out-parameters and their use in a block scope of their own, so their slots are free for the later clamp temporaries
  (0x1403DD7C0). A `test byte ptr [..],80h` from a `cmp byte,0; jl` was the signed char field of the 3600 note.
- **A type-erased callable's inline storage as a char array** goes next to the /GS cookie and pushes the other locals (here a
  0x98-byte missile params struct) below it; storage as `void* aStorage[n]` keeps the original order (0x1403DEE80, still DIFF for
  other reasons).
- **A switch whose two cases assert the same pointer**: the first cold assert block belongs to the case written as
  `if (p) { ...; return; } D2_ASSERT(false);` in its inline helper; plain `D2_ASSERT(p);` in both put them the other way
  round (0x1403E1D50, `case 0: default:` first, then 1, then the tail call for 2).
- **A pointer's destructor runs before a member object's** in a free routine: the member at a lower offset is a struct with
  its own destructor, freed after the later array member (reverse declaration order), inside `D2_DELETE_OBJECT` (0x14035EEC0).

- **BGSAccountStorage lookups** (0x140BCFF60, 0x140BCFDD0, both equal at once): copy the shape of 0x140BCFCB0 / 0x140BCA8B0
  (the protobuf handle key with set_id, set_limit(100), set_kind(0x4F5349), the Bind/Callable comparator for 0x140BD5D30,
  `goto Done` after each success, one log call with the chosen message). Only the entry field offsets, the insert callee and
  the message change between siblings.
- **An optional that the image keeps next to the /GS cookie** (0x140BCF1E0): hold the value in `alignas(16) char
  aStorage[sizeof(T)]`, not in a union; a union member is not treated as a GS buffer and lands below the other locals.
- **EnTT view each() that reads the driving pool's component through the sparse set** (0x1404C7340): make that component
  `const` in the view's type; `__declspec(noalias)` on the visit's callee lets the two copies of the visit share one slot.

### Game items lane notes (2r-l35k, 2026-12-23)

- **`lea eax,[n-1]; test n,eax` and later `lea edx,[n-1]; and edx,seed` in a limited seed roll** (the image computes `n - 1` twice,
  ours keeps it in one register): write the test as `(static_cast<unsigned int>(nMax) - 1) & nMax` and the mask as `& (nMax - 1)`;
  the two differ in type, so the compiler does not share them (0x14037FBA0, 0x1402DDD30).
- **Saves of rsi/r14 only inside the loop's guard**: an explicit `if (nCount) { ... do { ... } while (++i < nCount); }` with the
  write pointer and its counter declared inside the `if` (0x14037FBA0).
- **A parameter kept in its own register across a loop of calls, another copied, and rbx saved in r9's home slot**: the permuter
  found `int nA4 = a4; int& rA4 = nA4;` passed on, with the callee's next parameter declared as a one-int class (label both
  non-original, 0x1402DDD30).
- **Coordinates copied whole, the else branch from the register** (`mov rbx,[r8]; ... mov [rsp+50h],rbx` with the original also stored
  at [rsp+60h]): `const D2CoordStrc tCoords2 = *pCoords; D2CoordStrc tOriginal = tCoords2;`, test and copy from `tCoords2`, pass
  `&tOriginal` (0x1402E3140).
- **A storage callee that leaves rdx and r10 alone** (0x1402D77D0): put its verified body in the unit as `static __declspec(noinline)`
  in a namespace, as for 0x1405FE710; callers then keep the position in rdx and the storage in r10 across it (0x1402D91A0, still DIFF
  on re-reads of pItemData).
- **A switch that tail-merges the default** but keeps a jump-table slot of its own for some cases: list those cases on the default's body
  (`case 24: case 25: case 26:` in 0x1402DFBD0; read the slots from the byte index table).

## Item quality roll, unit search, hit sounds, monster penalty (2r-c104, 2026-12-23)

- **A limited roll whose seed step sits before the power-of-two test, with the stores after it** (`imul rcx, rax, 6AC690C5h; ...; test r8d, eax; je; div; jmp; and edx, ecx; mov rax, rcx; shr rax, 20h`):
  store the high half first, copy the limit into a `const int nCount` (signed: unsigned gives `lea edx` early), and put the null assert in a second inline function around it (0x1402E5CB0, five rolls).
- **`cmp r8d, [m]; cmovle r8d, [m]`** (the limit read twice): `n = Max(n, p->nMin)` with `inline int Max(const int& a, const int& b)`, returning by value. By value or returning a reference loads it once.
- **A flag kept in the register that held zero** (`mov r13d, 1`, no copy on the other path): the last statement decided it. `return Roll() < 128 ? 2 : 1;` turned into `setb` and moved the flag
  to r10; `if (Roll() < 128) return 2; return 1;` gave the original's registers in the whole function.
- **`mov eax, 161h; mov ecx, 164h; cmovne` where ours has `lea ecx, [rax+3]`**: the arms of several such selects were merged at the end of a switch. Write the last select the other way round
  (`if (!*p) low else high` against `*p ? high : low`) and they stay apart (0x14011BDA0).
- **The same test of an argument in two cases** (`test esi, esi; je L; cmp esi, 1; jne M; L: test ebp, ebp`, the argument in ebp): write it twice, `if (a == 0 && !b) break; if (a == 1 && !b) break;`.
  The compiler merges the two, but only after it has handed out the registers.
- **`test dword ptr [rbx], 200h` where ours loads the flags and uses `bt`** (0x140296280): the inlined town test before it. Its `switch` needs a `default: return 0;` after an early return for a null room.
- **A getter through a data table, `return 0` first in one use and last in another** (0x1403D8960): test the index against the table's count in the getter itself, then call the record function, which tests it again.

## Codex pairs written by hand, and the order of assert blocks (2r-8osc, 2026-12-23)

- **High-confidence Codex pairs of 500 to 800 bytes that nobody tried** often match in three to five compiles when written by hand from the Codex body with
  `__forceinline` helpers for every Codex callee that has no call (0x140225A70, 0x140242530, 0x1402C2D50, 0x1402ECF60, 0x14011D800).
- **An assert inside an inlined packet sender comes first after the return**: `if (pClient) { ...; return; } D2_ASSERT(false);`. The asserts of a loop further down then go last (0x1402ECF60).
- **`or [p+128h],1; cmp [p],0; jne; or [p+128h],2`** as two memory operations: a setter with its own null check, called twice
  (`if (pUnit) pUnit->dwFlags |= nFlag;`). Plain `|=` twice loads the flags once (0x1402C2D50).
- **A room's coordinates read through `movd` / `psrldq`**, with the level id read as an int between them: both getters test the room for null, as in 0x14038DCF0 (0x1402ECF60).
- **The same end pointer loaded again for a second loop**: write the second as `for (x : vector)` with begin() and end(), the first as a pointer loop (0x1402ECF60).
- **A /GS cookie and a `movsd` + `mov word` copy of a 10-byte packet**: the sender copies it into `unsigned char abPacket[sizeof(T)]` with memcpy (0x1402C2D50).
- **`mov edx,-1; test p,p; je; mov edx,[p+4]`**: `unsigned int n = -1; if (p) n = p->dwClassId;`, not a conditional expression (0x140242530).
- **`p ? p->nVersion : 0` as a helper with `if (!p) return 0;`** puts the null case first (`xor cl,cl; jmp`) (0x1400A8C80, 0x140242530).
- **`cmp [p],1020304h` and not `mov eax,[p]; cmp`**: return early on `!=` in the inlined getter (0x1400A8C80).
- **16 bytes of frame too many for the calls you see**: look for a stack argument no caller sets. It needs a dropped-argument entry (0x1400A8C80).
- **`switch (type) { case 0: case 1: return true; default: return false; }`** gives `test; je; cmp 1; jne` (0x1403BB920). An `int` index checked with
  `D2_ASSERT(n >= 0 && n < 14)` avoids a zero-extension (0x14011D800).

## Network code, third round: stack slots of results, callbacks and the dnssd client (2r-cx7a, 2026-12-23)

- **A text returned by a call has its slot after the log's temporaries, not before them** (0x1412A6610): bind it to a reference, `const Text& tCommand = Text(L"...", szPath);`.
  A named object goes to the function's own locals, a bound temporary to the temporaries, in the order they are made. Look at the order of the slots before trying anything else.
- **A search from the end whose loop isn't turned round** (`cmp word [rdx+r8*2], r9w; je; test r8, r8; je; dec r8; jmp`): the string class's FindLastOf(set, pos, count) inlined with a
  count of 1. The inner loop over the set disappears and leaves this shape; a loop over one character gets a copy of its test in front.
- **`STARTUPINFO` cleared from its fifth byte on**: `T t = {}; t.cb = sizeof(t);`. `T t = { sizeof(t) };` leaves the padding after cb alone.
- **Member addresses kept in registers (`lea r15, [rcx+0xC8]`) where the original writes `[rdi+0xC8]` everywhere** (0x14131AE70): a `reset()` member inlined twice. Its `this` is an address of its
  own; the release written out at both places brings the plain offsets back.
- **`mov byte [rsp+20h], 1; cmp byte [r9], 0; jne; mov byte [rsp+20h], 0` before one call**: two calls in the source, `if (b) Tell(n, true); else Tell(n, false);`, merged. `b ? true : false` becomes `setne`.
- **The message pointer in rcx, not r9, up to a callback's call**: one empty loop anywhere between the test for a whole frame and the first callback (0x14131AE70, not solved yet).
- **The dnssd client inlined** (0x1412FF990): the operation's pointer is uninitialised (`DNSServiceOp* pNew;`) when no 0 is stored before ConnectToServer, and in create_hdr `*data_start = msg + sizeof(ipc_msg_hdr);`
  comes after `hdr->datalen = datalen;`. DNSServiceRefSockFD returns int; keep its result in a `const unsigned long long`.
- **A protobuf message on the stack whose destructor is called out of line**: put its string member in a `union { }`, or it is destroyed twice. The constructor's stores follow the source: payload, `_cached_size_`,
  first number, `memset(_has_bits_, 0, sizeof(_has_bits_))`, second number gave a dword from eax beside an 8-byte zero (0x1412E9970, 0x141300CB0).
- **What one unit can't show**: a local passed by reference to a function that doesn't keep the address. The link knew that, kept the value in a register and gave the slot to something else afterwards
  (0x1412A6F90, `lea rdx, [rsp+38h]` for two different strings).
- **A type test made once for two flag checks, with the item data loaded again for the second**: `if (p->type == 4 && p->pItemData) return p->pItemData->flags & f; return 0;`
  returning int; an outer type test, or an early return on null, merges the loads (0x140249720). `if (n) return 0; return 1;` keeps its own `xor eax,eax; jmp` where `return n == 0` doesn't.
- **An array index that isn't converted twice** (`movsxd r15; lea rbx,[r8+44h]; lea rbx,[rbx+r15*4]`): the member is two-dimensional, `nEType[2][2]` (0x140249720).
- **Two statements for the first item type and the rest**: leaving a list walk with `break` on the wrong unit type, before the next pointer is read, removes the second type test (0x1402D4290).
- **0x14031FB80 has eight parameters**; the last two and the first are dropped. Declare all eight when the caller's frame is 0x10 larger than six give (0x140320850, 0x1403F5780, both open).

## A null test the code has already answered: one `return a && b` expression

(2r-8osc, 2026-12-23: 0x14022D320, 0x14022E140, 0x14022DFF0.) A predicate that tests the item's flag and then asks for its record had
`test rcx, rcx; jne; mov edx, -1; xor cl, cl; jmp` after the flag test, though the item is known to be there; every version with early
returns (`if (Flag(p)) return 0; ... return 1;`) lost that test, whatever the helper looked like. Written as one expression it stays:

```cpp
return sub_140227820(pItem) != 4
    && !ITEMS_CheckItemFlag(pItem, 0x1000)                              // int, with the null test inside
    && (!ITEMS_GetRecord(pItem)->nFlag13A || IsGold(pItem))
    && ...;
```

- The compiler carries "not null" out of an `if ... return`, but not out of a term of `&&`. So a repeated null test, or a repeated
  assert (0x14022DFF0), right after a flag test says "one expression" (or an inline helper that is one).
- The asserts and record lookups between the terms sit in inline helpers, one per term. When a helper is called more than twice cl may
  leave it out of line: `__forceinline`.
- `!p ? 0xFFFFFFFF : p->dwClassId` puts the null block first; `p ? p->dwClassId : 0xFFFFFFFF` puts it last.

## Client packets that move an item (29 callers of 0x1402D7E10, 50 KB)

(2r-8osc, 2026-12-23: 0x1402FF990, 0x1402F6C60, 0x1402F9180, 0x1402F8F50, 0x1402FFE90, 0x1402F9350, 0x1402FAA60, 0x140302990; start from `queue/submitted/1402F8F50`.)

- `D2_ASSERT(nSize == sizeof(tPacket)); Packet tPacket; memcpy(&tPacket, pPacket, nSize);`, with a packed struct. An assignment from `*pPacket` keeps the packet in registers.
- The places are 16-byte records (mode, page, a point of two words, body location) **with a default constructor that means "on the cursor"**: 4, 0xFF, 0, 0, 0 in that order
  (0x140243430 is the same constructor out of line). `ItemPosition tFrom; ItemPosition tTo;` and then every field of the other one assigned, in order. This settles the
  stack slots: with `= { ... }` both places and the packet come out in the wrong order, and no amount of reordering, scoping or padding fixes it. **Dead stores of a constructor
  count in the order of the stack slots**, so when only the slots are wrong, look for a default constructor.
- Two places: `ItemPosition aFrom[2]; ItemPosition aTo[2];`. An element written after one that keeps its default needs its default fields written out again (`aTo[1].nMode = 4; ...`) to get the original's
  store order. A page or point used by both arrays is read into a local after `ItemPosition aFrom[2];`, not before.
- The unit lookup needs 0x14032BC10's body in the unit (`static __declspec(noinline)`), or r8d is reloaded from a saved register.
- "Mark for update": `if (pUnit) { SetFlag(pUnit, 1); if (pUnit->dwUnitType == 0) SetFlag(pUnit, 2); }` where SetFlag tests the unit itself: gives `or dword [rdi+128h], 1` twice instead of one load.
  31 open functions have it.

- An item helper **without** a null test loads the type into a register (`mov eax,[item]; cmp eax,4`), one with it compares in memory. Where the item was checked just before, use the first (0x1402F8A80).
- **Seven bytes of `nop` before a call that isn't in a loop** (0x14033A350, 0x14033A180): a loop stood there and was removed. An empty loop at that place gives it back, labelled non-original.
- Two places that must not share a slot with the packet, or must: a place shares it when it is declared in a block of its own after the last read of the packet (0x1402F8760).

## The search for the weapon in hand, inlined (0x14023FD90 for component 5)

(2r-8osc, 2026-12-23: 0x140239C30, 0x14023B720, 0x1402420F0; still open and with the same loop: 0x1400F4BA0, 0x1400F5020, 0x1400C12C0, 0x1400AD550, 0x140238EB0, 0x140504890.)

- Copy the loop from `queue/submitted/140239C30`: `if (!pItem) continue;`, the test for weapon classes 2, 3, 12, and one `return pItem` in each branch.
- When only two callee-saved registers are exchanged (the grid or the loop index with the caller's value), the comparison with the left-hand item has to be a value
  before it is tested: `if (HoldFlag(pItem == pWeapon))`, with `bool` coming in and an `int` read back through a reference. A local, a bool or an inline helper without the reference
  changes nothing. It is labelled non-original.
- Locals whose address is passed take the home slots in the original's order only when an object declared after them sits in an inner scope: in 0x14023B720 the two-pointer context belongs inside
  `if (DualWield(pUnit)) { ... }`, not after an early return.
- **Look for the callee you just matched in the functions that were released.** 0x14023ABA0 (1,176 bytes, "one jump differs") inlines 0x140241450: with that verified body in place of its own
  paraphrase it was equal at once.

## Released sources that are equal now: rejudge.py --all

(2r-8osc, 2026-12-23.) `rejudge.py` without `--all` compares only the waiting functions. Run with `--all --part 0/2` and `1/2` it found
sources that had become equal through later judge changes and dropped-argument entries. Run it after each batch of new entries.
An EQUAL there isn't ready to submit by itself: read `docs/handoff/verifier.md`, section 5, and the function's `history.json` first. Many released sources
are equal only through `_ReadWriteBarrier()`, a hand-written volatile, `__restrict` without a proof or a made-up value for an unused argument, and the verifier sends all of
those back (72 of mine on 2026-12-24).

## Two flag tests that load the item data twice, and -1 as an unsigned constant (2r-8osc, 2026-12-23)

- **`mov rax,[item+10h]; test rax,rax; je; mov eax,[rax+18h]; and eax,100h; jne; mov rax,[item+10h]; mov ecx,[rax+18h]; and ecx,4000h`** (the second load
  without a null test) is ITEMS_CheckItemFlag inlined twice in this form, returning int:
  `if (pItem->type == 4 && pItem->pItemData) return pItem->pItemData->flags & nFlag; return 0;`
  Returning unsigned, going through a data getter, or testing the item for null in it all merge the loads or repeat the tests. Solved 0x1402F2FE0, 0x140241570, 0x14022ED30 and 0x140249720;
  0x1401C3BC0 is left with two swapped registers. Notes that say "reloads pItemData" mean this.
- **`mov edx,0FFFFFFFFh` where ours has `lea edx,[rcx-1]`** (the null arm of `!p ? -1 : p->dwClassId`): write the constant as unsigned, `0xFFFFFFFF` (0x1400AC0C0). It also keeps the id
  apart from the asserts' `exit(-1)`, which otherwise share a register with it (0x1403794A0).
- **A search loop followed by `jmp assert; found: test p,p; jne`**: leave the loop with `break` when found, and return null from inside the loop when the list ends
  (0x1402F2FE0, with a labelled empty loop before that return).
- **The store through the out pointer after the other one** (`*body = 5; *out = item;`): swap the two statements before trying anything larger (0x140241570).

## Seed rolls: three shapes, and which one a function wants (2r-ai7z, 2026-12-23)

All shapes compute the same; the bytes tell which one the image was built from. `contrib/permute/seedroll.py OUTDIR [VA ...]` tries them on a released source.
On 218 unfinished sources that roll, a union brought 33 closer; with the shapes below 0x14010FFF0, 0x14048F8D0, 0x1403E51F0 and Diablo (0x14043AB10) became equal.

- **1. Split through a union, low half read back from the seed.** Signs: the high half is stored before the `mul` and the low half right after it (`mov rax,r8; mov ecx,r8d; shr rax,20h;
  mov [rbx+2Ch],eax; mov eax,51EB851Fh; mul r8d; mov [rbx+28h],r8d`); the next roll reloads the high half from memory but not the low one; a roll of a random path type ends in `movzx eax, dl`.
  Percentages go through the limited roll, which rolls in each of its two branches:
  `union D2SeedValue { unsigned long long lSeed; struct { unsigned int nLowSeed; unsigned int nHighSeed; }; };`
  `tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed; pSeed->nHighSeed = tSeed.nHighSeed; pSeed->nLowSeed = tSeed.nLowSeed; return pSeed->nLowSeed;`
  Returning `tSeed.nLowSeed`, casting `&nSeed` to an array in place of the union, or `% 100` without the limited roll each change registers. Blood Raven (0x140468950, 12 rolls), Uber Diablo
  (0x14043BE40), 0x140326F30. The same signs are in 0x1402AA590, 0x140326270, 0x140327260, 0x140327A90, 0x1403280D0, 0x140328CB0, 0x140378370, 0x1403D76D0, 0x1403FF640, 0x140423860,
  0x14044DCA0, 0x1404677A0, 0x1404B38D0, 0x14046FD70.
- **2. Plain product, limited roll that rolls once** (`const unsigned int nRoll = Roll(pSeed); if ((nMax - 1) & nMax) return nRoll % (unsigned int)nMax; return nRoll & (nMax - 1);`): both halves
  stay in registers from one roll to the next. 0x14048F8D0; the Fetish (0x14049E820) but for one store.
- **3. Plain product, `% 100` or a limited roll that rolls in each branch**: the shape most sources had.
- **A point around the unit** (0x14048F8D0): X into a local first (`const int nXFirst = nX + Roll(20) - 40;`), then Y. As call arguments they are rolled from right to left.
- **A room's tile position is the second half of its coordinates**: copy the whole 32 bytes at room+0x80; 16 bytes at +0x90 give a frame 0x10 too small (0x1403E51F0).
- **The empty command an AI makes** is a full 0x28-byte AiCommand local; 0x14032BC10 has to be in the unit with its body (`static __declspec(noinline)`), or r8 isn't kept over its call (0x14043AB10).
- **Skill or idle in a switch over actions** (Diablo): write every case as `if (nSkill >= 0) use; else idle;`. The early way out first swaps rsi and rdi in the whole function.

## Network code, fourth round (2r-cx7a, 2026-12-23)

- **Taking a use of a weak pointer** (`mov eax,[rsi+8]; test eax,eax; je; lea ecx,[rax+1]; lock cmpxchg; jne` back to the load): `do { n = nUses.load(); if (n == 0) return false; }
  while (!nUses.compare_exchange_strong(n, n + 1)); return true;`. A `for (;;)` with the return inside unrolls the first test. The lock reads the counts into a local first:
  `Counts* const p = pCounts; if (p && p->TryUse()) return Shared<T>(pObject, p); return Shared<T>();` (0x1412C1F30's siblings). `nUses.load()` failing and the counts being null then share one exit.
- **Compile every draft as C++17 as well as C++14 from the start.** `mov rcx,rax; ...; mov rax,[rax]; call [rax+8]` (0x1412B1F40), `codecvt_utf8_utf16::do_in` (0x1412A7D40) and an `istringstream`
  constructor (0x1412CC2F0) are equal only in C++17; a DNS call with its header written as one number (0x141324A10) only in C++14.
- **A temporary view stored before another argument's call**: the parameter is `const StringView&`, not `StringView` by value (0x1412EB2D0).
- **`mov word [rsp+20h],0; movzx r8d,word [rsp+20h]`** for an argument is a struct of two bytes by value, not a 16-bit number.
- **libcurl's `initialized`, compared before a member store that comes first in the source**: the counter is file-local in the library, so declare it `static` with a small function that sets it (0x1412B1F40).
- **Settings from a protobuf list**: a range-for over an iterator that gives `const T&`, with `GetName().c_str()`, gave every register where index and pointer loops gave none (0x1412E85C0).
- **An array push whose value may lie in the array**: choose the source with `if (nIndex < nCount) p = pData + nIndex; else p = &tValue;` and call the constructor explicitly on the slot; a placement `new` leaves a null test (0x14131A150).
- **A vectorised sum** keeps the pointers and the start value as parameters of a helper (`Sum(p, pEnd, 0u)`), and the quotient goes into a local before the message's reference is named (0x1412E7410, 4 bytes left: xmm1 and xmm2).
- **Stream destructors with a virtual base** (0x1412CB810, 0x1412CB8A0, 0x14130CD30): write them from the virtual base's address, one table store per base, then the buffer's destructor, then the base's.
- **Hash map `Insert`** returns `{iterator, bool}` through constructors and reads the buckets from the member everywhere (0x1412B2B10); `begin()` returns inside `if (ppBuckets)` and `end()` after it (0x1412E5DA0).
- **A clamp through references**: `const T& Min(const T& a, const T& b) { if (a < b) return a; return b; }`, not `?:` (0x1412A6260).

## Protobuf functions: read what was inlined from the calls (2r-9zy1, 2026-12-23)

Every remaining difference between protoc's text and the image was a choice of link-time code generation, and the original's own calls say which:
a helper it calls was kept, one it doesn't call was inlined. `tools/protogen.py` does this for the generated files; the same reading works for any
library whose source is known. Three that are easy to miss:
- **A value read once before several calls** (a default instance) needs a local in the source: no compiler setting gives it, even for a static.
- **A kept accessor names itself**: `mutable_x()` sets one has-bit of its message.
- **Registers one off after a call to a kept helper**: call the unit's own copy of it directly, not through a class member that forwards to it.

## Unit sounds (2r-c104, 2026-12-24)

From UnitSnd.cpp: 0x14011D1A0, 0x14011DAA0, 0x14011EBB0 and 0x14011C250 (matched), 0x14011C980 and 0x1400EE930 (nearly).

- **Two stores to a global and a member before a call, `mov ecx, imm` first** (0x14011D1A0): a module's own variable is `static` in the
  original. Declared `static` (with its marker) instead of `extern`, the compiler knows no pointer reaches it and schedules the
  argument in front of both stores. The same moved `gnTimedHint...` stores in 0x14011EBB0. Try it whenever only a global's store is one place off.
- **A null test in the argument** (0x14011D1A0): `GetLoopFlag(pSound ? GetIdByHandle(pSound) : 0)` puts the id in ecx, the same test inside
  the inlined callee puts it in eax.
- **`x && Valid(...) ? id : -1` in one expression** keeps the jump to the shared `movzx esi, di`; the test written in steps jumps past it.
- **A call's result as an argument** (0x14011EBB0): put it in a local first when the original moves it to its argument register last.
- **A 12-byte float struct filled through a pointer, no /GS cookie** (0x1400EE930's callers): give it an empty constructor.
- **An `nMask` local or the expression written out** (0x14011C980): `n & (n - 1)` and `v & (n - 1)` written out each time let the compiler
  compute `v & (n - 1)` once, in front of the test, for several inlined copies; an `nMask` local keeps it inside each arm.
- **MINIMUM as a macro** (0x14011C980): the last comparison is finished before the next `if`; as an inline function it sinks past it.
- **Pointer to one of two members** (0x14011C250): `if (p) { if (bFlag) return &p->tA; return &p->tB; } return nullptr;` gives the two `add`s;
  testing `!p` first gives a cmov.
- **The type tested again right after `if (type == 0)`** (0x14011FB80): the compiler keeps the second test inside an inlined helper when the first one is a range, `(unsigned int)pUnit->dwUnitType <= 0`; after `== 0` it
  drops it. It didn't help 0x14011E210, where the type is 4.
- **Early return of a flag test against `&&`** (0x14011FB80): `if (!p) return 0; return (p->dwFlags & n) != 0;` as an `int` helper puts a table's address behind the null test and gives each `return 0` its own epilogue;
  `return p && (p->dwFlags & n)` loads the address at the top of the function.
- **A temporary cleared member by member in xmm0 and xmm1, no memset** (0x14011F9E0): `*p = Record{};` on a class without a constructor of its own. `Record()` clears the whole object with memset, and a hand-written
  constructor joins size and capacity into one constant.
- **Two saved registers swapped and nothing else**: look at the prototypes of the callees first. A dropped argument the source doesn't pass is a use the original had when registers were handed out.
- **`mov edx,-1; xor ecx,ecx` on the path where the unit is null** (0x14011FEC0), where ours has `lea edx,[rbx-1]; xor cl,cl`: write both arguments of the record lookup as conditionals at the call,
  `!p ? (unsigned char)0 : p->nVersion, !p ? 0xFFFFFFFF : p->dwClassId`. Unsigned `0xFFFFFFFF` gives the `mov`, the cast 0 the `xor ecx`. Open functions with the same bytes: 0x140091DD0, 0x1400C12C0, 0x14016D000, 0x1401E74F0,
  0x14022D3B0, 0x1402359F0, 0x1403AC520.
- **Two cases of a switch that end in the same code** (0x14011FEC0): write the calls out in each case. The compiler merges them later, but it counts the uses of each value before that, which decides the saved registers (r14
  and r15 here).
- **Look for the 1.14d body of an inlined routine by its constants** (0x14011FEC0): `grep 0x37400` in Iblis-Codex found the whole perspective transform, and its own order of steps was equal at once.
- **`xor edi,edi` before the first null test** (0x1400DB930), where ours saves rdi later: a variable is set to 0 at the top of the function. The place of a first value also moves saved registers (0x1402D5F10).
- **`return 0` in its own place against a value read behind the function's end** (0x1402359F0): two early returns, `if (!p || p->nType != 4) return 0; if (!p->pData) return 0; return p->pData->dwFlags;`.
- **A lookup that isn't duplicated for the path where the item is known** (0x14022D3B0): the flag helper returns the masked bit (`dwFlags & 0x80000000`), not `dwFlags < 0`.

## Follower AI functions: registers and stack places by structure (2r-l22d, 2026-12-24)

Solved with these: 0x14048E0B0, 0x14048F480, 0x1404277A0, 0x14048E780 (waits for one unused argument), 0x14048D000.

- **Two locals share a stack place, or a spilled value lands in a dead out argument's place** (0x14048E0B0, 0x14048F480): the compiler packs places only when it knows that no address got out. A callee that
  takes `int*` and returns a pointer could return that address, so nothing is packed after it; with an `int` return it packs. The link had seen the body: declare that callee `__declspec(noalias)`
  (label it non-original) and put each search with its own locals into a small static helper. Trying `noalias` on every callee of 39 open sources solved 0x1404277A0 and brought four others closer.
- **`if (!Call(...)) { rest }` against `if (Call(...)) return; rest`**: same code, but the early return makes the rest weigh less, and long-lived values change registers (0x14048E0B0: 44 to 37).
- **A difficulty byte read again from the stack before every index** (`movzx ecx, byte [rsp+C8h]; movsx eax,[rbx+rcx*2+A8h]`): `const int nDifficulty = pParam->nDifficulty;` An `unsigned char` local is widened once and kept as a qword.
- **`mov r13d,64h; cmp eax,r13d; cmovl r13d,eax`**: a Min helper around the value, `Min(Bonus(pTxt), 100)`, not an assignment under an `if`.
- **`UNITS_GetUnitId(pUnit)`** (`pUnit ? pUnit->dwUnitId : -1`) even where the unit is known: the null test folds away, but the next free register moves for the whole block behind it (0x14048E780: 12.6 to 4.8).
- **An out argument used again for another value** (one place, one register in the image): one variable, declared in a scope that starts after the place's earlier owner is done (0x14048E780, 0x14048F480).
- **`xor ecx,ecx; mov [rsp+30h],ecx; mov r8,rax` before a call**: the third argument was in a local of its own (`Room* const pRoom = GetRoom(pOwner);`), so the zeros are set while eax is still taken (0x14048F480).
- **`cmp [p],0; je; mov [rsp+20h],5; jmp; mov [rsp+20h],6; call`** and no `sbb`: both arms call and return by themselves, `if (b) { if (F(5)) return; } else { if (F(6)) return; }`. A helper or a ternary gives `sbb` (0x14048DB10).
- **Getters in the last arguments**: calling `UNITS_GetSeed(pUnit)` in each roll instead of keeping a seed pointer moved the saved registers of 0x14042FCE0 into place.
- **A sum kept in its own local until both parts are done** (`nKick += Ratio(nKick); ... nMin += nKick;`): the image's late `lea r10d,[rbx+r11]` (0x140400380).
- **`else if (id && (p = Find(id), level >= 0 && p))`**: the comma keeps the order of the tests and one shared fail block (0x14048E780).

## Network client code (0x14131F000-0x1413AFFFF), quick levers first (2r-l25r, 2026-12-24)

- **A generated message's constructor (protobuf) in the order of its SharedCtor** decides every register around it: vtable through a root class's constructor (before the unknown-field string),
  then `GetEmptyString(); nCachedSize = 0; pName = pEmpty; ...; memset(aHasBits, 0, sizeof(aHasBits));` with `unsigned int aHasBits[1]` and `int nCachedSize` behind it. Only this order gives one
  8-byte zero from the zero register, stored after the next load. With plain stores the shared empty string's stores sink below the next global's load (0x1412B7770, 0x1412AB970).
- **New string of a message field**: `void* p = GetAllocator()->Alloc(...); if (!p) return nullptr; return new (p) String();` in a function of its own gives `test; jne; mov rcx, zero; jmp`.
- **Text comparison**: `return (int)(nLeft - nRight);` (64-bit difference, then cut) gives `mov eax, r14d; sub eax, ebp`; `(int)nLeft - (int)nRight` gives `cmp`. Texts passed as pointer and length pairs.
  A view struct built inside the call (`{ nSize = t.nSize; pData = t.pData; }`) loads the size first (0x1412B7BE0, 0x1412D8540). Find that returns bool, not a node, drops the test after the loop.
- **`and` instead of `test`**: the test function returns the masked value itself (`return tEntry.nId >> 32 & nMask;`), not a bool (0x1412E9390).
- **Swapped home slots**: a helper that returns the struct by value (0x1412A8E40). A member class split in two takes away a `lea` (0x1412E5000).
- **`cmp [n], 0; je` and a separate `movsxd` of the same field**: size() and empty() of a sub-struct (0x1412F3300). `begin()` tests the filled case first (0x1412AF2F0).
- **`Address()` with sub-structs that zero themselves** gives 8-byte zero stores plus the constants (0x1412ED6A0, 0x1412AE720).
- **std::chrono form of the time** (`nanoseconds t = Ticks(n); t -= Ticks(116444736000000000ll);`) keeps the epoch constant in its place (0x1412CE8C0).
- **`g_pAllocator` read into a local before the member stores**, with `operator new(size_t, IAllocator*)` (0x1412F9E90).
- **A closure copied into a callable**: the callable's constructor takes the captured values, builds the closure in a local and copies it (0x1412BC560, two lines left).
- **This code is C++17**: start with `// iblis: std:c++17`. Function pointers and objects are loaded before the arguments, class temporaries are built inside the call.
- **Four quick levers before any rewording**, each a few seconds for a whole file: `__declspec(noalias)` on one callee, on two, on all; one labelled empty loop at each statement; `std::atomic` in place of
  hand-written `_InterlockedCompareExchange` loops; a one-member struct around a time or a handle. They solved 0x14130B4F0, 0x1412CD100, 0x1412EBAE0 (noalias), 0x1412C3E10, 0x14146B400 (loop),
  0x1408E1E70 (`std::atomic<long>`, r8 and r9 swapped before) and 0x1412E57D0 (struct).
- **noalias on a function that returns a class by value** (0x14130B4F0): the original reads the returned list's fields once and keeps them in registers over later calls, also for the destructor; without it
  ours reads the list again after every call, because its address went out as the hidden result pointer.
- **A time is a class with one member** (`struct Time { unsigned long long n; };`, as std::chrono has it): with plain `unsigned long long` locals the current time lands in rdx, not rax (0x1412E57D0).
- **An interlocked intrinsic anywhere in a function stops the compiler from packing locals into one stack place**; without one, locals whose lives don't overlap share it.
- **make_shared by hand**: `!pMemory ? nullptr : ::new (pMemory) T(...)` gives `test; jne; xor; jmp`, `pMemory ? ... : nullptr` gives `je` to an `xor` behind the block. The creation of a new map node in a
  function of its own (`Insert`) moved r14 and r15 into place (0x1412BC020).
- **A shared pointer made from a weak one**: `pObject(nullptr), pRep(t.pRep) { if (pRep) { if (pRep->Lock()) pObject = t.pObject; else pRep = nullptr; } }`. Testing `!t.pObject` with an early return
  doubles the tail (0x1412C0B70).
- **A reference to the closure** (`Closure& t = *pClosure;`) decides which register copies three pointers (0x1412D7AF0).
- **A throw at the end of the function, behind the epilogue** (std::map's length check, 0x141309C80): `if (nSize != nMax) { ...; return ...; } Throw();`. The test written the usual way puts all cold blocks
  in the middle.
- **A comparison helper that MSVC works out twice in the original** (`cmovbe`, then `ja; add`): the comparison takes its characters by value, `IsLess(char a, char b)`, and is called as `(*pA, *pB)` and
  `(*pB, *pA)`; `c >= 'A' && c <= 'Z' ? c + 0x20 : c` (0x1412B9460, still open).
- **An options struct by value with two bools**: `struct { bool a; bool b; }` with a constructor that sets both (0x1412C1F30).
- **A real stream class with a virtual base**: `#pragma vtordisp(off)` and a wrapper whose constructor is out of line drop the hidden "most derived" argument (0x1412BBDA0, still open by 16 stack bytes).
- **A function's listing that stops at a jump table**: compare the whole section, the extent of the object's symbol ends at the table's label.

## Network code, fifth round: named maps, growth and values in blocks (2r-cx7a, 2026-12-23)

- **operator[] of a string-keyed map, inlined**: take the shape of 0x14075DE30 as it stands (`FindLink`, `Insert` as a member, `struct { nSize; pData; } tText`, the pair built with placement new). Written as one
  loop in the operator, the reload of the bucket's address lands in rbx instead of rbp, and no change of the loop alone moves it (0x1412ADB40, 0x1412ADF20).
- **Growth of a vector by one, inlined** (`lea rax,[rdx+rcx]; cmp; cmovae; lea; mov rax,<new>; xor rax,<old>`): `if (nHalf + nCapacity < nWanted) nNew = nWanted; else nNew = nHalf + nCapacity;` with `nNew` declared
  without a value, then a separate `Reallocate(nNew)`. A `const nNew = a ? b : c` swaps the two operands of the `xor`. The first operand of the `lea` needed one empty loop in front as well.
- **A block zeroed whole before its strings are constructed** (`movups` over the whole object, and none of them trimmed): `T* p = (T*)memset(&t, 0, sizeof(t)); for (int i = 0; i < N; ++i) construct(p + i);`. Without the
  loop the compiler trims the zeroing to what the constructors leave.
- **Pointer parameters copied to locals and no cookie**: a string with an inline buffer that was optimised away. A scoped local of such a type (constructor and destructor inline) brings the copies back.
  A stack parameter that is read late, at its use, in such a function is not a plain pointer: it is an integer or a handle (0x14128E560).
- **A range-for over a list of pointers**: an iterator class with `operator*` returning a reference; a raw `T**` loop had all four registers of the loop rotated (0x1412ADF20).
- **Order of a shared pointer's assignment** (`mov [p],obj; mov old,[p+8]; mov [p+8],rep`): exchange the count through a small inline function, `Take(Counts*& a, Counts* b)`; no volatile needed.
- **A register saved in a parameter's home slot although the parameter is used**: the link knew the callee. Put its verified body into the unit with internal linkage (a class in an unnamed namespace with a noinline constructor,
  the definition with its marker outside). A throwaway body shows in one compile whether the callee is the cause (0x14131EB60 with 0x14131EE50; 0x141289D00 with 0x1412BAE90).
- **Service factories in 0x14131xxxx**: model 0x14128C8D0. Set the service's fields through the derived object's `this`, in one flat base; a sub-base's own constructor splits the addressing over two registers.
- `for (;;) { ...; return; }` after an early `X(); return;` gives the tail call without a frame pointer (0x1412DA590). `pPart ? pPart : nullptr` moves a base pointer's `lea` to the prologue (0x14131EE50).
- **Protobuf MergeFrom with repeated fields**: the disabled `GOOGLE_DCHECK_GE/LT` in `Get()` use up temporaries' flags; write them for the first list only (0x14133E990).
- Open: the order of two independent stores, a vtable or pointer against a zero (0x14131EE50, 0x141288780: 4 bytes each). Forty forms and three walks did nothing; it needs a new idea, not more of the same.
- **A hash map lookup inlined whole** (0x14011C480, after 0x140C4D380): when the key is loaded between the bucket pointer's load and its null test
  (`mov r9,[map+8]; mov r8,[key]; test r9,r9; je`), the find returns an iterator (node, bucket, end) and has its own FindLink loop; a find that
  returns the node loads the key after the test. Keep the key in a local of the caller, and test `it.pNode`.
- **An owning reference returned from an inlined function** (0x14011C480): the function builds it in a holder without a destructor and returns
  the raw pointer (early `return nullptr` for each missing piece), the caller wraps it. The two references of one class can need two destructor
  shapes: the temporary's reads its pointer into a local once, the named one's passes the member itself on by reference.
- **`append(const String&)` against `append(data, size)`** (0x14011C480): the reference form decides which of two registers is the base in
  an earlier `mov [rax+r12], 0`. Try it when only a base and index are swapped.

## Near misses solved by hand after a noalias pass: slots, signedness and one variable for two steps (2r-l22d, 2026-12-24)

Solved with these: 0x1404123C0, 0x14018E130, 0x140BA33D0, 0x140B902A0, 0x14011A2A0, 0x14017DC40, 0x14017ECB0, 0x14018D6D0, 0x1401BBD20, 0x140351370, 0x1404B8670, 0x140CD04A0.

- **Try `__declspec(noalias)` on all callees of a near miss first, then read what is left by hand.** Of 3,067 open sources about 200 came closer. Then take off every mark that isn't needed; mostly one stays (label it).
- **`mov eax,[p]; test eax,eax; je; cmp eax,1; je`** where ours has `cmp [p],1; jbe`: one of the two tests is unsigned, `(unsigned)p->nType != 0 && p->nType != 1` (0x14018D6D0, 0x1401BBD20's family).
- **Two int out arguments 8 bytes apart** (`[rsp+30h]`, `[rsp+38h]`) where locals sit 4 apart: they are by-value parameters of an inlined helper, `Offset(..., int nX, int nY)` called with `0, 0`, whose
  addresses go to the callee. The zeros are then stored early, before the helper's first test (0x14018D6D0).
- **`mov eax,-1; test p,p; je; mov eax,[p+x]` into the last stack argument**: `unsigned n = -1; if (p) n = p->nField; return n;`, not an early return (0x14017FC10's family).
- **One variable for two steps**: `int nDamage = (a + b) / 2; ... nDamage = Ratio(nDamage, nChance);` against two consts took 0x140439540 from 64.5 to 14. The same for a hash and its bucket index, `nHash = nHash & nMask;` (0x14011A2A0).
- **Zeros in chained form**, `int a, b; a = b = 0;`, settle which register the shared zero lives in.
- **`mov eax,[m]; and eax,~1; or eax,8; mov [m],eax`** where ours has `and [m]; or [m]`: `m |= 8; m &= ~1;`, the other order in the source (0x14017ECB0).
- **`lea eax,[r-1]; test eax,eax; jne` after `lock xadd`**: an inline add that keeps the old value in a local, `const long nOld = _InterlockedExchangeAdd(p, n); return nOld + n;`, compared with 0.
  `_InterlockedDecrement() == 0` and `ExchangeAdd() == 1` both give `cmp r,1` (0x140B902A0).
- **`lea eax,[rcx-1]; shl eax,8`** where ours has `shl; add eax,-256`: `unsigned(n - 1) << 8` (0x14017DC40). Its byte-to-float is a plain `static_cast<float>(static_cast<unsigned char>(n))`, no intrinsic.
- **A callee's result stored back into the key's own stack place, then its address passed on**: the lookup is one inline helper that returns the name, the name goes to a named local, and the local to an inline
  setter whose parameter's address is taken: `const char* pName = Find("..."); SetName(tEntry, pName);` (0x140BA33D0). The 0x20 string buffer behind it decides the frame.
- **A value read from a slot and written back to the same slot**: two different locals share it, `Point tAt = {nX, nY};` after the out arguments' last use (0x14018E130).
- **A condition named first**, `const bool b = x && y && z; if (b)`, brings back a zero the image keeps in a register (0x1404123C0, 2,592 bytes).
- **`cmovne r8,rax` with the zero in r8** for `p ? p + n : nullptr`: write `!p ? nullptr : p->field` (0x14016DA60).

## Client packets that move an item, second round (2r-8osc, 2026-12-24)

Solved with these: 0x1402FBE60, 0x1402FACF0, 0x14030B450, 0x140339DF0, 0x14030AD80, 0x140337B50; waiting for one argument each: 0x1402F95F0, 0x1402D2910.

- **`__declspec(noalias)` on 0x1402D7E10** settled the last registers and store order of three packets at once (0x1402FACF0, 0x14030B450, 0x140339DF0; the last one needs it on 0x1402D13C0 and 0x1402D8700 too).
  Put it on every callee of a near miss first; when it matches, take the marks off again one by one.
- **`cmovb` for a page only after the point was built**: a place is set by a helper, `SetGridPosition(tFrom, GetPacketPage(tPacket.nPage), MakePoint(tPacket.nPoint))`. The compiler works the arguments out from
  the right, so the point comes first. When the pages are compared later in saved registers, read them back into locals before the next call, `const int nFromPage = tFrom.nPage;` (0x14030B450).
- **A flag tested as `movzx eax,[p+147h]; test eax,eax`** where ours has `cmp [p+147h],0`: `return Keep(!p ? 0 : p->bFlag);` with `Keep` the way through a vector register,
  `_mm_cvtsi128_si32(_mm_cvtsi32_si128(n))`. It leaves no code but stops the compiler from folding the value into the test, or from knowing that a null pointer is 0 (`mov ecx,-1` and not `lea ecx,[rdi-1]`).
  With `Keep` in a unit a packed struct on the stack is copied with movups; `alignas(16)` on the copy gives movaps back (0x14030AD80).
- **`mov eax,-1` on a path where a register is known to be 0** (ours: `lea eax,[rdi-1]`): an unsigned variable set to `0xFFFFFFFF` (0x1402FBE60).
- **A block for a null pointer that still sets its values and tests a known null client**: `return pUnit ? pUnit->pClient : Keep(nullptr);` in the client getter, and `if (!pUnit) { type = 6; id = -1; } else {...}` (0x1402FBE60).
- **Two 2-byte out arguments with their places swapped**: put the out argument in a struct of 4 bytes (`{ unsigned short nValue; unsigned short nPad; }`), it then gets the higher place (0x14030AD80).
- **A load that sits before the test of another argument**: pass the id by `const int&` and read it into a local behind the test (0x14030AD80).
- **A saved register held by the wrong long-lived value in a loop**: an int of its own around the loop's condition, `Hold(!IsBeltable(pItem))` with `int n = b; int& r = n; return r;` (0x14030AD80, 0x140337B50).
- **A value and its zero in each other's registers**: move the block that makes the value into a helper that returns it early, `const int bHasItems = ITEMS_HasItems(pItem);`, and not `int b = 0; if (...) b = 1;` (0x1402F95F0).
- **The unit's fields read again after each store into a local place** (`cmp [rdi],4` where the image keeps the type in r8d): `__declspec(noalias)` on the callees that get the place's address
  (0x1402D7E10 and 0x1402D8700 in 0x140337B50). A `__restrict` pointer does it too; it needs its proof beside it (owner, 2026-12-30).
- **`add eax,-4` before a jump table**, ours `sub eax,4`: `switch (nQuality - 4) { case 0: ... }` (0x140337B50).
- **A 12-byte copy (`mov rax,[rdx]; ... mov eax,[rdx+8]`) into a 16-byte temp, then `movaps`/`movdqa` of the temp onto itself, before a call that takes an ICU StringPiece by value** (0x1402DD980): build the piece in a lambda, `Call([&] { StringPiece t; t.pText = p->pText; t.nLength = p->nLength; return t; }())`. Copying `*p` gives one movups; member assignment into a named local, a brace temporary or a derived class with a copy constructor give the copy but save rbx/rsi one home slot too far on (`[rsp+0x18]` for `[rsp+0x10]`). The ICU calls there: 0x140A47CD0 is `UnicodeString(StringPiece)` (hidden result pointer), 0x140A47DD0 copyFrom, 0x140A47C50 the destructor; a default UnicodeString is the vtable 0x141645A08 plus flags 2.
- **Twins over neighbouring table ranges** (0x1402DDD30 and 0x1402DDF90): one walks [0x15E0, 0x15E8), the other [0x15D8, 0x15E0) of the data tables; the second matched from the first source with the offsets changed. Look for a same-size sibling before writing from scratch.
- **The packet's copy lies among the other locals instead of lowest in the frame**: in a function with a stack cookie an array sorts with the arrays. `Packet aPackets[1]; memcpy(aPackets, pPacket, nSize);
  const Packet& tPacket = aPackets[0];` put it in the image's place and settled 100 instructions at once (0x1402FB740, also the frame of 0x14030A5B0). An array inside the packet's struct changes nothing.
- **`cmp [place],1; mov eax,[free]; jne`** (the value loaded between a test and its jump): compare whole places, `ItemPosition tFree; SetBodyPosition(tFree, nFreeLoc); if (!IsSamePosition(aTo[0], tFree)) return 1;`
  with mode, body location, page, X, Y in that order (0x1402FB740).
- **`Keep(nullptr)` in SUNIT_GetClient isn't always right**: when the null client shares the register of the function's zero, write a plain `nullptr` (0x1402F9D80: 86 -> 24 instructions).
- **`mov eax,1; mov edi,eax; cmp rax,rsi; jae` at the top of a loop from 1** where ours has `mov edi,1; cmp rsi,rdi; jbe`: the bound goes through a vector register, `_mm_cvtsi128_si64(_mm_cvtsi64_si128(n))` (0x14030A5B0).
- **`mov eax,r15d; test rsi,rsi; je; mov eax,[rsi+8]` for a unit's id**: `int nUnitId = -1; if (pUnit) nUnitId = pUnit->nUnitId; return nUnitId;`, not the conditional operator (0x140301230).
- **`mov ecx,[n]; movzx eax,word [n]; shr ecx,10h` and only then the stores of a place** (ours stores each half as it is read): a labelled empty loop at the top of the place's constructor, which takes both halves
  as `unsigned short` (0x14030A5B0, solved; no effect in 0x1402F6670).
- **`mov eax,[point]; movzx edx,ax` before the test of the item's data, the point read again after the store**: `const int nValue = tFromPoint.X; D2ItemDataStrc* pItemData = pItem->dwUnitType == 4 ? pItem->pItemData : nullptr;
  if (pItemData) pItemData->nSocketPosition = nValue;`, not `if (type == 4 && pItem->pItemData)` (0x14030A5B0).

## A parameter's home slot in a function with a stack cookie, and other levers (2r-l34k, 2026-12-24)

- **A saved register in the home slot of a parameter that is still used** (`mov [rsp+0F8h], rbx` and frame 0xB0 where ours has 0xC0 and a frame slot): in a function with a stack cookie the compiler
  keeps that home slot free while the parameter goes on to a call. Put the parameter through a small class with a constructor, once, near the top, and use its member everywhere:
  `struct D2SkillUse { int nSkillId, nSkillLevel; D2SkillUse(int nId, int nLevel) : nSkillId(nId), nSkillLevel(nLevel) {} }; const D2SkillUse tUse(nSkillId, nSkillLevel);`. No other instruction
  moved. A plain struct, a `const` local, or a lambda around some of the calls changes nothing; all uses must go through it (0x140413C30). No callee's body has to be copied in for this.
- **`cmp; jl; xor r12b, r12b` for a table range test on a byte** where ours makes a cmov: write the test that is always false too, `if (nType < 0 || nType >= nCount) nType = 0;` with nType an
  `unsigned char` (0x140413330, 0x140413C30).
- **Two shifts, `shl eax, 8; shl ebx, 8; add`,** where ours adds first and shifts once: the two terms have different types, `(nRoll << 8) + (nMin << 8)` with nRoll unsigned (0x140413C30).
- **The null case kept as `jne; mov reg, 0; jmp` and not threaded away**: `int n; if (!p) n = 0; else n = p->...; return n;` in the getter (0x14010C620).
- **A flag set or cleared behind a null test**: `if (p) { if (b) p->f |= x; else p->f &= ~x; }` with a bool parameter moved the load order (0x14010C620).
- **Two index computations kept apart, with the base in a register**: the first use goes through a getter with a range test that always holds, `n < 0x100000000ull ? &a[n] : nullptr` (0x140115FF0).
- **A word read before the type test**: bind it, `const int& nFrame = p->wFrame;`, then test (0x140185890). The bias in `lea rbp, [rsp-X]` shows how many parameters there are: declare the unused fifth.
- `__forceinline` on the versioned data-table getter alone solved 0x1403655A0. Try it first on a near miss whose getter is `inline`.
- **`python3 contrib/permute/paramhold.py OUTDIR [VA ...]`** tries this on every set of parameters of the unfinished sources and writes what comes closer. The first run (about 80 seconds) made 13
  functions equal, some with one small fix more: 0x140944A70, 0x14093DD10, 0x1409500B0, 0x140961590, 0x14094B0B0, 0x14095B050 (these need no change to homeslot.py now), 0x140AF42E0, 0x140AF43F0, 0x140CCB130,
  0x1412B7AE0, 0x1402AC3D0, 0x14128AFF0, 0x140313200. Run it on your own near miss whenever the function has a stack cookie, and before parking one for its frame or its register saves.
- **A byte copied from a whole int** (`mov eax,[rbx]; mov [rsp+31h],al`, ours `movzx eax, byte ptr [rbx]`): `unsigned int nType = p->dwUnitType; unsigned int& r = nType; b = (unsigned char)r;` (0x140310DD0).
- **A distance of 0 in vary.py or paramhold.py with bytes still different** is a jump target: read where the image's jump goes. In 0x141450ED0 the test of a known null had to be `if (pNode <= (Node*)0)`.

**RapidJSON members read by name** (`FindMember` 0x140066420), solved in a row with one header: 0x1401F2320, 0x140154340, 0x140279A90, 0x140C04C40, 0x140758090. Start from one of those sources:

- `FindMember` is a member that returns a small iterator class with a copy constructor. Copy its result into a second wrapper, `const JsonIterator tMember = pObject->FindMember(szName);` with
  `JsonIterator(const MemberIterator&)`, and compare the pointers: `if (tMember.pMember != pObject->MemberEnd().pMember && tMember->value.IsString())`. That reads the result through rax after the end was
  worked out (`mov rax,[rax]` late). A plain `MemberIterator tMember = ...` reads it from its stack slot (`mov rcx,[rsp+20h]`).
- `GetString()`: `(nFlags & 0x1000) ? (const char*)this : (const char*)(nSecond & 0xFFFFFFFFFFFF)`; `IsString()`: `(nFlags >> 10) & 1`. With a stack cookie the name goes through ParamHold.
- **All lookups use one stack slot**: fill the iterator in place, `new (&tIt) MemberIterator(pObject->FindMember(szName))`; two locals, or one per scope, take a slot each (0x140497390). The other way
  round, the outer result kept in rcx's home slot and the inner ones in the frame: `new (&pFound) ...` for the outer one only (0x140758090).
- **A 12-byte constant copied with both loads first** (`movsd xmm0; mov eax; movsd; mov`): return it by value from an inline function as { double, int } with a constructor (0x140758090).
- **`movaps`, not `movdqa`, for a copied vector of four floats**: read it with `_mm_load_ps` (0x1407B9EA0).
- **`sub ebx, edi` where the image has `cmp ebx, edi`** at the end of an inlined string compare: `(int)nLeft - (int)nRight` tested through a named int (0x140612A50).

## UI panels and constructors, from a reference build's statement order (2r-cx7a, 2026-12-23)

- **A string handed back by value and used through a reference** (`const Text& tName = pFilter->GetName(n);`) reads its fields from the stack slot before the next object is built; a named copy reads them late, one that is filled
  through an out-parameter swaps the two last arguments (0x140C394B0, 0x140C50470, 0x140C73FD0).
- **A flag bit tested in memory** (`test byte ptr [g], 4`): let the inline test return the `int` (`return g & 4;`), not a `bool`, which gives `shr; test al, 1` (0x140159F30).
- **A global's test before the store in front of it** (`cmp byte ptr [g], 0; mov [this+x], reg; je`): the link knew that the store can't reach the global. Written as the store in both branches of the `if` it is equal;
  `__restrict` on `this` also does it, but reorders every struct copy in the function (0x1405EC270).
- **Index arithmetic after the other argument** (`mov edx, eax; movzx ecx, dil; add rdx, rdx; lea rax, [table]`): look the entry up in an inline function that takes the index as `unsigned int` (0x140C5BF70).
- **Two locals in home slots beyond the four register parameters**: the function has a fifth parameter, and the source reuses it as the local whose address is passed (0x140358110; its loop's entry test is still open).
- **A value that stays in r9 across a call to `GetRect`**: the link knew the callee; define its verified body in the unit in an unnamed namespace, `__declspec(noinline)` (0x140C81670).
- **A lock taken before the callback is built**: build the callable inside the locked scope, not as an argument, and call the lock functions directly; a guard object swaps two registers (0x1412AA400).

## Clamps by reference, bodies that write nothing, small value types: client units (2r-l31k, 2026-12-24)

- **A clamp that loads its result through a chosen pointer** (`lea rax,[a]; lea rdx,[b]; cmovbe rax,rdx; movss xmm1,[rax]`) needs no volatile read:
  `template <class T> const T& Clamp(const T& v, const T& lo, const T& hi) { return v < lo ? lo : hi < v ? hi : v; }`, called with the value itself and literal limits
  (`Clamp(ratio, 0.0f, 1.0f)`). Two `if`s with returns, a clamp by value and Min(Max()) don't give it. 0x1401796B0 is equal this way without the volatile read of its recorded source;
  0x1401798E0 and 0x140179760 use the same `Clamp` with `Min` and `Max` by reference as its limits.
- **A maximum with `mov rcx,&b; cmovbe rcx,&a`** where ours has `mov rcx,&a; cmova rcx,&b`: `!(b > a) ? a : b` (0x1401798E0).
- **Members loaded before a call and used after it, without a reload**: the link knew that the callee writes nothing. Its verified body in an unnamed namespace, `__declspec(noinline)`, does it, but only
  without a volatile access in that body; `__declspec(noalias)` didn't, as the callee takes the pointer itself (0x1401798E0).
- **A time in rdx where ours has it in rcx**: hold it in a one-member struct, as `std::chrono` does (`struct Ns { long long v; };`), for both the time and the step (0x140179760).
- **`cmp byte ptr [rdx+rax],5Dh` where ours has `[rax+rdx]`** in a search back through a string: put the search in an inline function with two returns, the text behind the match and the text itself, not in one
  that assigns a local (0x14016D820).
- **A global tested before the stores in front of it** in a constructor: declare the global `static` with its address marker, not `extern` (0x1401871C0).
- **Entity loops**: `shr rcx,8; and ecx,0FFFh; ... and eax,0FFFFFh; cmp eax,0FFFFFh` is EnTT's sparse set look-up; about 170 open functions (180 KB) hold it, many of them small. Use the published header first
  (`contrib`: "The `each` recipe" above; `template void entt::basic_view<...>::each(Func) const;` or `::traverse<Comp, Func>(Func) const;`): 0x1405565C0 was equal at once with it, after 550 tries at a view written out by hand.
  A function that starts with `cmp qword ptr [rcx+18h],0` and walks one pool is `traverse`. A functor that holds an optional: the value has its own copy constructor and is made with placement new, or the saves go to other
  home slots (0x1401737E0, 0x140173600). Three SSE steps `shufps 99h; addss; shufps 55h; addss` are DirectXMath's 3D dot product with SSE only (0x140556700).
- **One register off in an array's `resize` or erase-to-the-end**: write the library's full `erase(first, last)`: move everything behind `last` down in a loop, destroy from the moved end to `end()`, set the size from it. With
  `last == end()` the compiler folds the loop away, but the registers follow it (`pLast` in r8, not rcx). About 700 other forms without the loop didn't (0x140170140).
- **`test rdi,rdi` before each element in a copy loop**: placement new tests its pointer; assign the members in a `CopyFrom` instead (0x140170140).
- **-1 kept in a register** (`mov r12d,0FFFFFFFFh`, compared later): an `unsigned int` local set to `0xFFFFFFFF` or the value in an if/else, not a getter's result (0x14006D0B0).
- **A type or flag tested twice that ours tests once**: `__forceinline` getter with an early return (`if (!u) return 6; return u->type;`), or a helper that returns 0 or 1 (0x14006D6C0, 0x14006D390).
- **Pointer parameters under /GS**: pass them by value in a one-member class with a converting constructor (0x140173170).
- **EnTT `each`, the shapes seen so far** (15 more matched, nearly all at the first try). Pools lie last component first, then the
  excluded pools, then the smallest set: `[rcx+18h]` smallest with two pools, `[rcx+20h]` with three. A pool whose value is never read
  is an empty struct (0x1405267D0); a pool that must *not* hold the entity is `exclude_t<...>` (0x140527BC0).
  - The visitor's address in rcx: a member `operator()` of the visitor. 16 bytes and more are copied to one stack slot; if all loops
    share that slot, the callee is `__declspec(noalias)` (0x1404C7A70).
  - rdx spilled at the start (`mov [rsp+10h],rdx`) and never read, the callee called as a plain function: the original is the caller
    of `each` with the library's loop inside. Write `void f(const View* pView, Visit tVisit) { pView->each(tVisit); }` and define
    `each` and `traverse` as `__forceinline` macros around the include of `entity/view.hpp` (0x14059BD50, 0x1408411C0, 0x14059BA10).
  - A tuple of pointers built on the stack, `mov al,1 / xor al,al / test al,al` after the look-ups: `std::apply` out of line,
    `noalias` as well (0x140528000, 0x1408EF370).
  - rcx = an unread stack buffer, then edx = entity: the callee returns a struct that nobody reads (0x140840FC0).
  - `traverse` with the visitor's body inside (0x14084AD30 and its two siblings): give the visitor an `operator()` with that body. A vector
    passed by value to a callee (`Vector v` with a copy constructor) is what puts xmm6 and xmm7 in the frame.
  - `begin()` as a function of its own (0x1404C4410, 0x140844780): specialise `basic_view::begin` as `__forceinline` with the library's body and call
    it from a marked member; the out-of-line `valid()` is called by name from a specialised iterator constructor.
  - A frame 16 bytes too small and no store at `[rsp+20h]`: the callee has a fifth argument that the link dropped (0x1405442A0). Declare it and ask
    for the table entry.

## JSON component loaders and /GS slots (2r-cx7a, 2026-12-23, night)

- **RapidJSON end checks, which source gives which order.** `It t = Find(p, "x"); if (!(t == MemberEnd(p)))` (reference compare): size, members, shift, mask, iterator last (0x140593E60, 0x1404AD020). `const It t; if (t != MemberEnd(p))`
  (compare by value): members first, iterator in rcx. When the object comes through a pointer (`*ppObject`) and its first check comes out differently, take a copy after the look-up: `JsonObject* const pHere = *ppObject;` and test against
  `MemberEnd(pHere)` (0x14069C820), or keep the copy for the next look-up and test against `MemberEnd(*ppObject)` (0x14069DA20).
- **A value kept in r9 over `GetDouble` (0x1400C4D20)**: its verified body in the unit, with the `JsonValue` struct in an unnamed namespace, `__declspec(noinline)`. Without the unnamed namespace the compiler ignores what it knows (0x14069DA20).
- **An element added at the end of an array**: use the pointer placement new returns, `T* const p = new (pData + nSize) T();`. Constructing in a pointer worked out before swaps the first two instructions of the constructor (0x14069C820).
  A type with default member values and no constructor of its own is zeroed whole first (`memset`), as the image does.
- **Moving an array of strings, base and index of `lea rdx,[rsi+rbx]` the wrong way round**: a loop over two pointers with a 64-bit count, `do { p->MoveFrom(*s); ++p; ++s; } while (--n);` with `long long n`, not an index and not a defaulted
  move assignment (0x1404AD020).
- **A temporary built before a hash is worked out**: both are arguments of one inline `Insert(Hash(szName), Names())`; the key is copied once more inside (`const unsigned int nPlace = nKey;`) so that it stays in a register (0x1404AD020).
- **A handle's count kept in rbx over the next call**: the loader that filled the handle is `__declspec(noalias)` in the unit (0x14069D320, one join still open).
- **Stack slots under /GS**: a one-member class filled by its constructor from a parameter frees that parameter's home slot; `alignas(8) char aX[8]` objects of one scope get a slot each; an array member moves a struct next to the cookie, two named
  members don't (0x14058E8C0). One slot for several look-ups and a copied reference needs one variable.
- **Two hashes copied together before a load behind them**: copy them in a loop, `for (i < 2) (&nA)[i] = (&t.nA)[i];`.
- **A mask computed into the index**: `nIndex = nBuckets - 1; nIndex &= nHash;`, for table look-ups through 0x140064A60.

## The TACT library (0x140B1B000 to 0x140B5C000): what the link knew of its helpers (2r-l38k, 2026-12-24)

Solved with these: 0x140ABCB40, 0x140ABD5F0, 0x140ABCA20, 0x140ABF320; 0x140AB39B0 waits for a dropped argument.

- **`lea edx,[r9+11h]` behind a call of 0x140B4BD10** (bytes to hex text), or a text's address in r8 (`lea r8,[rsp+40h]; mov [rsp+28h],r8`) on the way to the log call: the link knew that 0x140B4BD10 leaves r9
  alone. Put its verified body in the unit (`namespace Known_140B4BD10 {... static __declspec(noinline) ...}`, queue/submitted/140ABCB40). It settled 15 of 25 lines in one step. Any function that logs a key wants it.
- **A locked operation returned by value (0x140AB4050) whose pointer isn't read again after calls and stores**, until behind the `lock xadd`: `__declspec(noalias)` on the function that returns it. The caller hands it the
  address of the result, and without the mark the compiler thinks that this address was kept, so every later call may change the result (0x140ABCA20, 0x140AB39B0). Try it on any callee that returns a struct by value.
- **An operation's id is a one-member struct** (`struct OpId { unsigned long long n; };`), as a parameter, a member and a return value. As a plain integer it swaps rbx and rdi, or gets another home slot (0x140ABF320, 0x140AB39B0).
- **Two identical tails in the order "first block falls into the tail, second jumps back to it"**: two helper calls behind early returns of one inline member function, not an if / else-if chain (0x140ABF320).
- **A loop whose skip test jumps past a second test** (`test dil,dil; jne L; cmp; jbe next; ...; L: cmp; jae`): `if (!bFound && x) { bFound = true; ... } if (bFound) { if (y) return ...; }`, not one test behind the other
  (0x140ABD5F0). It also stopped the compiler from reading a member ahead of both branches.

## Run-time tables, data-table slots, IsDead (chat 2r-l34k, 2026-12-24)

- **A static table filled at run time with values our compiler folds** (protobuf's oneof offsets): a plain `static const int t[] = {...}` becomes static data and the guard goes. Let a `__forceinline`
  function fill a local `const int a[]`, `memcpy` it into a `template <int N> struct FieldOffsets { int aOffsets[N]; FieldOffsets() {} };` and return that by value; `static const FieldOffsets<N> t(Make(p));`
  keeps the guard and gives `movdqa` of the constant, `movdqu`, then immediates for the rest. No barrier needed. Constants in front of the run-time part are static data: declare the table's start extern
  and put the class behind it. `contrib/lane13/oneof-statics/nobarrier.py` does it (0x141141C30, 0x14114B160; six more wait for a tool review).
- **Registers off in a function that reads a data table**: name the slot again at each use, `DATATBLS_GetSlot(nVersion)->...`, instead of holding it in a pointer (0x14017B840, all registers at once).
  There `const short nState` gave `movsx eax; test ax,ax`.
- **Two branches threaded where the original has a value**: an inlined IsDead written flat, `if (x) return 1; return 0;`, keeps the original's jumps (0x1404082E0).
- **A global map filled from a list at start-up** (0x140038A60, 0x140038DB0, 0x14003A2B0, 0x14003B580 and six more): pass the pairs as `std::initializer_list<Pair>` by value to an inline function and
  loop with `for (const Pair& tPair : tPairs) Insert(tPair);`, then `atexit(dtor)`. The list counts as a pointer the compiler can't follow, so the key is read again and `pNext` is written first; a plain
  local array gives 30 wrong lines. Give the pair a constructor (`Pair(int nKey, const Value& tValue)`) when each value is built in one shared temporary (`movups [rsp+24h]; movups [rsp+44h]; psrldq`), and
  copy a text view field by field when the node gets `mov ecx,[rdi]; mov rcx,[rdi+8]`. In a function (a local static) the initialiser is spread over several blocks and the judge can't put it back (0x1412DFAF0).
- **The order of a map's first four stores** (count, size, buckets, load) differs between maps: read it from the image and write the assignments in that order in the constructor's body.
- **Separate globals or one struct**: `++nSize` is `inc [mem]` through a `reinterpret_cast<Table*>(&g_count)` and `mov/add/mov` with the value kept through a global of its own type or four globals (0x14003A2B0).

## Client packet senders and small constructors (2r-l33k, 2026-12-24)

- **Loads of a packet's fields that keep three registers alive at once** (`movzx edx, [unit+0Ch]; mov ecx, [unit+124h]; mov eax, [unit+8]`, stores after, ours reuses eax for each): the values travel in
  a small struct, `const Info tInfo = { ... };`, that goes by `const&` to the inline function that fills the packet. The order of the struct's members is the order of the loads (0x14038DAE0).
- **`and ecx, 1` in front of `mov byte ptr [..], cl`** where ours has `and cl, 1`: the value is an `int` narrowed with a check that folds away, `D2_ASSERT(n == static_cast<uint8_t>(n));` (0x14038DAE0).
- **A coordinate read back as `movzx eax, word ptr [rbp-24h]`** where ours loads eight bytes and shifts: hand the out-structure over through a named pointer (`D2CoordStrc* pC = &tCoord;`) (0x14038DAE0).
- **A frame pointer `lea rbp, [rsp-27h]` in a sender with a cookie**: value-init the packet (`T tPacket = T();`, a member class whose constructor clears it) and let the sender build its range with a zeroing
  constructor and pass it by `const&` to an inner sender that copies it (0x14030F4C0). A 61-byte name cleared with `xorps`/`movups` is a member class with `memset(sz, 0, sizeof(sz))`, not `= {}`.
- **Order of the assert blocks**: `if (pTarget) { ...; return; } D2_ASSERT(false);` puts the sender's assert first (0x14030F4C0).
- **Header, count and page stored as separate bytes**: work the pages out between the header and the count, and index `tPacket.aRecords[nCount].x` each time instead of keeping a reference (0x14030F130).
- **`test r9b, r9b / je default` in front of a `sub ecx, 1` switch**: write `case 0:` next to `default:` (0x140322E30, open).
- **A register saved in no home slot although the function has a cookie**: some parameter still goes on to a call; `if (nParam == 0x173) nId = nParam;` counts, `nId = 0x173` does not (0x140322E30, open).
- **A blz::string's terminator stored last**: `*m_str = 0` in its constructor, `m_storage[0] = 0` moves the store up. A hash map's last two zeros in falling order are two assignments in the body, size first (0x1402EAAF0).

## D2Game quest functions and parameter forms (2r-l35k, 2026-12-24)

- **Fresh functions in D2Game/Quests have a body in Iblis-Codex although the queue names none.** Find which one through the quest's init function, which stores the callbacks at 0x270 + 8 * event
  (0 NpcActivate, 2 NpcDeactivate, 3 ChangedLevel, 4 ItemPickedUp, 8 MonsterKilled, 10 PlayerLeaves, 11 ScrollMessage, 13 PlayerStartedGame, 14 PlayerJoinedGame), the status filter at 0x2F8, the active
  filter at 0x300 and the sequence filter at 0x308. The quest's own struct sits at quest + 0x20. Most match on the first or second compile (0x1403425F0, 1,290 bytes, on the second).
- **GetQuestState / SetQuestState**: `const long long nBit = static_cast<long long>(16 * nQuest) + nState;`; Set reads `pBuffer` into a local first.
- **Quest functions that loop over the three difficulties with asserts inside** have the type assert's block in front of the null assert's; about 80 forms don't move it (0x1403EDE80 and some thirty more). Skip them.
- **`contrib/paramforms.py <VA>`** tries, in two seconds, each parameter through a reference, as a one-member struct by value, with unused parameters behind it, with a dropped byte buffer and with noalias callees.
  It settled 0x1403453C0 (rsi and rdi swapped: both parameters as one-member structs), 0x1403461B0, 0x1403ED1D0 and 0x1403E8C60's home slots (one parameter through a reference) and 0x140E3B3A0 (dropped buffer).
- **An `ItemPosition` on the stack draws a cookie** (16 bytes without a pointer); as a temporary, `ItemPosition(4)` bound to a `const&`, it does not (0x1403B9E20, open).
- **`mov byte [x], 0; jmp` twice, once for no inventory and once for a wrong signature**: test the inventory, then `pInventory = Check(pInventory); return pInventory ? pInventory->pCursorItem : nullptr;` (0x1403B9E20).
- **A null local that the original loads again (`mov rdx, r15`) in a coordinate getter**: `if (pPath) return PATH_GetX(pPath); return 0;` with a null test inside PATH_GetX too (0x1403453C0).
- **A tail call where ours calls and returns**: a local whose address is taken stands in the same scope. Put the rest of the function in the `else` (0x140342270).
- **A copied call sent before the test in the other order** (`mov r8d, [rsi]` first): declare the two locals in the original's load order (0x1403425F0: the townsperson before the message).

## Near-twins of every open function, EnTT visits, enum readers, callables (2r-l32k, 2026-12-24)

- **Fresh functions with a solved twin go fast.** contrib/lane32/look.py compares every OPEN function (not only the tried ones, as contrib/lookalike.py does) with the solved ones, and `look.py pair VA SOLVED` prints
  the two side by side. Starting from the twin's source, 0x140DAF8D0, 0x140244810, 0x140BD76E0 and 0x14092DE30 took one to three compiles. Rebuild the list after a day, others take them too.
- **`entt::basic_view::each` as an explicit instantiation** (`std:c++17`, `ENTT_PAGE_SIZE 1024`, the published 3.6 header): the strides give the component sizes, the pools' tuple lies last component first. When the visit takes the
  whole pack through `std::apply`, put an override of `std::apply` in front of the include. `__declspec(noalias)` on the visit's `operator()` (or on what it calls) puts the two copies of the closure into one stack slot
  (0x140525360, 0x14051D860, 0x1404C7140).
- **`view().each(f)` with the two `each<Component>` out of line**: the pools and the view's driving set are read once into locals (`const auto [a, b] = pools;`), both callees `noalias`, and the 16 captured bytes an `alignas(16)`
  struct: the copy to the argument slot is then `movaps` (0x1404CC430).
- **PopcornFX enum text readers**: `if (pEnum > nullptr)` for the first test stops the compiler from threading the jump, so that the dropped stack argument lines up; a value kept in the home slot of an unread third argument
  is a union parameter; `alignas(16)` on the text pointer keeps it in the frame; an inlined `ReadName(pEnum, pText, *pValue)` that returns the length gives the partly threaded paths (0x1407A11F0 and its neighbours).
- **A big value caught by a lambda, twice on the stack** (each 16 bytes loaded once and stored at [rsp+40h] and [rsp+C0h]): a local copy taken through `const T& Get() const { return *this; }` (that gives the `movaps` loads), caught by value,
  and the closure handed by value to an inlined `Set(F f)`. The function object's vtable comes after the copy with `std::launder(this)->pVtbl = ...` (0x1409032B0).
- **`if (p) Free(p); p = nullptr;` for several members in a row**, where ours loads the next member before it stores the null: an inline `Release(T*& p)` for each keeps the order (0x14092DE30).
- **`return condition ? Text(A) : Text(B)`**: the inline function has to take the string view by value; by reference the `lea` lands behind the branch (0x140C491D0, as in 0x140C56340).
- **An optional moved through a temporary, with a cookie in the original**: the optional's storage is a `char` array with a cast; a union with the string inside gives no cookie (0x140BD76E0).
- **Two increments in the wrong order at the end of a copy loop**: swap them in the `for` (`++pDest, ++pFirst`) before looking further (0x140CBA300).
- Open, and what is known: 0x140550FA0 (the compiler goes over to an rbp frame from the 139th use of the frame on), 0x14079EA00 (a third argument handed on into a dropped argument of 0x14079B3C0), 0x14054C350 (rsi and rdi
  swapped; right as soon as the load factor is not worked out, or with four more uses of the node), 0x14075C200 (all bytes equal, the unwind entries aren't), 0x1404BB670 (registers of two inlined removals).

### More from the same lane (2r-l32k, 2026-12-24, second part)

- **A call that keeps values in registers across it needs the callee's body in the unit** (verified source, `noinline`): the linker knew what the callee
  changes. A table that is rebuilt on the stack stayed in registers only with the bodies of its insert and its clear there, and the two allocation hooks
  declared `static` (0x14078C340; also what is left right in 0x14078A630).
- **`~Ref()` that reads the pointer again after the count drops** (`mov rbx, [rsp+20h]` behind the `xadd`): `if (p && p->Drop()) { T* q = p; q->Destroy(0); Free(q); }`,
  with the count's decrement in its own function. It also stops the compiler from jumping past the null test of a reference it knows is empty
  (0x140EFF640 and its four look-alikes, open: one saved register left, `this + 30h` has to be worked out at the call).
- **`ref--` on a `std::atomic<int>` view of the count, compared with 1**, gives PopcornFX's registers; `_InterlockedExchangeAdd(.., -1) == 1` and `--x == 0` don't
  (0x140F38620). Its assignment from a reference compares the two held pointers, the one from a raw pointer the argument.
- **A loop with a reference to each item that isn't tested for null at the end**: `if (p) p->AddRef(); ... p->Release();` written out, not a reference class (0x14078DE90).
- **Two buffers freed first to last inside a destructor that goes last to first**: a pair struct with a destructor of its own (0x14105CF00).
- **Value-initialised object whose memset hides one of the later zero stores**: only the first zero store after the memset is dropped, so give the constructor all of
  its zeroes, the ones the original doesn't show too (`nSize = 0; ... aText[0] = 0;`).
- **`i == invalid ? count : i` as a `cmov` after a search loop**: hand the search's result by value to a `static` maker function; a local gets the jump threaded.
- **A register choice a permuter finds with a one-member struct** often holds for the parameter alone: the pointer passed by value in a struct (0x140CC6280).

### Unit fields read through the null-checked getter (2r-l36k, 2026-12-24)

- **`cmp ecx, [mem]` where ours has `cmp [mem], ecx`, or a unit's id loaded earlier than ours** (the unit pointer is known
  non-null there): read the field through the null-checked inline getter even so, `if (!pUnit) return -1; return
  pUnit->dwUnitId;` (`UNITS_GetUnitId(p) == pPacket->nUnitId`, 0x140303030; `const unsigned int nUnitId =
  UNITS_GetUnitId(pUnit);` before the type store of a packet, 0x14036E780). The getter's result counts as a computed
  value, so the compiler keeps it in a register.
- **Two event-reschedule loops** (0x14032DF20): the position+rate test as an induction variable of its own
  (`int nNext = nPosition + nRate; if (nNext < nFrameCount) { long long nCurrent = nIndex; do { ... nNext += nRate;
  ... } while (nNext < nFrameCount); }`), the frame index unsigned and widened with `static_cast<int>`, and an empty
  loop at the top of the sequence branch.

## More from the general grind (2r-l33k, 2026-12-24, second part)

- **A loop that tests at the top and jumps back (not rotated), with an ordinary exit**: `bool bMore; do { ...; bMore = i < n; if (bMore) { ...; ++i; } } while (bMore);`.
  for, while(true), goto and a return inside all rotate (0x140355E50).
- **An array with room in itself, copied from a range** (`movabs r10, 0x8000000000000010`; 0x1402957E0): construct with the capacity word as one 64-bit member
  (`nCapacityWord = 0x8000000000000010ull`), compare with the literal 16, keep the destination in a local that the allocation overwrites, and copy through a
  static helper with (first, last, dest). Bitfields for the word moved the loop's base address.
- **`begin()` whose empty case is built in another temporary**: `Iterator t; if (p) t = Iterator(..); else t = End(); return t;` (0x14029BBD0). `?:` and two returns
  copy through a pointer.
- **A null value passed in cl without `xor cl, cl`**: rcx is already 0 on that path. Hold the value as int (`int nVersion = 0;`) and cast at the call; a uint8_t constant
  is written out (0x1402950C0).
- **A limited seed roll whose high half is stored in both branches**: call two differently written roll helpers, plain 64-bit for `%` and the union for `&`; two calls of
  one helper are merged above the test (0x1402950C0).
- **`mov rax,[p+next]; mov rbx,rax; test rax,rax` at a list's end**: `if (p) do { ...; pNext = p->next; p = pNext; } while (pNext);` (0x14031B0F0).
- **The end of a range read before its start**: `MakeRange(a.end(), a.begin())`, a struct filled by an inline function (0x14029BEF0).
- **A dropped argument that another value already holds**: pass the value that is in the register (`reinterpret_cast<void*>(nCount)`); the stores around the call then keep
  the original's order, which `&global` or nullptr doesn't give (0x14029BEF0).
- **A 6 by 6 loop unrolled six times with `add r10, 0x48` at the end**: write through the running pointer and step it in a statement of its own (`++pTiles;`), x and y
  before the id (0x140194F50).
- **An insert that appears twice, in the search loop and after it**: an inline `Insert(nEvent, nPos)` called at the found place and again with count - 1 (0x1401475E0).
- **`std::find` on an int list**: `Find(pData, pData + nSize, n) != pData + nSize` with a free inline Find gives data in rdx, size in r8, end in rcx; a member with its own
  loop gives another order (0x1403D0580).
- **An event made with the 0x38-byte allocation** (0x14037DF00's type): its -1 id shares a register with another -1 in the function unless it is stored as
  `(unsigned int&)id = 0xFFFFFFFFu` (0x1403D0580).

## Quest functions, second round: slots from dead values and atomic loops (2r-l35k, 2026-12-24)

- **One local's stack slot is off by 4 or 8 and nothing else differs**: look for an inlined compare-and-exchange loop. `std::atomic<long>::compare_exchange_weak(nCount, nCount + 1)`
  takes `nCount` by address, so the count keeps a dead slot; `_InterlockedCompareExchange` with a value leaves none. The weak pointer's lock of 0x140236970, inlined twice, needs it (0x14031BC90).
- **An unused parameter is stored to its home slot and other locals live there**: the source read it into a value nothing uses, such as
  `const int nVendorType = pVendor ? pVendor->dwUnitType : 6;`. The value is gone, the home slot is free for packets and loop variables (0x14031F470, 0x14031FB80).
- **`or [p+128h],1; cmp [p],0; or [p+128h],2`** with no null test: one labelled empty loop between the two keeps the second read of the flags (0x14031BC90).
- **A /GS cookie the original lacks**: a `char pad[8]` in a local argument struct counts as a buffer; give the unknown field a scalar type. A 16-byte box of ints on the stack counts
  too until its struct has a constructor.
- **A packet's slot lies below the locals made before it**: pass a braced temporary to a sender that takes `const T&` (0x14031BC90, 0x14031F470).
- **`mov r8d,7` and `mov rdx,rbx` in the wrong order in a tail many calls share**: one of the calls is written differently. In 0x14031D780 it was a `break` out of a loop where 1.14d
  sends the event inside the loop and returns.
- **Case bodies follow the order of the source**: read it from the jump table's first addresses before writing a long switch (0x14031D780).

## Entity loops over published EnTT, and more from the TACT library (2r-l38k, 2026-12-24)

Matched on 95032 before the move; the addresses here are 91923's. All with `std:c++17`, `#define ENTT_PAGE_SIZE 1024` and the published header.

- **Reading a walk**: the view holds its pools last component first, then the excluded ones, then the driving pool. A component's size is the stride of its index. A component looked up by the entity is `const` in the
  view; one read through the walk's iterator is not. Whether the visitor takes `const entt::entity`, and whether a tag component has data (then the visitor takes it), changes registers even when it isn't used
  (0x1408EF880, 0x1405ACE60, 0x1405ACB90).
- **`basic_view::each` that calls two `traverse` out of line**: specialise them, `template<> template<> inline void V::traverse<X, Visit>(Visit v) const { sub_...(this, v); }`, with `void sub_...(const void* pView, Visit v);`,
  because the tool can't tell two marked `traverse` apart (0x140526EF0).
- **A visitor's callee out of line** (`std::apply` kept as a function), and ours loads the last component's index before it stores the first pointer of the pack: declare the callee with the pack **by value**, as a plain
  struct (last component first, the entity last), and hand it over with `reinterpret_cast<Pack&>(tPack)`. The compiler then knows that nobody keeps the pack's address but still reads the pools again. No noalias and no
  barrier (0x140694D70; a barrier behind the call was refused by the verifier). A closure over 8 bytes still gets a slot for each walk this way (0x140526AD0, 0x140528000, 0x1408EF370).
- **`registry.has<T>(e)` with the component's number out of line** (the pools' vector is read, divided by 0x28, compared with the number): specialise
  `template<> inline entt::id_type entt::type_seq<T>::value() ENTT_NOEXCEPT { return sub_...(); }`. Three in a row joined by `||`, one `has<T>` each, not `any<A, B, C>`, which stays out of line (0x1407B9FF0, 0x140698330).
- **`try_get<T>` with the pool from an out-of-line function**: declare the specialisation `template<> template<> entt::storage_traits<entt::entity, T>::storage_type* entt::registry::assure<T>();   // 0x...`.
- **Two components tried one after the other that end in one shared compare**: write the `return` in both `if (const T* const p = ...)`, don't collect them in one pointer (0x140698330).
- **`and [m]; or [m]` on a flags word**: `SetFlags(unsigned int& dw, unsigned int nSet, unsigned int nClear)` by reference (0x1408A39D0).
- **A callback of a second base** (`lea rbx,[rcx-40h]`, members read through another register): write the class with both bases and the override, and call `((Full*)((char*)p - 0x40))->Full::OnX(...)` from the function. A copy
  `Op* const pOp = this` serves the lock and the count (0x140ACFE00, 0x140ACFCA0).
- **A saved register that is pushed late and seems unused**: an address taken into a local early and worked out again later (0x140ACFCA0).
- **A switch without its jump table**: name some cases on the default's label (`case -1: case 400: default:`), which moves the root of the compare tree (0x140AC7BE0).
- **`mov eax,[m]; test eax,eax`** where ours compares in memory: `std::atomic<int>::load()` (0x140ABFB10).
- **A stack cookie the original lacks**: a struct without pointers over 8 bytes, filled through `void f(T* pOut, ...)`. Declared as the return value it gets none.

## What changed between 95032 and 91923 (2r-c104, 2026-12-24)

For the functions that came back with the move. `contrib/port91923/shared_changes.py <in.cpp> <out.cpp>` writes the ones that several functions share into a source.

- **The client's unit lookup 0x140067470** takes four arguments: `sub(&gUnits[nType], nId & 0x7F, nId, nType)`, with `gUnits` (0x141DCF310) one
  table of 128 lists for each unit type. For type 1 the `lea` is therefore of 0x141DCF710. Declare a table as a struct of `void* apFirst[128]`; the
  marker of a two-dimensional array isn't read.
- **QUESTS_StateDebug is inlined everywhere**: `state = n; Format(szMessage[128], "changing state to %d\n", n); 0x14031BB80(pGame, szMessage)`, with
  `__forceinline` (it has a buffer, so the compiler alone gives up at the second call). 0x14031BB80 is the function it calls (names.csv has the wrong
  one of the two); its length and level are gone and it tests the debug flag itself, so `if (questDebug)` before a direct call goes too.
- **Feature flags**: `sub_00000001400A03E0(n)` is `g_0000000141DDF000[n]`, a table of bool.
- **0x140120D50 sends a packet**: `(const void* pPacket, int nSize)`. `Send(0x49)` is a packed one-byte struct on the stack, `Send(0x39, n)` five bytes.
- **0x140255AD0 (a state list's remove callback)** is a store to +0x80 of the list.
- **0x1405FED20** no longer takes the manager (`g_141E076A8->group`) first, only the object.
- **0x140111770** gives the relation's record back, not the flag: `p && p->nFlags(+4) & nMask`.
- **Offsets**: stat lists' states +0xB30 -> +0xAF0, a skill's nStates +0x2D0 -> +0x298, the skill level cap +0x1500 -> +0x14E0; the setting entries of
  0x140076AF0 are 0x14 bytes, not 0x10; the session's flag at +0x50819C is a `std::atomic<bool>`.
- **Widgets** lost or gained one member with its initialiser in the constructor: take the member out (or add a bool) before you touch anything else.
- **BGS errors** have their text (`[INTERNAL] Invalid agent uid`) where 95032 had "".
- **0x140067700 (take a unit out)** has 0x140067470's four arguments: `sub(&gUnits[nType], nId & 0x7F, nId, nType)`.
- **0x1400F5790** gives back a record, or null: the owner's id is at +0xC, and without a record it is -1.
- **0x14015FE80 and 0x140180070 are inlined**: they read `g_0000000141DEBBA8` and `g_0000000141DEBD08`.
- **An item record from 0x140226B90 is asserted** where 95032 fell back to -1: `D2_ASSERT(pRecord); int n = pRecord->nX;`.
- **An item's record from 0x140214DE0 is asserted too**, most often in a small getter that had `if (!pRecord) return -1;` (or 0), `pRecord && ...` or `pRecord ? ... : 0`: write
  `D2_ASSERT(pRecord); return pRecord->nType;`. The sign: every instruction is there but one more `FOG_GetReturnAddress, FOG_DisplayHalt, exit(-1)` at the original's end. The item's type (+0x12E) is a short that
  the getter gives back as an int (`movsx edx`), and the call for its type record is `sub_0000000140226B90(nVersion, nItemType)`. 11 functions matched with nothing else changed (2r-c104).
- **0x1400677B0 is inlined**: the slot of a player, for a unit that isn't null and has type 0 the index at which `g_0000000141C79000[8]` holds its id (+0x08), else -1. In the original it is a loop of eight over that table.
- **A flag read with `movzx eax, [flag]; test al, al` where a `bool` gives `cmp byte [flag], 0`** is a `std::atomic<bool>`, not a `volatile bool` (which is refused). The proof is in the program: a store to it is `xchg`.
  The globals written with `xchg` or a `lock` instruction, so these may be declared `std::atomic<...>` (load with `.load(std::memory_order_relaxed)`): bool 0x1418FF9AF, 0x141D39C98, 0x141D39C99, 0x141D39C9A, 0x141D39C9B, 0x141D6455C, 0x141DBBA38, 0x141E076D8;
  32 bits 0x1418E5E84, 0x141C1DD88, 0x141C34EC8, 0x141C3CFE0, 0x141CF1CE8, 0x141CF23F0, 0x141CF23F4, 0x141CFBE78, 0x141D22DC8, 0x141D3A9F4, 0x141D3AE10, 0x141D3AE14, 0x141D3AE18, 0x141D3AF58, 0x141D3AF5C, 0x141D3AF60, 0x141D3AF64, 0x141D3AF68, 0x141D3AF6C, 0x141D3BC24, 0x141D5BD18, 0x141D5BD1C, 0x141D5CC9C, 0x141D644F0, 0x141D644F4, 0x141DCBE74, 0x141DCC114, 0x141E09544, 0x141E09D88, 0x141E36AB0, 0x141E36B08, 0x141E3F528, 0x141E3F58C, 0x141E75CA8, 0x141E75CB4, 0x141E78CFC, 0x141EA8110, 0x141F7A444, 0x141FA3B80, 0x141FA3BF0. For another one look for its store first. 0x14060F980 matched with it; about 60 functions read 0x141D39C9A.
- **0x14015F0C0 is inlined** (may the cursor act on the interface): `g_141DCF25F ? g_141DEBB2D && !g_141DEBB2F : (g_141DEBB2C || g_141DEBB2D) && !g_141DEBB2F && !g_141D39C9A`, the last one atomic.
- **Times for 0x140127B10** are `nFrames * 40`, not `nFrames * 1000 / 25`.
- **A vector's PushBack** calls the growing one, 0x141094FA0 `(this, &tElem)`, where 95032 had it inlined with 0x140BB2850.
- **Nothing is scrambled.** The pointers and constants that 95032 kept scrambled are plain here (0x141DEBBA0; the screen mode is
  `g_0000000141C7D150 == 1`), so what a source did only for the unscrambling goes, `volatile` first of all.
- **AI and skill parameters** that were `unsigned char` are often `int` (a `movzx` that is gone).
- **`std::function` bodies** (_Copy and _Move of one lambda) are not folded into one: they lie 0x20 apart, each with its own address.
- **JsonValue's type checks** (`IsInt()`, `IsUint()`) in front of a read are gone.

## A unit's own difficulty: `movups xmm2, [data+78h]; movsd [rsp+..], xmm2; movzx r, byte [rsp+..]` (2r-l33k, 2026-12-24)

About 40 open functions inline this getter (91923). It takes the game's difficulty (`[game+104h]`), or a monster's own when `[data+70h] & 4`. 0x1402C75D0 is equal with it; copy it from there.

- The style is **12 bytes**, not 8: `{ uint8 nFirst (difficulty, game+104h); uint8 nSecond (version, +106h); int nValue (+4, game+108h); uint8 nThird (+8, game+101h) }`. Only a 12-byte copy is `movsd` plus a
  dword; with 8 bytes the compiler reads `mov ecx, [data+78h]`.
- It is the first member of a block of 38h bytes at `data+78h`; the flag byte is at `data+70h`. Copy the block to a local, then `tStyle = tBlock.tStyle` (assign, don't return it early). `xmm2` comes by itself.
- Set only the default fields that the caller uses when a read is missing in the image; all four when `[rsp+..]` stores of +106h, +101h and +108h are there. Their order picks registers: try first/second/third/value
  and third/first/second/value.
- `D2_Max(b, 0) < 2 ? D2_Max((unsigned long long)b, 0) : 2` is the clamp that often follows (`test cl,cl; je; cmp cl,2; jb`).
- Most of these functions matched on 95032, where the getter was a call: replace the call by the `__forceinline` body, then fix offsets (tables: 1468h -> 1448h, 1470h -> 1450h, 1518h -> 14F8h, 1520h -> 1500h,
  1298h -> 1260h, 1180h -> 1148h, F98h -> F60h, 2D0h -> 298h; monster data: AI control 38h -> 30h) and `unsigned char` ids that are `int` now. 0x1403D9D60, 0x1403D7030, 0x1403F5EB0, 0x14040FEA0 and 0x140414E50 went that way.
- A local struct filled after the getter shares its stack with the block only when it stands in a scope of its own (0x14040FEA0).
- **No stack cookie although a style is stored in a struct whose address is passed on** (0x1403F6E40): a plain 12-byte struct without a pointer counts as a buffer for /GS, and so does every struct that holds one. The original's doesn't:
  give the style a base class (`struct Base{uint8 a,b;int c;}; struct Style:Base{uint8 d;}`) or a constructor, and the cookie is gone. Write the block's tail as separate ints, not `int a[11]`, for the same reason.
- **Rolls next to it**: `mov ecx, r8d` before the high half is stored, then `mul r8d` and `sub ecx`: go through the limited helper (`if (nMax <= 0) return 0; if ((nMax-1) & nMax) return Roll(p) % (unsigned)nMax; ...`) with a roll that stores through a
  `union { uint64 l; struct { uint32 low, high; }; }` and returns `pSeed->nLowSeed`. That alone finished 0x140437020 (943 bytes), which had 2,400 permuter edits behind it.
- **"Is it dead" helper** (0x140349210): `if (!p || (p->flags & 0x10000)) return true; switch (type) { case 0: ...; case 1: ...; } if (p->flagsEx & 0x4000000) return true; return false;`. With `return (x & y) != 0` at the end the whole dead path stays
  hot and lands in the middle; with the two returns it moves behind the live path as in the image.
- **Only the difficulty is used and the version is read later in the function** (`movzx ecx, byte [game+106h]` at the later call, not before the getter): the getter must set `nFirst` alone. With the other defaults in it the compiler
  reads the version early and keeps it (0x1403DDBB0).
- **`mov ecx, r; test ecx, ecx; cmov` on the difficulty with the tables in rax**: `unsigned int nDifficulty = GetStyle(...).nFirst; int nIndex = D2_Max(nDifficulty, 0); nIndex = D2_Min(nIndex, (int)nCount - 1);` (0x140389370, 0x1403F8E20).
- **The next call's version loaded before the last result is stored** (`call; movzx ecx,[game+106h]; mov r9d,ebp; mov [rsp+98h],eax`): keep the result and the version in locals, `const int nMin = F(..); unsigned char nVer = p->nVersion; t.nMin = nMin; t.nPct = F(nVer, ..);` (0x1403F8E20).
- Open, the same place in 0x1403DF370, 0x1403E0A90 and 0x1403E20D0: the bucket loop of a hash map copied to the stack (notes in `queue/attempted/1403DF370/NOTES.md`).
- Functions with it: 0x140313B50 0x1403172D0 0x140318120 0x140349210 0x140349420 0x14034CA30 0x14035E240 0x14035F3C0 0x1403882D0 0x140388FD0 0x140389370 0x14038A2A0 0x14038AF60 0x1403D5DA0 0x1403D7030 0x1403D7340 0x1403D76D0 0x1403D8640 0x1403D8960 0x1403D8CA0 0x1403D9070 0x1403D96F0 0x1403D9AB0 0x1403D9D60 0x1403DA0A0 0x1403DA410 0x1403DA780 0x1403DADD0 0x1403DB6C0 0x1403DCA80 0x1403DDBB0 0x1403DDD40 0x1403DE390 0x1403DE760 0x1403DEAC0 0x1403DF370 0x1403E0A90 0x1403E0D30 0x1403E2880 0x1403F5EB0 0x1403F6E40 0x1403F8E20 0x14040F700 0x14040FAC0 0x14040FEA0 0x140410790 0x1404118E0 0x1404123C0 0x140414E50 0x14041A6F0 0x140423860 0x140437020 0x140466510 0x14046FD70 0x140473C90 0x140473E50 0x1404740B0 0x140474A80 0x140475060 0x1412CBDB0 0x1412CBE80 

## Placing things in the world: 0x140B51B50 and its callers (2r-l38k, 2026-12-25)

0x140B51B50 makes a matrix from a position, a rotation and a scale; about 45 functions call it, most of them open. Solved: 0x14058C850, 0x140585910, 0x14058DF20, 0x14058E0E0, 0x14057EC10.

- **It returns the matrix by value**, through an inline `Compose(Vec4 vPosition, const __m128& qRotation, const __m128& vScale)` with the **position by value**. That puts the four floats, the rotation and the scale in
  the image's order. With the position by reference the loads and stores are mixed differently and nothing else helps (0x14058C850).
- **Vec4 has constructors**, `Vec4(const Vec3& v, float w)`. As a plain struct with braces it brings a stack cookie that the original lacks. Pass a function's Vec3 result straight on (`Translation(p->GroundPoint())`): a local of
  it is read from the stack, the direct argument through rax.
- **A rotation from an axis and an angle**: sine and cosine in one small struct (`SinCos t(fAngle * 0.5f)`, with a member initialiser list); as two floats xmm6 and xmm7 are swapped. Name all three, rotation first, then position,
  then scale, and hand rotation and position to `Compose` by value (0x140585910).
- **A matrix copied to a second place before the next call**: the helper that uses it takes it by value, and that helper calls 0x1407EA880 itself, as a statement of its own (0x14058DF20).
- **0x14080BA10 (make an entity for a model) is inlined** where 0x14080AE50, 0x14050DC70, 0x1404E5750, 0x14069B910, 0x1404BA490 and 0x14058D6E0 follow each other; its verified source is the body to use.
- **A register stored to an unread parameter's home slot** at the start of a callback: one read of the parameter whose value nothing uses (0x14058E290, as in 0x14031F470).

## The order of the assert blocks: an object with a destructor (2r-l35k, 2026-12-25)

- **Everything equal but the order of the cold assert blocks**: declare an object with an empty destructor at the start of the function,
  `struct ScopeObject { ~ScopeObject() {} };` and `ScopeObject tScope;`. It makes no code, but the compiler then lays out blocks as in a function
  with cleanup, and the assert of a later (inlined) helper comes first after the return. The original had such an object in scope (its scoped or
  optional types); which one isn't known, so label it `non-original`. 0x1403CA330, 0x14031F470, 0x1403B1440, 0x1403CAAD0, 0x1403EDE80, 0x1403EDFE0,
  0x1403EFD80 and 0x140393F20 were stuck on nothing else. It doesn't matter in which scope the object stands.
- **How the order comes about without one**: `D2_ASSERT(p); f(p);` blocks go to the end in source order. The halt of `if (p) { f(p); } else D2_ASSERT(false);`
  (or `if (p) { ...; return; } D2_ASSERT(false);` in an inline helper) comes before all of them, but only for the first such test and only when no
  other code stands behind it in the source (an `else` branch further down is enough to spoil it); any more of them go last, in reverse order.
- **A flag set just before the state setter, `mov byte [quest+30h], 1; lea rdx; mov r8d, 2`** (not `mov r8d, 2` first): write the flag through a pointer to the
  quest's own data, `D2Act2Quest1Strc* pQuestDataEx = &pQuestData->tQuestDataEx;` (0x1403B0780, 0x1403C9270). The same pointer keeps a compare with
  `bNotIntro` from moving up over the stores (0x1403E6410) and orders the stores around UNITS_GetRoom (0x1403B8CD0).
- **`test [rax+r8], 1; lea rax, [rdx+1]; ...; and ecx, 7`** in two quest state tests in a row: the bit index is an `int` (`const int nBit = nQuest * 16 + nState;`),
  not a `long long` (0x1403C8C40).
- **`QUESTS_GetQuestData` that loads the quest control before `test id, id; js`**: `D2_ASSERT(nQuestId >= 0); if (!pQuestControl) return nullptr;` after
  `pQuestControl = pGame->pQuestControl;`, not `if (nQuestId >= 0) { ... } else D2_ASSERT(false);`, which sinks the load.

## Sources from build 95032 that need a small fix on 91923, and static nodes without a barrier (chat 2r-l32k, 2026-12-25)

- **About 240 open functions matched on 95032 and need little on 91923.** `python contrib/lane32/ported.py` lists them, closest first; `contrib/lane32/fix.py VA` judges the kept source and applies plain
  marker and name fixes. Most took a minute each. What changed, over and over:
  - The message manager (0x140B8B7B0): offsets from about 0x50B000 up are lower (0x50819C is unchanged): 0x5162F0 is 0x515E40, 0x50B4A8 is 0x50B1F8, 0x50BD50 is 0x50BAA0, 0x512B68 is 0x5128B8, 0x554418 is 0x553F48.
  - A UI panel is 8 bytes smaller before 0x1A0 (0x1A8 is 0x1A0, 0x208 is 0x200). The `bgs` hash table has a flag of its own behind it (`struct FlaggedTable { Table t; bool b20; }`), so what follows moves by 8.
  - Empty texts in the launcher's error reports are real texts now (`"[INTERNAL] Pending request"`): the brief names them. The build's own texts are "3.0.91923", "RELEASE" and March 3, 2026.
  - An int state became a bool, an argument that nobody reads is gone, or an array's element changed size.
  - "is marked 0x... but the original uses 0x...: outside the image" is only the shift after an earlier difference. Don't change that marker.
- **`data reg_map: 4 byte(s) differ, first at +0x14`** (sljit): only the padding behind the table differs. Define `reg_map` after `reg_lmap`, so that it ends the section.
- **A static node filled on the first call, whose constants our compiler moves to static data** (EnTT's `meta_factory::data` and `func`, 51 functions, 0x1407FB590 to 0x1407FE9A0): no barrier is needed. Write the
  guard out and fill an `extern` node with a constructor's initialiser list (0x1407FC3A0, 0x1407FE6C0). `extern __declspec(align(16)) Node g;` before the plain declaration gives `movdqa`. The 1404E3740 kin still have the barrier.
- **Registers of parameters that are only passed on, in the wrong order** (rbx for the last one instead of the first): one of them is a struct with one member, an id. Try each parameter in turn (0x140E81A00, all ten registers at once).
- **The original reads a parameter's own register after a call**: the small callee's body belongs in the unit, `static __declspec(noinline)` with its address (0x140168EC0 with 0x1400F5790).
- **`[rdi+rax]` where ours has `[rax+rdi]`** settled by where a second table pointer is read, not by the expression itself (0x14078E0E0).

## Repairing sources ported from build 95032 (2r-l31k, 2026-12-25)

About 370 functions in `queue/attempted/` have a history entry by `port-91923`: their source matched on 95032 and the build changed the function. Most need one or two of these edits.

- **`cmp byte [0x141DDF000+n]` where ours calls 0x1400A03E0**: `inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }`.
- **`mov rax,[0x141DEBD08]` / `[0x141DEBD10]` where ours calls 0x140180070 / 0x140180360**: read the global; the getters are inlined.
- **`lea rax,[0x141DCF310]; shl rcx,0xA; and edx,0x7F` before 0x140067470 or 0x140067700**: pass the table of the unit's type, the bucket, the id and the type (`CLIENT_FindUnit`, `CLIENT_RemoveUnit` in 0x1401B4240, 0x1400FE030).
- **`mov byte [rsp+30h],0x4A; lea rcx,[rsp+30h]; mov edx,1; call 0x140120D50`**: a plain `inline` function (not `__forceinline`, not a local of the caller) that takes the message by value and sends its address and size: the message then sits in the home slot, and the tail call after it stays (0x14012D9C0, 0x140144890, 0x140147B00).
- **0x140111770 returns the link now**: `inline unsigned int GetFlags(a, b, mask) { unsigned int n = 0; if (pLink) n = pLink->dwFlags & mask; return n; }`. With `? :` the compiler makes `test byte [rax+4],8` (0x1400E5190, 0x1400D24E0).
- **0x1400F5790 returns the record** (type at +4, owner at +0xC). A caller that keeps r8 or edx across the call needs its body in the unit (0x1401071F0, 0x140181AC0).
- **Data tables moved**: missiles 0x1158/0x1160 to 0x1120/0x1128, pet types 0x12F8/0x1300 to 0x12D8/0x12E0. State lists: 0xD0/0xD8 to 0x90/0x98. A skill has eight more bytes before its level (level at 0x40).
- **An assert instead of a null check, or the other way round**: `je` to a halt block at the end of the function is `D2_ASSERT(p)`; ours returned 0 (0x1402D7610, 0x14018D6D0).
- **Type-erased storage managers** (`case 3`): `*(void**)p->pFunctor == *(void**)pDst` against `p->pFunctor == pDst`; the two swapped places (0x1405D0A00 and its family).
- **The panel event: `je; movabs rdx,A; lea rcx,...; jmp; movabs rdx,B; lea rcx,...` where ours has two `cmove`**: don't choose the text and its hash; make the whole event in each arm and return it
  (`inline Event Make(bool bOpen) { if (bOpen) return Event(Hash("PanelManager"), Hash("OpenPanel")); return Event(Hash("PanelManager"), Hash("ClosePanel")); }`). The arms are merged after the compiler has decided about the `cmov`.
  The constructor sets the names, then `bEnabled`, then `pData`; where that puts the zero in a register, leave `pData` out of the constructor and set it, then `bEnabled`, after the call (0x140166740, 0x140165340).
- **A global pointer kept in a register before a loop and read again only after the call that changes it**: declare it `static T* g_...; // 0x...` instead of `extern` (0x140934310).

## A faster walk for near misses (2r-l33k, 2026-12-25)

`contrib/permute/fastwalk.py VA source.cpp 40` makes the edits of `steps.py`, but compiles 16 at once and ranks them by differing instructions only: 1,500 to 2,000 sources in 40 seconds on four cores, where `walk.py` manages about 80 in
nine minutes. 40 seconds show whether a function moves at all. It took 0x1403DADD0 from 5 to 3 (the loop's form did the rest). `fastwalk_reduce.py VA good.cpp base.cpp out.cpp` takes back every edit that isn't needed; do that before you
submit, and label an empty loop that has to stay. The score doesn't know the judge's dropped arguments, so a score above 0 can be EQUAL: ask `match.py --scratch`.

## Only the registers differ: give a value more weight (2r-l35k, 2026-12-25)

`contrib/regonly.py` lists the attempted sources whose operations are the image's in the same order, so that only registers, stack slots or two neighbouring lines are left
(1,122 on this day). `contrib/weight.py <VA> <file.cpp>` then tries, at every statement of the function and for every whole-number or pointer local and parameter `x`:

    // non-original: an empty loop (no code is left of it), for the weight of x in the choice of registers
    if ((int)(long long)x)
    {
        for (int nOnce = 1; nOnce < 2; ++nOnce)
        {
        }
    }

- Nothing is left of it in the code, but `x` counts as used once more there, so it's served earlier when registers are given out. At most two in a function, labelled.
- **The home slots of parameters the link folded away.** stb_image's PSD and TGA loaders (0x140B7FFE0, 0x140B7F170; 5.9 KB) spill locals into the slots of parameters 5 to 7, which
  nothing reads. Declare those parameters (`int req_comp_folded, void* ri_folded`) and give each one such a loop: then the compiler treats their slots as free room. Unused parameters alone don't.
- **Write the loop with `nOnce < 2; ++nOnce`, not `nOnce; --nOnce`.** The second form brings a zero with it, and that moved an `xor ebp, ebp` in the entry block of 0x140B7F170.
- 0x140FAA190: `tLow.x` of the cell range needed the weight, then the grid pointer was spilled as in the original. Struct members work as `x` too; weight.py only tries plain names.
- It doesn't help an xmm register, nor a pair where only two neighbouring lines are swapped.

**The order of the operands of `andps`, `cmpneqps`, `mulps` and an address's base and index** follows the order in which the compiler first met the two values, not the order in the
source. A copy or a reference decides that: `const __m128 x = v.m;` at the top of the helper (0x140F994B0), a mask read through `const __m128& vMask = tMask.m;` (0x140FAA190),
`T* const& r = p; r[i]` (0x14048D2B0), and a zero that's a local of the right block, handed to the helper (0x140F994B0).

**A copied-in callee whose recorded form takes a one-member struct by value** makes the caller build that struct. Give the callee its recorded form and call it through a cast to the plain
pointer's type; the call stays direct (0x1403122E0 with 0x14075C470).

**A list that's read again after a call to a copied-in callee**: a self-store in that callee (`pTables->nRecords = nRecords;`) is accepted when it's labelled, the callee is equal at its own
address and the note gives the address of the second read (verifier.md, section 5; 0x1400EE680).

## Finishing old near misses on build 91923 (2r-l35k, 2026-12-25)

- **The callee's body in the unit.** When a function's registers differ around the one call to a constructor or helper of ours that is already verified, put that function's
  whole body in the unit, its class in an unnamed namespace and the function `__declspec(noinline)`: the compiler then knows which registers the callee leaves alone, as the
  link did. 0x141290B40 (805 bytes) went from 58 differing instructions to equal, 0x141289D00 needs it too. `contrib/callee_body.py TARGET CALLEE` builds such a source from the two
  recorded ones. It does nothing for the swap of the constant zero and the parameter in the 0x14128DB80 family.
- **Markers that the port left wrong.** `is marked X but the original uses Y` with no differing instruction is often a folded function or a moved table: the deleting destructor
  0x1400784A0 is 0x14006E660 now (0x141288780, 0x141289D00), two tables of 0x1402BACD0 had moved. Read the table in the image before you change it, and declare it without its
  values if the unit's copies stand next to each other.
- **A drop in size with the right shape can be the new build's own change**: an object 8 bytes larger, one more member, a flag behind a table. Compare the stores one by one.
- **Parameters that the link replaced by constants**, whose home slots the original still uses for spills: `int nFlags = p_nFlags = 15;` and use the local (0x1402AC100, 716 bytes).
  Assigning the parameter, or a reference to it, does not do it.
- **A use that leaves no code**: `if ((int)(long long)this) { for (int nOnce = 1; nOnce; --nOnce) {} }`. The narrowing cast is what makes it count; `if (this)` does nothing (0x1412A6AB0).
  So when `contrib/automut.py` ends at 0 with a `di:` rewrite, try this in place of its barrier.
- **Take old steering out first.** Many sources that hold `volatile`, a barrier or `__restrict` from build 95032 are equal without it now, or close (0x14069CFA0, 0x14029F9F0, 0x1400D7530).
- **A 64-bit seed stored as two halves**: through a union of `unsigned long long` and two `unsigned int` (0x140323D70).
- **`if (first == last) return;` in front of a loop helper** makes the captured values load after the compare; without it they load before (0x14021D7B0).
- **`x*x + y*y` with the two products in each other's registers**: `float f = x * x; f += y * y;` (0x1400EEF00). `lea ecx,[rax]; cmp 1; cmp 5` against `sub`: two early returns,
  `if (n == 1) return false; return n != 5;`, not a switch (0x1400B5C60).
- **Table entries come in all the time.** A source that only waited for one is equal the day it lands: match.py over your own old near misses again (0x1403AB230, 2,037 bytes).

## All known changes at once for the functions that came back (2r-l32k, 2026-12-25)

`contrib/lane32/scan.py` puts every open function ported from 95032 in /tmp/scan/work, applies each edit it knows (panel table, unit tables, packets, atomics, bodies that are verified by now, moved offsets), compiles each once and writes
`distance VA size area`, nearest first, to /tmp/scan/result.txt; about 220 functions in two minutes. `offs.py VA` moves a displacement in the source where the listings differ only in it. The scripts look for each other in /root/s, so copy the folder
there (with `vary.py` from contrib). What its list needed beyond the lines above:

- **A callback stored at +0x80 of the state list where ours calls 0x140255AD0**: the setter is inlined.
- **Data tables from +0x298 up are 0x38 lower** (0x2D0 to 0x298, 0x1160 to 0x1128, 0x1298 to 0x1260, 0x11E8 to 0x11B0), the ones from +0x1300 up 0x20.
- **A test of `(flags >> 6) & 1` on a JSON value that the original lacks**: the unsigned and int getters no longer check the kind.
- **A hash table with a `bool` behind it**: 0x28 bytes where ours has 0x20, and everything after it 8 higher (the session and service classes at 0x14128xxxx).
- **`mov r8d,1` before 0x1412A3200 and a zero third argument before 0x1410C9270**: the callee lost a parameter.
- **A long call to `InitAsDefaultInstance` at the end of a generated `AddDesc` that the original lacks**: the message lost its one sub-message; leave the call out.
- Before you submit a source that has waited in queue/attempted, look for `_ReadWriteBarrier();`, `__restrict` and `volatile` in it: many old ones hold a form that has been refused since. `contrib/lane32/clean.py VA` looks.

## Old-build sources on 91923, shared handles without a barrier, state in one object (2r-l31k, 2026-12-25)

What the move changed, seen in 30 repairs in 0x140050000 to 0x140200000. Try these first on a source that matched before the move:

- **`D2DataTables` is shorter.** The moncalc table and one 0x20-byte table are gone, so all behind them moved: skills 0x1A0, events 0x1C0, compcode 0x1E0, monai 0x200, colors 0xD50, MonPlace 0xFB8,
  skill link 0x11C8, charstats 0x1240, overlays count 0x1230, states count 0x298 (0x1401F8B00, 0x1401FA080, 0x1401FABD0). charstats lost its last two columns (record 0xD0).
- **A state list** has its callback at +0x80, set directly (it was 0x140255AD0), its two lists at +0x90 and +0x98, and its state bits at +0xAF0 (0x140179D00, 0x140185CE0, 0x1401B4C40). A skill's level, owner and
  charges are at +0x40, +0x4C and +0x54.
- **0x140067470 and 0x140067700** take the table and the bucket as well: `f(&g_0000000141DCF310[nType], nId & 0x7F, nId, nType)`. A getter without arguments that is gone was inlined: the panel's unit is
  `g_0000000141DEBCF0 ? GetUnit(g_0000000141DEBCEC, 1) : nullptr` as a `?:`, not as an early return (0x140143DA0).
- **The scrambled pointer at 0x141DEBBA0** is a plain pointer now, and the byte codec with its table in callbacks is gone (0x140091360, 0x140143DA0).
- **0x140120D50** takes a packet and its size; its callers build the packet in place, `#pragma pack(1)`, in an inline function of their own, which lets it share a stack slot with another local (0x140147BA0, 0x140199CC0).

Shapes:

- **A global read again after a store to an array element**, where the source had a barrier: the globals are one object. With the flags, the ids and the stack of closed ids as members of one struct at 0x141DEBC30 the
  compiler reloads by itself (0x140147BA0). Try it before anything else when globals lie close together.
- **A count kept in a register across a call that was given its object's address**: put the callee's own body in the unit, with its marker and `__declspec(noinline)` (0x140170660 in 0x1404E7DE0 and 0x1404E8BB0,
  0x1401406C0 in 0x140144720). The original's link step knew what the callee leaves alone.
- **The shared count's release**: `static int Decrement(long* p) { const int n = _InterlockedExchangeAdd(p, -1); return n - 1; }` compared with 0, for both counts. Everything through one local, or, when the object was
  handed to a callee, the first test through the member and a local only from `Destroy` on.
- **A returned handle that is read through rax**: bind it to a `const Shared<T>&` parameter of an inline function (0x1404E8BB0). For a callee with a dropped stack argument, a free function with the result's address written
  out lets match.py compile the copy without the argument.
- **A key loaded before the null-bucket test**: `const int n = nKey;` as the first line of the inline `Find(const int& nKey)`; after the test: the same line below it (0x1404EB190, 0x1404EE3E0).
- **A flag cleared in the middle of a destructor**: a member of its own type, whose destructor clears it, between its neighbours (0x140077490).
- **`mov reg, [flag]` early and the state stored after it**: take the flag into a `const int` before the store (0x1401660D0).
- **`if (row->x < 0) Default(u);`** next to an inlined `Default`: the second one is a call of the out-of-line function (0x1400F88A0, 0x1400F79B0).
- **`call f; <epilogue>; ret` in the original where ours ends in `jmp f`**, while another branch of the same function does end in a jump: a local whose address was handed out is still in scope at that call. Declare it at the
  top of the inlined helper, not in the block that uses it (0x140161FD0, the panel event).

## Loops, tables and guards of fresh functions (2r-l38k, 2026-12-25, second)

- **Walking every node of a hash map and then clearing it** (0x140B8B4E0): use the global map's members directly, not a reference to the map, or its
  loads aren't shared between the two loops. The first bucket is found by a struct's `SkipEmpty`, the next one in the loop itself with a plain local
  node: `p = p->pNext; if (p) continue; if (++it.ppBucket >= it.ppEnd) break; p = it.Scan();`. That gives one threaded exit and one that is tested again.
- **A register saved before the first volatile read** where ours reads first (0x140B8B4E0, 0x140B8B350): still open. A barrier in front of the read gives the bytes, but the verifier refuses barriers under any name.
- **`mov rcx,rax; lea edx,..; mov rax,[rax]; call [rax+8]`** where ours loads the vtable into r9 at the end: `// iblis: std:c++17` (0x140B8B350).
- **A loop in two forms, by two rounds or by one, chosen on `n & 1`** (0x141322280, RC5) was unrolled by the image's compiler. Write both loops; keep the
  parity in a local with an empty loop between it and its test, or the test becomes `test cl,1`; the paired loop steps its pointer after each round.
- **Range insert into a vector of 16-byte elements** (0x140C98AD0): `and r8,-16` on the size of a memcpy is `(pFirst + n - pFirst) * 16` with an *unsigned* n;
  read the end of the assigned part into a const local before the copy.
- **A stream's iterator pair as arguments** (0x1412D1910): pass the two iterators by value to an inline function that hands their addresses on, and let the callee
  return its string by value (`mov rdx,rax` after the call). A second vtable store in a destructor goes away with `__declspec(novtable)` on the base.
- **A table lookup whose version and id stay in ecx and edx** (0x1404DE780): pass them by value to an inline function that has an empty loop in front of the assert.
- **A parameter that is replaced by another one** (`mov rbx,rdx; ...; mov rbx,r8`, 0x140278F70): copy it into a local first; it also moved an unrelated value
  from edx to r8d. `add eax,-3; cmp eax,1` there is `n == 3 || n == 4` in an inline function on an unsigned parameter, and the state test asks the stat list in
  a function of its own.
- **A 16-byte iterator that is copied before a call** (`movaps xmm0,[t]; movdqa [t],xmm0`, 0x140B9F130, still open): by-value parameter, `alignas(16)` locals and an
  empty loop between writing the iterator and the call.

## Look-alikes, old sources that were never paired, copies of a name (2r-l31k, 2026-12-25)

- **Sources that the move left behind.** `refs/d2r95032/` holds verified sources whose function the move did not find again. About 55 of them (monster AI at 0x14043CDE0 to 0x140461AC0, a few panels) are still in the image and only changed
  more than the search allowed. Compare runs of four neighbouring instructions with addresses blanked: from 0.65 up nearly all of them went over by address and offset alone, below that the feature getter or the unit registry had been inlined.
- **Compare open functions with solved ones by shape, constants blanked too** (registers and mnemonics kept, every number and displacement replaced by `#`). That finds the same template with another size, string or slot number: a ring of 2 and of
  0x400 items (0x1405F3D00, 0x1405F31D0), another table slot (0x1412E3A70, 0x1412D9AC0), another JSON key. The port is then a list of addresses, one or two sizes and a string.
- **An unused or renamed copy of a parameter breaks a register tie.** `const float* const pResult = pOperands;` at the top, returned at the end, put the operand pointer in r8 and the count in rdx in 0x1409C3C10 after more than 700 other forms had
  failed. It is ordinary code, so try it before any filler: a copy at the top that is not used, one that takes over the last use, one that takes over all of them.
- **The nearer of two iterators** (0x1405F31D0): point at one, then overwrite the pointer (`pNearer = &b; if (b.Distance() >= a.Distance()) pNearer = &a;`) where `?:` gives the other order of the two distances.
- **The panel functions** (0x14012D240, 0x14012B230): the event is made whole in each arm (`if (bOpen) return Event(...); return Event(...);`), which keeps the branch; the panel table is read directly. With two panels in one function
  (0x14012AB40) the compiler goes over to an rbp frame at exactly this number of uses of the frame, and nothing tried brings it back.
- **Draw helpers instead of one body** (0x14011FEC0): a flag read in a helper of its own block changes which of ebp and esi it gets.
- **`switch` with one `return` for each case** keeps one load and two compares (0x1407AACB0).
- **A store through the outer name, reads through a local pointer**: `q->tEx.n = 0;` while the reads go through `ex` keeps the store in front of the next flag read (0x1403CACC0).
- **Barrier helpers that nothing uses** are enough to have a source sent back (0x1403F8E20, 0x1403DADD0, 0x140500D70): take them out before you submit.
- **A value passed for an argument that nobody reads**: the number you pick steers the order of the other setups. A value loaded from the object (`pRegistries->n00`) gave the original's order in 0x14005A4C0 where 0 and true did not.
- **JSON getters** lost their `IsUint()` test in 91923 (0x14009A6F0, 0x14009A8E0, 0x14012B230).
- **`if (p) for (p = p->pPrev; ...)`** in a "next" helper lets the loop's exit run through (0x1400AC1A0, 0x140283BA0).

## EnTT pools: the real templates match at once (2r-iyeu, 2026-12-23)

Addresses in this section are build 95032's; the shapes hold for the same functions in later builds.

- **Storage emplace functions** (0x14052E9B0, 0x140612E10, 0x1405FD630, 0x1405A4970, 0x1406F7BA0, 0x14070E0C0): use the real `entt::basic_sparse_set`, `std::vector` and
  `entt::sigh` with `#define _HAS_EXCEPTIONS 0`, a `std::allocator<C>` specialisation on the game's allocator, and `_Emplace_reallocate` and `_Xlength` declared as
  specialisations. A plain `tInstances.push_back(C())` or `emplace_back()` then matches, unused `push r15` included.
- **A copy or move constructor written by hand runs the default member initialisers.** Put the defaults in the default constructor's initialiser list when the
  copy only calls a function; otherwise the in-place path fills the element first (0x1405A4970).
- **Put the callee's body in the unit when the original keeps a value in a volatile register over the call**, or lets the callee choose it: here the copy
  function's body made `push_back` keep the end pointer in rcx (0x1405A4970).
- **`memmove` in the grow path means a trivial component**: a struct with a default member initialiser isn't trivial, and the standard library copies it in a
  loop. Leave the member bare and push `C()` (0x1406F7BA0).
- **When the grow path is inlined** (0x1406F7BA0): write `_Emplace_reallocate` and `_Change_array` out as `__forceinline` specialisations with the library's own body.
- **When `emplace_back(value)` isn't inlined by itself** (0x140828910): an explicit `__forceinline` specialisation of `emplace_back`. Which accesses go through
  `auto& tData = _Mypair._Myval2` and which through the member path settles the registers.
- **Order of a string's empty state** (0x14070E0C0): size, data pointer, then the first character and the capacity in either order. With size and capacity side by side the
  compiler merges them into one 16-byte store.
- **A value loaded before the element's index is computed** goes by value through a small inline member (0x1405FD630).
- **Search from the last hit** (0x14070A510, still open): `return pBegin + pTable->nEntries` and a separate `pFirst` put the key in edx and the entry in r9 as the original has
  them; left are the table and entries pointers in swapped registers, and the constants one xmm register too low.
- **Unused arguments**: the value given to an argument that the checker drops steers the order of the other setups (0x1410C0AA0, 0x1410C0220). An unused register
  parameter whose home slot the original avoids stays reserved with `void* p = pUnused; (void)p;` (0x1410C0220).
- **Image-block converters** (0x1410BE640, 0x1410BE7B0) need no barrier: `for (int i = 0; i < 2; ++i) n *= aSize[2 - i];` alone matches.

### libwebm (0x140768000 to 0x140773000), chat 2r-l34k, 2026-12-27
- **`new (std::nothrow)` that keeps its own null path**: write the inlined operator new as `void* p = pAllocator->Alloc(n, 16); if (!p) return nullptr; return p;`.
  With a plain `return pAllocator->Alloc(...)` the null test merges with the constructor's. Solved most of the allocating functions there (0x14076CD90, 0x140768AA0, 0x14076A5C0).
- **ParseElementHeader's overflow check** is libwebm's own rollover form: `const unsigned long long nCheck = static_cast<unsigned long long>(nPos) + nLength; if (nCheck > 0x7FFFFFFFFFFFFFFFULL) return -2; nPos += nLength;`
  gives `movsxd rax` where adding first gives rdx (0x140769840).
- **Two address-taken locals of different blocks that share one stack slot in the original but not in ours**: make them one variable. Declare it in the enclosing block
  and pass it to the inlined helper by reference (0x14076D7C0, a double read in three arms of a switch).
- **Register priority**: using a parameter through a reference to a local copy (`T* q = x; T*& p = q;`) moves it up or down the allocation order (0x14076D2D0).
- **`call r10` / `call r9` for a virtual call**: read the function pointer from an explicit vtable struct into a local first (0x14076E080, 0x14076C800).
- **Copies of address-taken variables taken right after a loop** give the register copies at its exit.
- Open: in 0x14076B860, 0x14076DC60 and 0x14076F030 our compiler hoists the check's constant out of the loop into a callee-saved register; the original loads it at the compare.

### UI message handlers and small levers, chat 2r-t5vn, 2026-12-27
- **Name hashes: write 0x14005FAB0 with its body, recursively** (0x140C58530): `inline unsigned long long sub_000000014005FAB0(const char* p, unsigned long long n) { return *p ?
  sub_000000014005FAB0(p + 1, (n ^ (unsigned char)*p) * 0x100000001B3ull) : n; }` and `HashName(sz) { return sub_000000014005FAB0(sz, 0xCBF29CE484222325ull); }`. The compiler folds the
  first character into the seed at each call, as the image has it, and it needs no noalias, volatile or `__restrict`. It gives the original's call-saved registers.
- **`else if` between the message states** when the image jumps from the first state straight to the base handler (0x140188380).
- **A pointer-to-struct global instead of `int*`** (0x1400A1990): `struct Map { int nSeed; }; extern Map* g_X;` and `g_X->nSeed` swaps the load of the pointer with the zeroing beside it,
  where `*g_X` of an `int*` does not. The two are alike in the source and cost one try.
- **Store order against pointer loads** (0x1400D98F0): when the image keeps a value over stores that ours reloads, the global is a file static whose address nobody takes: `static T g_X;   // 0x...`.
  Low yield as a sweep (740 sources, 1 usable).
- **Getters with a null check** as `if (!p) return X; return p->field;`, nested exactly as the Debug program nests them, instead of a ternary at the call.
- **The common path first**: a helper that returns 0 on an empty buffer goes `if (n) { ...; return nRead; } ...; return 0;` when the image keeps the full path in line (0x1400A1990).

### Release functions from the Debug build's sources, chat 2r-w4zu, 2026-12-27
- **contrib/debugdraft/pairs.tsv** pairs 23,000 Release functions with their Debug twin. About half of the open functions have one, and Iblis-2R-Debug has its source.
- **What the Release build inlined**: if every direct callee of the Release function has a known twin, then each other callee in the Debug source is inlined, whatever its size.
- **Debug asserts survive as the retail halt.** `BC_ASSERT(x, ...)` in the game's own files (paths with `\Source\D2`) is `D2_ASSERT(x)` in Release, `assert()` there too.
  Asserts in the shared libraries' headers (the fog narrowing cast, the array and string checks) are gone. The number of jumps to the halt blocks is the number of asserts that stay.
  A function with no halt in the image keeps none, also none of its inlined callees'.
- **Trailing arguments**: the Release prototype in the tree often has fewer parameters than the Debug one (allocators, unused flags, stack arguments). Take the tree's and leave the rest out.
- **`_mm_mfence()` in the inlined std::atomic store** sits in an arm that never runs. Leave it out: the code is the same.
- **Members move**: a D2 struct is often 4 or 8 bytes shorter in Release (no debug tag). One shift for all members past a point often settles it.
- **Members that moved, read from the image's own accesses**: ItemData fields from 0x1C on are 8 lower; the game record from 0x1D8 on 8 lower (0x21E0 is 0x21D8); the room pointer 0xB0 is 0xA8.
  `contrib/debugdraft/hfix/` has 78 small helpers with the Release offsets.
- **Data table getter** (Debug 0x140924590, Release data at 0x141D259C0): the table slots are 16 bytes, `g_aDataTables[nArg1].pDataTables`, with an index check 1..3.
- **A callee declared `bool` whose body returns an integer**: Release callers use the byte as it is. Declare it `unsigned char` in the caller's unit.
- **A void wrapper drops a value**: when the Release code keeps rax over a call that the Debug source calls `void`, give the wrapper (and the ones around it) the callee's return type.
- **Put the matched callees' bodies into the unit first, before any other rewrite.** 1,130 of the 9,441 open functions use a volatile register after a direct call (rcx, rdx, r8 to r11, xmm1 to xmm5):
  the link step knew that the callee leaves it alone, and no source form gets there while the callee is a plain declaration. `python3 contrib/known.py VA` lists those calls,
  `python3 contrib/known.py VA cand.cpp > x.cpp` writes the unit with the bodies in, and `all` at the end adds every small matched callee (their writes were known as well).
  Of the first 305 drafts 87 moved closer, 38 of them by more than ten points (0x14043B420 0.37 to 0.74). 0x140AE2CB0, 0x140AE42B0, 0x14099BB50, 0x14046B330, 0x1403139F0 and 0x140B56B50 were equal at once.
  When the callee is still open, match it first. `contrib/debugdraft/known_callees.tsv` lists all such calls.
- **One symbol per global.** When helpers sit in namespaces of their own and two of them declare the same global, the compiler sees two variables and reads the pointer twice
  (`cmp qword ptr [g],0` … `mov rcx,[g]` where the original keeps it in a register). Declare it once and write `(*(T*)&dbg_X::g_…)` in the others. 0x140149530 and 0x1401475E0 were equal at once,
  24 of 109 tested drafts moved closer. `contrib/debugdraft/uni.py` rewrites a unit that way.
- **A function whose address is stored or passed stays a plain external declaration.** A `static __forceinline` copy of it is compiled as a second function and changes the target (0x1403139F0, 0x1401475E0).
- **Dropped stack arguments are only tried for a callee declared outside every namespace** and called by one name. Move its declaration to the top of the unit, with `void*` for types it does not know there
  (`contrib/debugdraft/flat.py FILE` does it). 0x1400A9970 was equal at once.
- **`-1` for an `unsigned int` parameter** is `mov r9d, 0FFFFFFFFh`, for an `int` one `lea r9d, [r8-1]` when a zero is at hand (0x1401DA3F0).
- **A matched callee declared `bool` in the caller's unit but `unsigned char` in its own** (or the other way round) changes how the caller handles the result (`xor al,1` against `sete`): switch the return type
  in all copies of the known bodies at once (0x14013FE40).
- **A pointer cut to 32 bits on its way through a wrapper** (`mov r8d, esi` where the original has `mov r8, rsi`): the wrapper's parameter is a pointer, not an int. Argument 2 of AITACTICS_MoveToTarget (0x1403D4A30)
  and argument 0 of 0x14024D8F0 are pointers.
- **`// iblis: std:c++17`** was tried on 253 close drafts outside the renderer: only 0x140ABF8E0 (the tact library) moved closer, 7 moved away. Try it there and for the renderer, not for game code.
- **C library functions (FreeType, zlib, PCRE, curl)**: keep the unit in C (`// iblis: lang:c`) and the library's own macros; put the inlined callees in front as `static __forceinline`.
- **Pairs with a wrong callee**: when the Debug callee takes more register arguments than the call sites in the image set, the link is wrong or the argument is dropped. `p8.json` corrects 335 of them.
- **Unused locals, `x = x;`, empty `do {} while (0)`** from the Debug source come back from the verifier. `contrib/debugdraft/clean.py VA` removes them one at a time and keeps what still compares EQUAL;
  `w4.py FILE` lists what `/W4` says.

### Direct3D 12 device functions (0x1409A0000 to 0x1409EF000), chat 2r-k7wd, 2026-12-27
- **Compile every new source under both standards first.** In 0x1409B3DF0 one callee-saved register differed and 90 source forms did not move it; `// iblis: std:c++17` alone did.
  In 0x1409B4A00 it is the other way round: C++14 gives the original's allocator call.
- **One block for several objects**: a small `Layout` helper adds up offsets (`Add<T>(n)`), allocates once and hands out typed pointers (`Get<T>(nAt)`). For elements with a trivial constructor
  `Get` is a plain `return (T*)(pMemory + nAt);`: a loop of placement news that vanishes still swaps `[r15+rbx]` and `[rbx+r15]` somewhere else (0x1409B36C0).
- **Pipeline state streams** are the CD3DX12 subobject template: the type tag is set in the constructor, `operator=(const T&)` and `operator->()` reach the inner part (0x1409B3DF0).
- **The first descriptor struct in an inner brace block of its own** gives its stack slot back to the next one (0x1409B7830). The same goes for an error result that a log call takes (0x1409D5C20).
- **A value kept in a volatile register across a direct call**: the original saw the callee's body. Write the solved callee as `static __declspec(noinline)` with its marker (0x1409CEA10, 0x1409CE640).
- **Zeros from a second register** are a `bool a[13] = {}` member next to placement-new members in the constructor body (0x1409C44A0).
- **`inc al` after `sete al`** against a byte member is a two-valued `enum : unsigned char` in a ternary, not an int (0x1409B4A00).

### The shared text library (0x140771000 to 0x140776000), chat 2r-l34k, 2026-12-29
- **All registers pushed where ours saves them in home slots** (0x140773860, 0x140773960): the dropped byte buffer helper fixed both at once, 30 instructions each.
- **`bts ebp, 1Fh` for the "elsewhere" bit**: copy the length into a struct `{ unsigned nLength : 31; unsigned bElsewhere : 1; }`, set the bit there, store the struct (0x140773960).
- **`contrib/paramforms.py <VA> <source>` and `contrib/weight.py <VA> <source>`** settle sources that are right but for registers: two unused trailing
  parameters (0x140773A90), one empty loop (0x14076A0A0, 1,305 bytes, r14 and r15 swapped). Run both before releasing such a source.
- **`contrib/reshape.py`'s `if` form** (a condition passed through `inline bool Is(bool b) { return b; }`) moves a whole function's registers and frame; combine
  its places one by one with `vary.py` (0x140773F70, 0x50 frame and tail calls came right that way).
- **A tail call behind an object whose address was passed**: `__declspec(noalias)` on the callee that filled it (0x140773F70).

## EnTT views built inline: the search for the smallest pool, and where the temporaries go (2r-l31k, 2026-12-29)

- **The loop over the pools (`sar rdx, 2; sar rcx, 2; cmp; cmovae; add r9, 8`)** is `(std::min)({ pA, pB }, [](const auto* a, const auto* b) { return a->size() < b->size(); })` on the real
  `entt::basic_sparse_set` (0x140552410, 0x1404F9E80, which was 14 bytes off with a hand-written set). When the original loads the next pool first (`mov rax, [r9]; mov rdx, [r10]`), write
  `(std::max)({ pA, pB, pC }, [](const Set* a, const Set* b) { const auto n = b->size(); return n < a->size(); })` (0x140597BD0).
- **Pools stored before the call that gets the excluded pool**: fill a struct with the view's layout step by step (tuple in the constructor, then the filter, then the smallest) and hand it on as the view (0x140552410).
- **A temporary that must not share its stack slot with the pool list**: name the `std::initializer_list` in the same block as the call that takes the temporary (0x140552410).
- **A 12-byte vector result near the cookie**: an inline helper that returns the vector by value, and a setter that takes it by value, put the slots where the original has them (0x1405AF8A0).
- **Two locals in different blocks share a slot** only when each stands in a block of its own: braces around the last object of the function too (0x140485C70).
- **`cmp [mem], 0; ja` for an empty list**: test it in an inline that reads the global itself and returns `nSize > 0` (0x1400719A0, still open for its registers).

## Levers from the general grind (2r-l33k, 2026-12-29)

- **`movzx eax, byte [flags]; shr al, N; test al, 1`** is a one-bit member of a 16-bit bitfield (`unsigned short b : 1`) made an unsigned char: `static_cast<unsigned char>(p->bFlag)` (0x1400D81B0).
- **Registers rotated between a mask, a bit and `this`**: write the same `nMask |= nBit` in each branch that reaches it. The copies are joined again, but each one counts for the register choice (0x140C5D810).
- **`mov rax, [global]` where ours takes rcx, then `mov rax, rbx` before the return**: the value comes back through one more inline function (`pSound = PlayUnit(pUnit)`), so that rax is free in between (0x1405A11A0).
- **`xmm9` restored last instead of first**: give both arms one result variable (`bool b; if (..) b = true; else b = Work(..); return b;`) and put the loop in an inline of its own (0x1408B98C0).
- **An argument loaded late, after an inlined constructor**: hand the constructor a reference to the pair (`const View& t`) and not its two members (0x140BF0450).
- **Saves moved in behind the first test (`test edx, edx; js`)**: put everything after the test into an inline and return `n >= 0 ? Inner(..) : false` (0x140188A40).
- **`mov ecx, [type]; sub ecx, 2; je; sub ecx, 2` with nothing behind it**: the unit's position getter, `case 2: case 4: case 5:` static path, default dynamic path, both at the same offset (0x1400F4A20).
- **`lea rax, [one]; lea rdx, [x]; cmovbe rax, rdx; movss xmm1, [rax]`**: `Clamp(float f, float fLow, float fHigh)` by value over `const float& Min(const float&, const float&)`; `std::min` gives `minss` (0x1408B5E30, open).
- **`mov eax, [p+8]; test eax, eax; je; lea ecx, [rax+1]; lock cmpxchg; jne` back to the load**: `do { n = nUses; if (n == 0) return false; } while (CAS(&nUses, n + 1, n) != n);` (0x1408B6CE0, open).
- **A pointer check that stays although the pointer was read before**: keep the check's result in a `const bool` ahead of the first read (0x140067580, open).
- **A rotated bit (`rol esi, 1`)** beside a loop counter is `1 << i` (0x140C5D810).

## Shared blocks, callables and services in the Battle.net client code (2r-l43k, 2026-12-30)

- **A time worked out once and used in a loop** (0x1412E85C0): `const Time tNow = { Now() };` with a one-member struct and a conversion operator. As a bare
  `unsigned long long` the loop's registers rotate.
- **`mov ecx,[m]; inc ecx; mov [m],ecx` against `inc [m]; mov ecx,[m]`**: the first when the new count is an argument of an inlined member
  (`p->OnList(++p->nCount, t)`), the second when it's a named local passed on by `const&` (0x1412E85C0, 0x1412F2C70).
- **Locals in the home slots of rcx and rdx**: read the closure through `const Closure& t = *this;` (0x1412E85C0). A class passed by value that the callee
  destroys keeps every home slot unused; a reference parameter with the destructor called at the end uses them.
- **`this` in the wrong register beside a shared count's release**: `volatile long* const pn = &nWeaks;` before the `lock xadd` (0x1412F27F0).
- **A range-for over a list view** instead of a pointer loop frees the end pointer's register (0x1412E85C0).
- **An argument object below the result slot on the stack**: build it in a small `static` factory that takes the port by `const&` (0x1412F27F0).
- **A string cleared whole and then set up again** (three `movups` of zero that stay): the string's capacity is a 63-bit field with a 1-bit flag, its
  constructor sets size, pointer, capacity 15, flag, terminator, and the holder's constructor is `= default` with in-class zeroes, called as `T()`.
- **A captured interface pointer goes into a `const` local first** (`ITimers* const p = pMaster->pTimers; p->Start(...)`): this orders the loads around the copied
  captures (0x1412F01D0).
- **A copy of the element handed to the test of a count-if**: `test(Element(*it))` with a `const&` parameter gives the cookie and the load order; a by-value parameter has
  neither (0x1412E7F00, open).
- **A struct parameter read from its home slot**: declare it `unsigned long long` and read it through `reinterpret_cast<const Error&>` (0x1412EF150, open).
- **The first allocator test order in a shared block**: `if (!p) return nullptr; return ::new (p) Block(...)` puts the null path first, a class `operator new` puts it last.
- **Callables**: the bound struct goes by value to the handler's constructor and has a real constructor; a callback slot is a union of a heap bit and the tagged pointer plus
  0x20 bytes of storage. An empty one is cleared by a loop over eight `int`s.
- **Hash map iterators**: `begin()` as a constructor that sets the end first, then the node, with its own `SkipEmpty()` branch (0x1412F8AC0). In `++`, return early when the
  next node is there (0x1412E7F00).

## Functions written by hand from their Debug source (2r-l35k, 2026-12-30)

Eleven functions, most of them close on the first compile. Read the Debug source of the function and of every callee that the Release function doesn't call (`contrib/debugdraft/pairs.tsv`), then write it with the tree's types.

- **A "named" pair can still be wrong.** 0x1402F2CA0 is Debug's 0x140CCF050, not the listed 0x140CCEB00: look for the Release strings (`bPathLen too long`) in the Debug tree and go to the caller.
- **A small callee's verified body in the unit** (`static __declspec(noinline)`) does more than `__declspec(noalias)`: locals whose address it takes can share a stack slot with later ones, keep their fields
  in registers, and unused slots stay (0x1402FC860: its frame was 16 bytes short with noalias, equal with the body of 0x1402FC380). 0x140083990 needed four such bodies.
- **Keep the exact null checks of the Debug helpers** (`if (!p || type != 4) return 255; data = ...; if (!data) return 255;`): they decide which jumps are threaded to the end of a loop (0x1402FC380).
- **emplace(piecewise_construct, forward_as_tuple(key), forward_as_tuple(closure))**: two one-member structs holding `T&&`, the callable's constructor taking the closure by value. The list is bound to a
  reference before the closure is built (0x1402FC860).
- **`mov eax, -1; test p, p; je; mov eax, [p+8]`**: `unsigned int nId = 0xFFFFFFFF; if (p) nId = p->nId;` (a signed -1 became `lea ecx, [rax-5]`).
- **A copy of a parameter in a second register for one loop** (0x140322000): the inlined table lookup takes `unsigned int nKey` and starts with `int nId = nKey;`.
- **The assert blocks in another order**: an empty destructor on a struct that is declared at the start (an optional, a message record) fixes it, as an extra object does.
- **The string library**: length is `*sz ? strlen(sz) : 0`; `rfind` is a search for the last of a set of characters with a count; a view reassigned with `pData = sz; n = length(sz); nSize = n;` stores the pointer first.
- **A placement of /GS locals**: a class that holds a char array (optional storage) goes high in the frame, plain structs low (0x140083990).

## Shared text library, second round (2r-l34k, 2026-12-30)

- **`// iblis: std:c++17` changes code**: with C++17 the object of `a.f(b)` is evaluated before `b`. `Make(tScope).Add(":").Add(Make(tName))` builds
  the scope first only that way (0x140772C10, 273 differing lines to 68). Try it wherever temporaries appear left to right.
- **A counter used through a reference** (`unsigned int n = 0; unsigned int& nOut = n;`) keeps `nOut += nWith` in one branch and `++nOut` in the
  other as two instructions; a plain local gives `mov eax, nWith` / `mov eax, 1` and one shared `add`.
- **`mov rdx, r9; and edx, 0Fh; mov ecx, edx`** in the inlined SSE strlen: a 64-bit offset used with two different casts,
  `(mask >> (int)nOffset) << (unsigned int)nOffset`, and the block address written as `p & ~15ull` beside it (0x140772C10).
- **`mov [rsp+34h], ecx` between `bsf` and `cmove`**: the bit scan is an inline helper with two returns, `if (!_BitScanForward(&n, m)) return 32; return n;`.
- **`__declspec(noalias)` on a callee that fills a local** can add as many reloads as it removes: 0x140772A00 went from 506 to its 525 bytes with it on
  both callees, because the values are then kept in registers and only refreshed after `lock inc`.
- **A class returned by value from two places** needs a move constructor that clears its source, or the return adds a reference and drops it again.
- **A move assignment that swaps, then clears the argument** (`old = p; p = t.p; t.p = old; Assign(&t, nullptr)`) gives `mov [tmp], 0; call` on the temporary.
- A temporary whose release reads the pointer once (`T* const p = pShared; if (p) p->Release();`) and one that reads it again after `lock xadd`
  (`if (pShared && pShared->nRefs-- == 1) { T* const p = pShared; ... }`) stand side by side in one function: raw out-parameter temporaries take the first form.
- `contrib/climb.py` finds these on its own: it took 0x1407748D0 from 56 differing lines to 11 and 0x140772C10 from 10 to 1. Run it before releasing.

## The PopcornFX stream functions, and members of aligned pools (2r-l35k, 2026-12-30)

Seven callbacks at 0x1409112E0 to 0x140911A50 (light and other handles) and two pool functions, 0x1409122D0 and 0x140912020. The search and the views below are in many functions from 0x140ED0000 to 0x140FD0000.

- **The attribute search** (`mov eax,[key]; ...; mov r9d,[r10+30h]; ...; mov ecx,r8d; lea rdx,[rcx+rcx*2]; cmp eax,[r10+rdx*8+14h]`): the key is a one-field struct with `Empty()` (`nId == 0`) and
  `operator==`, its **global is declared with that struct type** and goes by const reference to an inlined search with a do-while. With a plain `int`, or a cast of an `int` global, the key lands in r9d or r10d.
  Copy it from `queue/submitted/1409113F0/candidate.cpp`.
- **`mov eax,i; imul eax,stride` against `mov eax,stride; imul eax,i`**: no spelling of the product moves it. What does: whether the loop stands in an inlined function that takes the streams as typed view
  references (`View<T>&` with `Count()` and `operator[]`), with the marked function as a thin wrapper that casts them. In the wrapper form i comes first (0x140911700, 0x1409113F0), without it the stride (0x140911530).
- **`__declspec(noalias)` on the call that fills a view** lets the view's pointer and stride be read once before the loop.
- **An element of 12 bytes copied through a local** (`const T t = in[i]; out[i] = t;`) gives `add rdx,[base]; movsd xmm0,[rdx]; mov r8d,[rdx+8]` (0x140911530).
- **`movaps` to an array inside an object**: write the function as a member and assign with a member of the element (`void Reset() { *this = Item(); }`): both `this` pointers are then known to be aligned (0x140912020).
- **One zero register for a whole block of vectors and `mov [t],rax; mov [t+8],eax; mov [t+0Ch],ax` over it**: `Item()` of a struct whose vectors have no constructor and whose bytes are objects of a class with
  `: a()` for a one-byte array. The object is zeroed whole first, then the bytes are cleared again and merged (0x140912020).
- **Out-pointers that nothing else can reach**: when the only caller passes the addresses of its own locals, the image keeps values across the stores through them: `__restrict` on those parameters, with the caller named (0x140912020).
- **The class of a lock guard**: `Lock(T* p) { Acquire(p); pLock = p; }`, the field set after the call, gives another register order than an initializer (0x1409122D0).

## Four-word vectors, callees with a body, and register ties without tricks (2r-l38k, 2026-12-30)

- **`_mm_load_ps`, not `_mm_loadu_ps`, though both come out as `movups`**: only the aligned load may be moved below other instructions and folded into `andps xmm0,[r8]`. It alone settled the order in 0x1407977C0, the refill
  of the SFMT state, which had stopped several attempts. Two copies of one instruction in the wrong place next to a load are the sign.
- **A verified callee's body in the unit, `static __declspec(noinline)`**, tells the compiler which registers the callee leaves alone, as link-time code generation did: values stay in r8 to r11 across the call. It opened ten functions
  around 0x1407977C0 (0x140797230 to 0x140797730, 0x1407A5DC0 to 0x1407A5F90), and before that 0x140E81D90, 0x140ABA2E0 (nearly), 0x14009DB00 and 0x14023B310 (nearly). It also moves home slots, and lets locals share a slot.
- **Constants and range limits loaded before the loop and kept in registers** (0x1407A5E80, 0x1407A5F90, 0x1407A5DC0): they are members of a small function object, or a local at the top of the loop body, not literals in the expression.
  Otherwise the loop is unrolled, or the value is made again in the inner loop's head.
- **`mov eax,ebx; cmovae eax,ecx; mov r11d,eax`** (the smaller of two, both kept): `unsigned int n = nHave; if (nLeft < n) n = nLeft;`. `?:` and `std::min` give `cmovb` into one of the two.
- **`const T& r = t;` for a local object that is only read through r** keeps a home slot free, so a saved register goes one or two slots further (0x1407A5F90). tools/homeslot.py corrects such a slot by itself, but not when the
  displacement passes 7Fh and the instruction gets longer.
- **A plain copy loop that the image does with memcpy**, the length made by `dec; shr 2; inc; shl 2`: the compiler knew that the pointers don't overlap (0x1407A5CD0; `__restrict` may say so with the proof beside it).
- **Members reached by an index each time (`g.a[n].x`)** keep base and index in two registers through the function; a reference to the element makes one pointer (0x1405863A0, against 0x1405042E0).
- **A range-based for over an iterator class** instead of a loop over pointers swaps the registers of the end pointer and of the body's values (0x1412AA8A0). `// iblis: std:c++17` alone settles many ties of two or three registers
  (0x140797580, 0x1412AA8A0): try it before anything else.
- **An int in a struct of one member, passed by value**, changes which register it gets (0x140ACD460, 0x140AC1D30, 0x14009DB00).
- **A saved register that is only saved after the first test** (shrink-wrapping): put the work in an inline member that takes the smart pointer by const reference, so that the outer function holds nothing but its destructor (0x1405042E0).
- **`T*& r = p; if (r) f(r, b);`** keeps the store of `b` in front of the load of `p` (0x1405042E0).
- **A loop that ends with `p = nullptr; break;`** instead of `return nullptr` keeps the later `test p,p` (0x140AB4710).
- **`lea eax,[r-1]; test eax,eax`**: `n = xadd(...); if (n - 1 == 0)`.
- **A destructor's unlink, vtable reset and self-link** are three separate steps in 0x140ABD180; as one helper the stores come in another order.
- **Whole verified functions as inline bodies** (0x14075F260 holds 0x140B4CA00 and 0x140B3B560): copy the verified source and mark it inline before writing anything new.

## One-member structs, masks and views (2r-l38k, second part, 2026-12-30)

- **A one-member struct for a flag word or a mask** settled more than any other change. In 0x1404DEAE0 it swapped the registers of the mask and of the loop's pointer; in 0x14100F310 `nFlags = Flags(nFlags.nBits & ~b)` put the
  store of the flags where the original has it, and `n = t == 1 ? tNone : tZero` with two const index objects gives `mov eax,-1; cmp; cmove` (an int gives `setne; dec`).
- **`lea eax,[n+n*2]; lea p,[base+rax*4]` with 32-bit registers** is `pFloats + n * 3`; a pointer to a struct of three floats multiplies in 64 bits (0x14100AD80, 0x14100F8F0).
- **A loop's record looked up again each time through an accessor that returns the slot's address** (`GetSlot(n)->pTables`) keeps the slot in a register and the end pointer in the lower one; one reference taken before the loop
  swaps the two (0x1404DEAE0).
- **`movups` to the frame of a 16-byte view**: the inline helper takes it by const reference and copies it into a const local; by value gives `movaps` (0x140FD2F30).
- **A stack parameter that is loaded late instead of kept in a register**: the constructor it goes to takes it by const reference (0x140FDF310).
- **`mov r15,[rax]; mov rbx,[rax+8]; mov [rax],0; mov [rax+8],0` after a call that returns a shared pointer**: the move is from another pointer type, so the temporary is not elided (0x140CD29C0). Its counts want `n - 1 == 0` for the
  first and the second count alike.
- **`movd eax,xmm0` three times for one float test** is `_mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f)))`, written out in each test. The four results go into an array, not into named locals (0x140FC6570).
- **An inline array's `test r8,r8` before the store of a new element**: the three-argument placement new of the small arrays (`new (p, Place()) T(t)`); the usual two-argument one loses the test when the array is a local (0x140E781D0, frame only left).

## System library: arrays, shared text, fills (2r-l34k, 2026-12-30)

- **A register saved in the prologue and never used** is an object whose pointer member folded away: a lock guard that holds a pointer to the lock (0x140790710).
- **`lea ebp,[rcx+8]` in `n + n/2 + 8`**: read the parameter through a const reference inside the growth helper (`const unsigned int& n = nNewSize;`), and `// iblis: std:c++17` (0x14078ACB0).
- **`__declspec(noalias)` on the callee that fills a local** lets the local's pointer stay in a register across an import call. The release helper tests the known pointer and reads the local again only before it destroys (0x14078BBE0).
- **Shared text whose length is tested twice**: one inline helper for the length (`p ? p->nLength & 0x3FFFFFFF : 0`), another for the characters that tests `p` again (0x140773310, 0x14078F130).
- **`call rax` with the function pointer loaded last**: the adjusted `this` first, then the pointer into a local, then the call (0x1407852E0).
- **Two release sequences**, the held pointer on one path and the member read again after a call on the other, give the load that is shared by both (0x140786530).
- **Two counters that step together**: a second one declared inside `if (i < n) { ... do {} while }` keeps both steps. Character tests as a chain of `||`, not a switch, give the `bt` mask, and leave a character
  outside the mask's 64 for a second test (0x14079D7E0).
- **A fill that must not become `rep stosw`**: `if (p < pEnd) do { ... } while (p < pEnd);` instead of `while`; a `char*` cursor, and the end lowered in two steps (0x140794EA0).
- **A loop's first test `cmp r14d,ebp` where ours has `test`**: bind the array through a const reference in the inline helper (0x14077B5F0).
- **A frame 0x10 larger than the locals need, with a call that seems to set one argument**, is a dropped fifth argument, not a missing local (0x14077F310).

## One idea on every open function at once, and four things the link knew (2r-l42k, 2026-12-30)

- **`contrib/sweep/sweep.py`** scores every open function's best source in a minute, then tries a kind of rewrite on all near misses (`sweep.py base`, then `sweep.py statics 12`). A hit says what the original knew;
  write that into the source by hand and check it with match.py. The next four came out of it, each after permuters had found nothing.
- **A global declared `static` instead of `extern`** (same address marker): the compiler then knows that no pointer in the function reaches it, as the link did. It settles a load in front of a store, a global that isn't read
  again after a store, and a pointer kept in a register (0x140C3F140, 0x140C9D2C0, 0x1405E0A90, 0x1408E5E60). Only for a global whose address the unit doesn't use.
- **An argument passed on without an instruction**: when the callee is given fewer arguments than the caller has, look whether the caller's own next argument still stands in its register at the call. The callee takes it
  too. Declaring it changed the registers of the whole function (0x1402EC260, whose allocator 0x1402EB720 also takes the unit).
- **The width of one parameter in a callee's declaration**: a `long long` that gets an `unsigned int`, or a 16-bit position, changes the code in front of the call (0x140ABF470, 0x140ADBE10, and 0x1400B2F80 for the packet functions).
- **`lea eax,[rdi-1]; test eax,eax` after `lock xadd`** where the same helper gives `cmp eax,1` elsewhere in the function: `const long nOld = _InterlockedExchangeAdd(p, -1); if (nOld - 1 == 0)` (0x1405E0A90, 0x1408E5E60).
- **Saved registers restored in the middle of the last instructions**, and a zeroed block written as one store for each eight bytes: the work stands in inline helpers that test the pointer each time
  (`GetFirst(p)`, `SetFirst(p, e)`, `GetType(p)`), with a real `memset` (0x1402EB720).
- **Three class-size stores, `x / y` of two float pairs**: a plain struct of two floats returned by value from the conversion and from `operator/`, without constructors, gives the original's xmm registers (0x1400A0CD0).

## From the Debug twins of 440 to 520 bytes (2r-l33k, 2026-12-30)
- **A struct parameter that is read again after calls, with its fields kept or read again from memory** (`movzx ecx, [r13+1]` after the call although nothing was spilled): the source takes the struct
  **by value** (more than 8 bytes, so a pointer to a private copy arrives) and hands its address on. No `__restrict` needed (0x140243820; the same lets a store move past the read of a field in 0x14006F800).
- **A static known body** (`python3 contrib/known.py VA cand.cpp`) for a class with a constructor: keep the class in an unnamed namespace (it needs no linkage to give its registers away) and declare the global
  it copies from outside, under a type of its own with the same alignment, then cast (0x140C76380).
- **A single iteration loop that stays in the source** (`for (int i = 0; i < 1; ++i) {}`) keeps two values apart: the subtraction before the `*100` of a time (0x140754B00, 0x1412E5DA0), the size worked out before the
  allocator's table is read (0x1400717C0), an argument read before the test of the next one in an inlined body (0x1403381C0), the order in which many arguments are read (0x14047A970). Mark it non-original.
- **`mov [p+20h], r8` before `mov rbx, [p+28h]`** when a shared pointer is assigned from a weak one: store the object in both arms (`if (!pRep || pRep->Lock()) to.p = p; else to.p = nullptr;`), then swap the counts (0x140C26350).
- **An unused pointer parameter that the original still stores in its home slot**: an empty inline `KeepHomeSlot(const void* const&)` called with the pointer cast to another type; without the cast nothing is stored (0x140C26350, 0x1406F1C60).
- **Two `StringView` keys in the same stack slot**: one local, assigned again (`tKey = StringView("...")`), not two locals and not two calls of a helper (0x1401F2EC0).
- **Flags tested from the byte that holds the bit** (`test byte [p+25h], 80h; je`): `*reinterpret_cast<const int*>(pFlags + (n >> 3)) & (1 << (n & 7))` (0x14037AD80).
- **Room or widget coordinates through `movd; psrldq`**: getters that test the pointer for null (0x1402ED220, 0x1402ECF60).
- **A search loop compared with signed jumps** (`jl`, `jge` on pointers): compare the addresses as `long long` (0x14006F800, 0x140131090).
- **SSE registers of small vectors**: a `Vec2` class with a two-float constructor and `{ a.x + b.x, a.y + b.y }` returns, not member by member (0x1400D5020).
- **`-1` for a missing object**: `int n = -1; if (p) n = p->id; return n;` where the ternary gives a cmov.
- **A variable used for a second value** takes the original's register: the text that is found goes into the name's variable (0x1400671E0).
- **A 20-byte entry without a stack cookie**: give the struct a constructor; as a plain struct of integers it draws one (0x1400717C0).
- **A dropped fifth argument before a tail call** can't be judged yet: without the argument our compiler jumps, and tools/stackargs.py refuses (0x140090420, callee 0x140125EE0).

## The telemetry service, 0x141450000 to 0x141480000 (2r-l43k, 2026-12-30)
Nearly everything here was never tried and goes quickly with the same few pieces; take a submitted neighbour (0x14145EE00, 0x14145A970, 0x1414542E0, 0x1414504C0) as the start.
- **Placement new**: `#include <new>` when no null test stands after the allocation, an own `inline void* operator new(unsigned long long, void* p) noexcept` when one does (0x141463B90). Give the control block a constructor
  of its own (`Block() : Counts(), tObject() {}`), or its members are zeroed first.
- **Copying a shared pointer is `lock cmpxchg` here**, not `lock xadd`: `if (pRep && !pRep->TryAddRef()) pObject = nullptr;`, also when the source is a shared one. The destructor reads the count block into a local
  first (`IRefCount* const p = pRep;`); where eax and edx differ in an escaped one, both counts go through `Drop(volatile long* const pn)` (0x14145E680).
- **A shared pointer and a weak one next to each other in the frame, both written to memory**: members of one struct (a pair that the loop copies), not two locals (0x14145EE00).
- **`mov [p], r8` before `mov rbx, [p+8]` in an assignment**: `Exchange(pObject, tCopy.pObject)`, then the count block's exchange in a loop of one round, marked non-original (0x14145FC60); storing the object in both arms may do it too.
- **A tuple keeps its first member last**: two values that come back from a call and are assigned "second, then first" are `std::tie(a, b) = f()`; an inline `Take(Result&& t)` gives the reads through the returned pointer (0x141457EF0).
- **Lock guard**: `EnterCriticalSection(p); this->p = p;` in the body, not in the initializer list, decides who gets rbx (0x1414504C0, 0x141450610, 0x1414502E0, 0x14145DFA0). A guard that holds a reference does the same.
- **A temporary bound to a const reference** (`const String& t = f();`) has another place in the frame than a local, and the value that is worked out from it must be kept before its destructor runs (0x1414502E0).
- **`end()` as `pData + nSize`**: `*end() = c` and `*(end() - 1)` give the original's base and index order in a string's push_back (0x1414504C0).
- **`movzx ecx, byte [p]; test cl, cl`**: a flag that other threads set, read as `__iso_volatile_load8(&bStopped) != 0`; std::atomic's `load()` picks another register or place (0x14145EE00, 0x141475E20, 0x141457350).
- **Durations**: the clock writes to an address (`pClock->Now(&t)`), and the fallback writes the same variable; then `100 * (time - 116444736000000000)` isn't multiplied out (0x14145DFA0).
- **A small constructor with many constants**: a loop that clears an array, a string's constructor and a branch in a member's constructor each end the scheduler's block, even though nothing of them is left. Zeros first,
  constants after them, means an array cleared in a loop and the constants set in the body (0x1414517C0). Seconds turned into nanoseconds by a constructor with a limit do the same.
- **Text constants**: `static const char* const sz = "4.0.0";` keeps `*sz ? strlen(sz) : 0` as `neg al; sbb r8, r8; and r8d, 5`, a literal or an array folds it (0x141461300). A setter that gets the string pointer by
  reference reads it later than one that names the member.
- **Set iteration, range-for with `return pNode` in the first arm of `Next`** matches at once (0x14145A7D0, 0x14145A970, 0x14145B170, 0x141457350).
- **`Min` in `substr`**: `nCount >= nLeft ? nLeft : nCount` for `cmp; cmovae` (0x14146EA20).
- **Vectors and SSE** (EnTT and PopcornFX, same lane): a plain `const __m128` passed as `const __m128&` brings no stack cookie, a struct around it does (0x1405AE910); a visitor that takes the entity first has the component
  addresses worked out before the call (0x1405AEA90); local copies of a strided view's stride and count before the test (0x140FE6BC0).

## Loops over SIMD streams, and calls whose effects the compiler knows (2r-l35k, 2026-12-30)

From the PopcornFX flag reader and writer (0x140F932E0, 0x140F92FD0), 0x14007CA80, 0x14043F4C0, and 0x140FCB180/0x140FCB3D0 (released, two instructions out of order).

- **A callee's body in the unit also tells the compiler what the call writes.** The body of a small callee keeps volatile registers live across the call (xmm1, r11), but a global read
  before and after the call is then read again at each use (`mov r8d,[g]` ... `cmp r8d,[g]`) where retail loads it once after the call. Writing through a pointer the body computes itself,
  `pOut = new (pOut) Slice();` for `*pOut = Slice();`, makes the call count as writing anything: same body bytes, retail's single load. `memset` or a member returning the struct don't do it.
- **Uninitialised result, then a zeroed local filled field by field**: `Slice tGot(NONE); Slice tTo; Get(&tGot); tTo.pData = tGot.pData; ...` gives `mov eax,[stride]; test; imul eax,[count]`. Reading the result directly
  puts the stride in another register.
- **Two end pointers.** `float* pLast = end; float* pEnd = pLast; pLast -= 16; for (...)`, then `float* const pEnd2 = pEnd; pEnd = pEnd2 - 4; for (...)`, then `for (; p < pEnd2; ...)` gives retail's
  `sub r8,40h` / `mov r10,rdx; sub rdx,10h`, and moved three stack slots into place as well. Subtracting in the loop's own variable, not in a new one, is what counts.
- **`noalias` on a callee that got a local's address** turns a tail `jmp memset` into retail's `call memset` or back. If only that jump differs, take the `noalias` off.
- **Memory filled in blocks.** Compute the four results into `__m128 a[4] = {...}` and store them in a loop over k: this keeps the early copies of an all-ones constant. `if (nStride != sizeof(T)) loop; else memset(...)`
  puts the memset last. `*p |= n; p += 1;` in a do-while isn't vectorised where `*p++ |= n` is. `-(int)((*p++ & 0x80) != 0)` gives `shr 7; neg`.
- **Constant first.** `r = ones; r = _mm_xor_ps(r, t);` keeps the constant's copy as the left operand, as does `r = zero; r = cmpeq(r, t);`.
- **C++17 calls a plain C function pointer through a register** (`mov r8,[rax+18h]; call r8`), C++14 through memory (`call [rax+18h]`): an engine function that differs only there wants no `std:c++17` line.
- **A tagged pointer** (`test byte ptr [rbx+70h],1; lea rcx,[rbx+70h]; je; mov rcx,[rcx]; and rcx,-2`) is `if (*(unsigned char*)this & 1) return (T*)(nTagged & ~1ull); return (T*)this;`. A bit field or a test of the whole word reads it once instead.
- **An unused fifth argument hides how close a source is.** Its `mov [rsp+20h],0` makes the compiler keep a zero register and choose other registers everywhere (37 of 128 lines off). Declare the callee without it for the
  search only, match that, then put the argument back: match.py compiles without it by itself when the table has the entry (0x14043F4C0).
- **-1 as `int` and as `unsigned int`** are one shared constant or two: with `int` the compiler kept the -1 of two calls in a register for the owner checks too.
- `nBase + Bonus()` with `const int nBase` read first, against `nLevel += Bonus()`, swaps which of two saved registers a parameter gets.

## The game server's units, messages and lists (2r-l41k, 2026-12-30)

From 0x1402DF330, 0x1402EE5F0, 0x14030F130, 0x140301040, 0x140303A10, 0x1403168C0, 0x1403165B0, 0x140379890, 0x1402F5F30 and some forty more in D2Game and D2Common.

- **Try `// iblis: std:c++17` before anything about registers.** Twice in one day it was the whole rest (20 of 278 lines in 0x1402F5F30) after an hour of helper forms.
- **Read the Debug build's callees too, not only the function.** Its small helpers show the out-parameters, the asserts and the order of the stores: room clients come through two out-parameters after a range-based loop
  over the container (0x1403168C0), monster data is filled in the order of the Debug helper (0x1403165B0).
- **An assert that vanishes still counts.** `D2_ASSERT(pCoords)` on the address of a local leaves no code, but without it the compiler read two ints as one qword. The same shape as a loop that vanishes, with a real reason.
- **Range-based for over a list member** (`for (const Entry& t : pGame->tEntries)`) keeps the end pointer in the stack slot or register that a hand-written `pEnd` loses.
- **A flag parameter keeps a load early.** `GetMonsterLevel(nVersion, nLevel, nDifficulty, nVersion != 1)` loads the version before the branch; testing the version inside the helper moves the load down.
- **What a waiting call keeps** (0x1402FC860 and its three brothers): the closure is made as a local or a lambda and forwarded; the vtable goes in after the kept values (`new (p + 8) T(t); *(void***)p = vtbl;`) when those are copied
  as registers, before them when they are copied with memcpy.
- **`memcpy(&tMessage, pMessage, nSize)` after the assert on `nSize`** gives the stack cookie and keeps the parameters' home slots free; a fixed size doesn't.
- **A reference to the message local** (`Message tStorage; memcpy(&tStorage, ...); const Message& t = tStorage;`) puts it above the other locals, next to the cookie.
- **Constructor order decides separate stores or one constant.** `: pData(aInline), nCapacity(n) { nCount = 0; }` stores three fields one by one; count and capacity next to each other become one 16-byte constant.
- **`const unsigned int&` for a packed cell** (`Point(const unsigned int& n) : X(n), Y(n >> 16)`) reads X from the message again at its use; by value the compiler keeps it in a register over the calls.
- **`if (!p) return ~0u; return p->dwUnitId;`** gives `test; jne; mov eax,-1; jmp`, the conditional expression and the local set to -1 first give a preset register.
- **An array header with `if (p) n = new ...; ` written as `p ? new (p) T(...) : nullptr`** clears the register on the failing path only.
- **Give a dropped argument that would keep a value alive a constant.** With the townsperson passed as the unused argument of 0x14031F470 one more register was saved; nullptr, and a comment that the value isn't known, gave the rest at once.
- **Seed rolls**: high half first, then low, then `return pSeed->nLowSeed`; through the Debug build's form the second roll reads the seed again, as retail does. The limited roll returns `unsigned` where its result is only added.
- **Class ids and lists**: `inline int UNITS_GetClassId(p) { return p ? p->dwClassId : -1; }` in the argument of an inlined table search loads the id once before the loop.
- **Pushes and local slots where the original saves registers in the parameters' home slots, and a frame 0x10 to 0x18 larger** (0x140710B90, 0x1405D97E0): the caller passes
  the address of a local of 16 bytes or more to a callee that the unit only declares, and then our compiler leaves the home slots alone. The original's link had
  seen the callee. Put the matched callee's body in the unit as `static __declspec(noinline)`. If the callee isn't matched yet, match it first (0x1407117B0).
- **A value read again after a call though its address went to a callee earlier** (0x1412D1350, a `std::vector`'s begin in rbx): same cause and same cure. The callees that got the
  address keep it nowhere, and the compiler can only know that from their bodies.
- **`*sz ? length : 0` tested at run time although the length is a constant** (0x1401F2EC0: `movzx eax, [text]; neg al; sbb; and 0xe`): a view built from an array,
  `template<unsigned long long N> View(const char (&p)[N]) : pData(p), nSize(*p ? N - 1 : 0) {}`, over `extern const char g_X[15];`.
- **An assert's `line` argument without its own `xor r9d, r9d`** (0x1400D11E0): the zero is a variable's that is set before the assert, and it lives through FOG_GetReturnAddress because
  the link knew that function. Define FOG_GetReturnAddress in the unit (`static __declspec(noinline)`, `_ReturnAddress()`) in place of D2Assert.h's declaration.
- **Domino's vector code** (0x1407117B0, 994 bytes at the first try): plain small helpers on `__m128` (Cross with one final shuffle, Dot as in DirectXMath's SSE2 version, Abs with
  `_mm_srli_epi32(_mm_cmpeq_epi32(0, 0), 1)`), written in the order of the Debug source. A sign mask is `_mm_set1_ps(-0.0f)`, not an extern constant (0x14072B980).

## Going over the near misses again (2r-l34k, 2026-12-30)

Four passes over some 3,500 released sources, each with one kind of change. What solved functions:

- **Globals that no pointer reaches.** The link knew which globals never have their address taken, so a call or a store through a pointer doesn't make the code read them again. In one unit, write the global as
  `static T* g_X;` and put a small setter at the end of the file so that it isn't folded away; a global that the function itself writes needs no setter. 0x140777490, 0x140488EE0, 0x1407AD4D0 and 0x141321DD0 were
  this alone, and some forty more came closer. With the globals static the order of plain stores counts again: try the orders (0x140488EE0).
- **A released source is worth another try whenever one of its callees has been solved.** Put the callee's body in the unit (contrib/splice_callees.py); try each body alone as well as all together.
- **A pointer kept as `unsigned long long`** (`const unsigned long long hItem = (unsigned long long)GetCursorItem(); bool b = IsA((Unit*)hItem, 0x35); Unit* pItem = (Unit*)hItem;`) gives `mov rcx,rax` before the other
  argument where a plain pointer has it after (0x1401DA6C0; the first call of 0x1401DA5F0).
- **The last reference's test**: `n.fetch_sub(1) - 1 == 0` gives `lea eax,[rsi-1]; test eax,eax`, `--n == 0` and `fetch_sub(1) == 1` something else (0x1407AD4D0). `_InterlockedExchangeAdd(&g, 1) + 1` for a new id
  computes the sum after the stores in between, `_InterlockedIncrement` before them (0x1409CBA90).
- **Forwarding to a solved callee**: keep its body in a namespace of its own and call it through a small inline; pulled into the target's own types it changes which saved registers are used (0x140360910). In that inline
  and in the unit's small helpers a reference parameter (`const int& nCalc`, `T* const& p`) can settle the registers (0x1401B6F00, 0x140BE9C30, 0x140796400).
- **A guard object with a constructor** instead of `{ a, b, true }` moves its stores after the member stores before it (0x1409CBA90).
- **A list's Add as a member of the {handlers; lock} struct**, not of the list, puts `lea rcx` last in the call's arguments (0x140FE0DB0).
- **Range-based for that clears bytes over a {size, pointer} view** becomes `lea rax,[r8+rcx]; cmp; cmova` and a memset (0x140C90490).
- **Sources carried over from an older build** often miss only moved struct offsets (0x1401B6F00: one member 0x38 lower).
- **An empty macro of a library is `do { } while (0)`, not nothing.** bzip2 built with BZ_NO_STDIO defines `VPrintf` and `AssertD` that way, and the empty loops count in the compiler's weights: with them sendMTFValues
  (0x140B685A0, 13,958 bytes) went from some 140 lines off to equal at once. Copy a library's own macros letter by letter, the ones that do nothing too.
- **A parameter that only ever gets one constant** (bzip2's `maxLen`, always 17) isn't passed at all in the image: give the callee one parameter less and set the constant inside (0x140B6C010), and the caller's registers fall into place.
- **Aliases stop the tool.** `#define mainSort sub_0000000140B6E0A0` and `// iblis: lang:c` keep match.py from seeing which call drops an argument; write the real names and compile as C++.

## Time values, tagged slots, small copies and removed loops (2r-l38k, third part, 2026-12-30)

- **Two nanosecond counts whose difference gets worked out all at once at the end** (both divisions after the second count, `sub` between the quotients): the compiler regroups `a*1e9 + b - (c*1e9 + d)`. Give the time a
  one-member struct of its own with an `operator-` and the first count is worked out where it's taken (0x14084F2F0). The same struct swaps rax and rcx in 0x140CCC570.
- **An error of two ints copied by value into each inline helper** (is it OK, pack it, send it) gives the image's five copies of `err >> 32` in five registers and the unmerged `mov ecx,1; test cl,cl` of the weak
  reference's test in front (0x140BFBDC0). A reference in any one of the helpers merges them.
- **rapidjson's member loop**: end the loop with `p != pValue->MemberEnd()` where `operator!=` takes the *constant* iterator by const reference, made from the plain one. The size then goes to edx and `p` is worked out
  before the end (0x14059A850). `n == 13 ? -1 : n` after a search stays a `cmove` through a `static` function that takes `n` by value.
- **A local at the home place of the first argument, written in a loop**: the function's first parameter is a one-pointer struct by value that the loop fills (0x14059A850).
- **An optional of a number made in a call's argument list**: `Optional(const T& t) : bHas(true) { tValue = t; }` writes the flag first (0x140B9B2D0), `: tValue(t), bHas(true)` mixes it with the other stores (0x140BD94E0).
- **The object of a call read before its arguments are built**: take the reference in a local first (0x140BD94E0).
- **An aligned label (`nop [rax+rax]`) at a join that isn't in a loop, and a test of a value that must be 0 or positive there**: a loop was removed behind the constant folding. One labelled empty loop at the head of the
  destructor, and `!(nCapacity & 0x8000000000000000)` for the test, not `>= 0` (0x140C04230). Loops over the elements that destroy nothing are taken out too early.
- **`mov r14,rax; add rax,r15`** for the end of a new block, where ours has `lea rcx,[rax+r15]`: keep the allocation in a local and count from that, not from the member (0x140C04230).
- **An argument's copy that shares its stack slot with copies in later cases**: the callee's body has to stand in the unit as `static __declspec(noinline)` (0x140AA01D0, 0x140866B60).
- **`movzx eax,[m]; cmp al,imm`** where ours compares memory: the byte is a `std::atomic<unsigned char>` (0x140865610). `mov word [m],imm16` for two flags: two adjacent bytes, not a short.
- **An unproven `xor edx,edx` or no store at `[rsp+20h]`** isn't a reason to give up: try the entry in a local copy of build/ltcg_dropped_args.json, put the table back, and ask for it (the bodies of 0x140B9B2D0, 0x1408BDD90).
- **With dropped arguments, judge a variant with match.py**, not with a score that counts instructions.
- The scheduler works differently with `// iblis: eh:sc`: when the original has no handler, leave the line out even if the score is worse for a while (0x14084F2F0: 26 off with it, equal without).

## Slots, registers and guards from the item, save and text units (2r-l41k, 2026-12-30)

- **A verified callee's body in the unit also tells the compiler that it keeps no pointer.** Then the locals whose addresses
  it gets share one stack slot, inside a loop too (0x1400C5940), and the /GS cookie goes when the callee fills a local struct
  (0x14023F460, 0x140240590). Without `static` where the unit always passes a local: a `static` body is compiled for its one
  caller and changes (0x14023E110 was 8 bytes longer).
- **A scope guard is a lambda in a `Finally()` object**, and what it captures by reference and by value decides the
  registers: `[&pGame, pItem]` in 0x1402C8760.
- **A pointer handed on through a class with its own copy constructor** settled two swapped registers (0x1400C4B90). As a
  counterpart, a result held in a small struct and used through a reference gave eax (0x1400C5390).
- **One more level of inlined helper changes the weights**, and with them which local gets the better register:
  0x14024A1E0 needed the getter that takes the entry, looks up the record and calls the clamp.
- An argument read into a `const` local before the call sets the order of the two loads (`const int nClassId = pItem->dwClassId;`,
  0x14023F460).
- A bitfield word that is read once while another pointer is written between: a copy of the state, changed and written back
  (0x140B4F820).
- A parameter that the link knew the value of keeps its home slot: `mov [rsp+0x10],rdx` at the top and then a local there. Give
  the parameter a struct type and write the local into it (0x1400C4B90).
- `__declspec(noalias)` on the callee that gets a local's address lets that local share its slot with another (0x1402D0EA0) and
  keeps fields in registers across the call (0x140355A30).
- An empty destructor on an optional or scope object fixes the order of the cold assert blocks (0x14023A530, 0x1402D0EA0).
- `new (p) T()` with default member initialisers on the pointers gives the zeroing member by member, then the constructor's
  own stores (0x14023A530).
- A seed roll that returns the whole 64-bit product beside a limited roll that returns unsigned, rolled in both branches
  (0x1402855B0).
- A one-member struct for a code value fixes its register (0x14022F0B0).

Second part (Dec 30, evening):

- **`__restrict` with a written proof is worth a second look at every "the original doesn't read it again" note.** Where the
  original keeps a value over a store through another out pointer, the link had seen the call sites. List every call and what it
  passes: 0x14028BB60 and 0x14030D2F0 have one call each with a local's address, 0x140269640 has 18, all locals.
- **The callee's own body beside its caller** (`__declspec(noinline)`, equal at its own address) says that it writes nothing.
  `__declspec(noalias)` doesn't say that for what its arguments point to: 0x1404C1F20 kept a string's length and data over the
  search only with the body of 0x14005F000.
- **A `const T&` bound to the returned object** (`const ItemPosition& tFirst = BeltPosition(...); pFrom[0] = tFirst;`) gives that
  temporary a life of its own, so that the next one gets the other slot (0x14030D2F0). A plain local is folded into the callee's.
- **A weak reference's `Lock()` as an inline of its own that returns the strong one** changed which long-lived pointer gets r14
  (0x14030D2F0): written out in the getter, the unit weighed more than the packet.
- **The place of a char array in the frame**: /GS puts pure arrays next to the cookie, above structs with pointers. A union with a
  pointer takes the array out of that group and puts it below (0x1404C1F20). A local struct of more than 8 bytes with no pointer
  in it draws a cookie: give the padding as `void* aRest[n]` (0x1402D5820), or put an array of pointers in a small struct (0x14029C800).
- **`mov reg,-1` as an immediate, where ours has `lea reg,[other-n]`**: that -1 is unsigned (`unsigned int nCost = (unsigned int)-1`,
  0x1402C8A80; id getters that return `unsigned int`, 0x1402CC510).
- **Ratio helpers**: 0x140269640 needed `const int& operator[](int)` on the record's three-value rows (the value is loaded once and
  kept), plain casts for the 64-bit products and, last, two empty loops in the helper for the order of the factors.
- **`movsd` or two registers for a copied 12-byte struct**: `#pragma pack(4)` with a `long long` and an int copies through rax; int
  arrays go through xmm (0x140236FE0).
- Two byte stores merge into one `mov word,imm16` (0x1402CC510, 0x14029C800); fields that are zeroed together must have the
  same width for one `movdqu` (0x14029C800).
- A search's element compared by reference (`[&tPick](z) { return z.id == tPick.id; }`) is loaded after the end is worked out
  (0x14027A880). `T* const& p = &t` keeps a `lea` in each branch (0x14020DFF0).
- One inline helper that returns the same constant on every path keeps `lea ebx,[rax+2]` (0x1402410D0).
- `nTotal += a[n].nWeight; ++n;` as two statements gives the loop test of the original (0x1403D7340).
- Plain 0 for an argument that the callee never reads, and `size_t n = nWritten; if (flag) n = nWritten + 1; *p = n;` for a merged
  store (0x1400C46F0).
- `D2SkillsTxt* p = nullptr;` before the branches and the flag test after they meet (0x140470C20).

## Domino (0x1406E0000 to 0x140760000), build 91923: what the Release build needs beside the Debug source (2r-l33k, 2026-12-30)

- **Write the Debug source out with inline helpers and typed structs first.** 0x1406FCAA0, 0x140729D00 and 0x14072A2F0 were equal on the first try that way, 0x14072A7E0 on the third.
- **Vector constants**: `static const __m128 g_X = { real values };   // 0x...` where the image keeps the constant in a register or loads it late; `extern const` reloads it after stores. A literal
  (`_mm_setr_ps(...)`, `_mm_set1_ps(...)`) inside the helper is the third form: it isn't hoisted out of the outer loop (0x14072BF80's quaternion signs).
- **`__m128 VectorSet(x, y, z, w)`** that sets `v.m128_f32[i]` one by one gives the `mov dword [rsp+0Ch], 0; movaps xmm4, [rsp]; movss; shufps 0E1h/0C6h/0C9h` run (0x14071B4E0, 0x140710AE0).
- **Normalising with `t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t)); _mm_shuffle_ps(t, t, 0)`** differs from `_mm_set1_ps(1.0f / fLength)` in one `movaps` of the 1.0 (0x1406F0630).
- **A compound assignment on a vector member** needs its own inline with the address, `inline void Add(__m128& p, const __m128& v) { p = _mm_add_ps(p, v); }`: written out in the caller, the next flag test moves up
  over it (0x1406F23A0), and `*=` on both halves of a box stays in registers instead of reading the box again (0x140710AE0).
- **min/max pairs**: `return Bounds(min, max)` with a constructor `Bounds(__m128 a, __m128 b) : vMin(a), vMax(b)`. The arguments are worked out from right to left, so the maximum gets the copy (0x1406F3E10).
- **A vector parameter by value** (`__m128 vCenter`, a hidden pointer) can be loaded before a loop that stores; through `const __m128*` it is read again in each round (0x14072AB50).
- **`rcx` = object, `rdx` = result buffer** is a member function that returns a struct (0x140710AE0, 0x140719FF0).
- **Volatile registers that live across a call, or no stack cookie though a big local's address goes to a callee**: the link knew the callee. Put the matched callee in the unit, `static __declspec(noinline)`, or a member of a
  class in an anonymous namespace (0x14072A2F0 needs 0x140729FC0, 0x14072A7E0 needs 0x14072A670, 0x1406F3B50 needs 0x140710AE0). When the callee isn't matched yet: `__declspec(safebuffers)` on the function and on every
  inline that owns such a local, with a comment on what the link saw.
- **The first step of a recursion is inlined** in the caller (0x14072A2F0): a `__forceinline` copy whose inner call is the real function.
- **A sign-dependent copy of a short** (`movzx r8d, cx; jns; neg r8w`) is an `unsigned short nA; if (a < 0) nA = -a; else nA = a;` written out, not an `Abs()` (0x1406FC340).
- **`Max(0, x)`** is `cmovs`, `Max(x, 0)` is `cmovg` (0x14072A7E0).
- **Array items with one operand order wrong** (`[rcx+rax]` for `[rax+rcx]`): read the item through references to pointer and index (0x1406F2030), or through a small view struct that is moved along (0x1406F3B50).

More levers from the larger Domino functions (600 to 1,260 bytes):

- `const __m128` against plain `__m128` for a local copy changes the order the members are loaded in (0x140746150).
- A float threshold written as a literal (`1.17549435e-35f`) in place of the `extern const float` moves its load behind the vector constants, or keeps it in a register over a loop (0x140745410, 0x140740660).
- The way a vector is normalized differs per function; try `1.0f / _mm_cvtss_f32(_mm_sqrt_ss(DotScalar(v, v)))` with `_mm_set1_ps` (0x14072CC80), `t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t))` with a shuffle (0x14071C980) and `v * SplatX(div)` (0x140745410).
- Two named locals in front of a subtraction keep two separate loads, in the order the locals are written (0x14072DB50).
- When the original works out a dot product in every round of a loop although neither side changes there, pass that one's arguments by pointer (`Dot(&a, &b)`): the compiler then doesn't move it out of the loop (0x140740660).
- `_mm_cmpgt_ps(Abs(a), Abs(b))` against `_mm_cmplt_ps(Abs(b), Abs(a))` changes which side's mask is built first (0x140740660).
- `T* const* pp = &p; const I* pi = &i; return (*pp)[*pi];` in a small `ItemAt` helper swaps base and index of an address (0x1407372C0).
- `_Sort_unchecked`, `_Partition_by_median_guess_unchecked`, `_Med3_unchecked` and `_Pop_heap_hole_by_index` match by explicit instantiation with the callees declared as specializations (0x140704C00, 0x140704900).

## The telemetry service, second part (2r-l43k, 2026-12-30)

- a function's returned string bound to `const String& t = f();` instead of `const String t(f());` puts it above the later locals in the frame (0x1414639E0); rfind('.') is the string library's FindLastOf(&c, npos, 1).
- a move constructor `other.nSize = 0; other.pData = other.aBuffer; nCapacity...; pData[0] = 0` where the size is cleared before the pointer is stored (0x141470FF0, inlined in a static); a static with a temporary string in its initialiser: the guard written out by hand.
- **A callee's constructor body in the unit makes the compiler keep the object's destructor as a call** (0x141469D90, a wide string stream as a local, r8 kept over its constructor): give the copied-in body classes of
  its own under other names, take the local as `alignas(16) char a[sizeof(T)]`, build it with `new (a) Copied;` and end it with `t.~T();` on the plain classes. Everything is inlined again and the frame is right.
- **A tree insert whose parent is loaded before the entry's last plain field is stored** (0x1414731F0): the entry's move constructor takes only the texts, and the helper that links the node stores the plain field first,
  with the parent passed as `Node* const&`. The insert helper returns early (`if (!ppLink) return;`) instead of an if around the work: it changed every register.
- **A switch whose last compare is a `sub`** (0x14146E400): one more case with the default's answer, at another value than the last.
- **0x14146F5C0, a constructor whose saves are pushed and whose optional fields read the has bits twice**: the dropped byte buffer, the bits held in a local that is read again only after the first optional is set
  (`nBits = p->nHas;` inside the if), members of small classes whose constructors assign in the body, and a one-member class for a number copied through a reference.
- **A control block's table address loaded once for two make_shared blocks where the original loads it at each** (0x141470130): give the block a real virtual class (`vtable 0x0000000141645AF8`, slots 0x14006E660, 0x140078600,
  0x1400785F0, 0x1400785D0 under the tree's names) instead of a stored `extern const char[]`.
- **A shared pointer's count block kept in a register over the call that got the pointer's address** (0x141470130): the matched callee's body in an unnamed namespace, noinline,.
- **Stack order under /GS for strings and buffers** (0x141468C70, a WMI query): objects without a character array come first (a `char pad[]` in a stand-in class moves it among the buffers: use pointers), then the named
  buffers, then the temporaries in the order of their expressions. A text that is a temporary bound to `const&` stands among the temporaries, and ATL's `CW2A` as a temporary argument (`MakeText(CW2A(p))`) comes last.
- `cond ? f(x) : String()` gives each side a slot of its own and the move constructor in each branch.
- **0x141461DF0**: `cmp [capacity], 0 / jl` in a function whose other string destructors are `test [capacity], reg`: that one string is a member of a class with a compiler-written destructor, and the string's own destructor is plain inline, not __forceinline. `cmovae` min: `if (a < b) return a; return b;` with the second size first. One `if` with || instead of two ifs keeps the jump to the second test.
- **0x1414681C0**: 0x14005F000's body in the unit (noinline) lets the caller keep the text's pointer and size over the call; a size loaded into a register before the join means two ifs in a row (if (empty && key) ...; if (empty) ...), not nested ones.
- **0x141465480**: the reads of a weak pointer's lock need std::atomic<int> compare_exchange_weak (dead slot, frame 0x10 bigger); strings that are members of a class destroyed by the compiler-written destructor are tested with cmp 0/jl.
- **0x141471CB0**: a time kept in a small class (struct Time { long long n; }) instead of a plain long long puts this in rdi and the time in rbx; a result bound to const& stands last on the stack.
- **0x141471F10**: `Elapsed(nTime)` with the earlier time BY VALUE loads it before the clock is asked; a clock that fills a pointer plus a GetNow() helper gives the branches shared slots.
- **0x141480540**: `imul r8, rbx, 1000` after a call although the value was known before: the arithmetic sits in a helper called with the result of that call, PeriodEnd(pClock->Now(), nPeriod). r11 kept over a call needs the callee body (0x1400A60F0) in the unit; operator[] returns FindOrAdd(key)->t.
- **0x141480210**: stores of a new shared pointer that stay before the first use of the object: the count is put in by an exchange (copy and swap), then the object pointer; a plain store sinks below the use.
- **0x141479F10**: `mov rax,[g_pfn]; ...; call rax` against `call [g_pfn]`: leave out the std:c++17 line; under C++17 the load of a function pointer that is a global is not folded into the call.
- **0x141480DB0** (given back, one register): the string stream's destructor store of 0x141645B18 after the buffer's destructor needs no volatile: `struct __declspec(novtable) OutStream : virtual IosBase { ~OutStream() { *(const void**)static_cast<IosBase*>(this) = g_0000000141645B18; } }`. A range-for's element reference costs a register that is saved and never used; an iterator loop that names `it.p` doesn't.
- **0x14147F2E0**: the last mixing of SuperFastHash (h ^= h<<3; h += h>>5; ...) done through a reference to a copy, `unsigned int h = n; unsigned int& r = h; r ^= r << 3; ... return r + (r >> 6);`, takes turns with ecx, edx, ecx, edi; on a plain local it stays in one register.
- **0x141481C00**: pushes and a 16 bytes larger frame where the original saves rbx and r13 in home slots, plus a register parameter passed on to a callee: copying the verified body of that callee (0x141480FF0) into the file fixed everything (see "a stack cookie, and the prologue saves a register in the home slot").
- **0x141473790**: a three-way text compare inlined three times: the text as a View (pointer, size) passed by reference, `#pragma intrinsic(memcmp)` (with it the sizes stay in registers over the call; with #pragma function they are read again), and the result kept through a reference, `int nResult = 0; int& r = nResult; if (n) r = memcmp(...); if (r == 0) r = (int)nA - (int)nB;`.
- **0x14146A650, 0x140B4AAA0**: `if (!p) q = end;` that ours turns into a cmov becomes a branch when the values are read through references to locals (`T const a1 = ...; T const& a = a1;`), and equal expressions are then worked out twice, as in the original.
- **0x14146A280**: a condition kept as a branch where ours makes `setne`: put it in a const bool and return it through a reference (`const bool b1 = nOld != n; const bool& b = b1; return b;`). An optional whose value lies in `alignas(4) char aData[4]` sits above the pointer structs in the frame; with a plain int member it sits below them. The early `return true` that stays apart (`jne; mov al,1; jmp end`, registers saved after it) means the rest is an inline function.
- **0x14147F080**: `mov rcx,n; and rcx,7FFFFFFFFFFFFFFFh; mov [cap],rcx` with no read of the old word: assign both fields, `nCapacity = n; bNotOwned = 0;` (63 and 1 bits). Assigning the 63 bits alone keeps the top bit with and/or.
- **0x141478310**: a function that opens a file: the opener 0x140B4C340 must be `__declspec(noalias)` (label it), then the handle stays in a register after the call; `const String& tPath = f(...)` (a kept temporary) sits above the named strings in the frame, `const String tPath = f(...)` below them. A copy loop `mov [rdx+rbx],cl` with one pointer that counts: `for (; p != pLast; ++p) pData[p - pStart] = *p;`. A length taken as given, not as the difference of two pointers.
- **0x1414529C0**: `cmp eax, 0Ah` on a member after an increment: `const int& r = nMaxCount; return r >= 10;`.
- **0x141464170**: the string constructor that sets `aBuffer[0] = 0` first, then the pointer, size and capacity, gives the original's store order.
- **0x14147FC10, 0x14147FF80**: ATL's `CA2W`/`CW2A` buffers (260 characters) must die inside a small inline helper (`Widen(t)`, `Narrow(p)`); one `return tResult` at the end keeps the result in its place.
- **0x141477CA0**: a search for the last backslash is the string library's FindLastOf with a set of one character.
- **0x141475040**: a string that a called function fills in: a constructor with a tag that does nothing, so that no empty text is stored first.
- **0x141473450, 0x141480540**: a map's operator[] of this library is FindPlace (parent and link, or the node itself), Allocate, construct, Link, with 0x1400A60F0's body in the unit; both sources can be copied for the next one.

### More from the same service (2r-l43k, 2026-12-30, evening)

- `mov rax,[size]; mov rcx,[data]; mov [rax+rcx],c` against ours with the two registers swapped: the compiler numbers
  the two members in the order it first meets them. When the size comes first (`if (t.nSize == 0)`), a statement that
  only names the pointer (`(void)*t.pData;`, no code) before it turns the pair. Saves in locals instead of home slots:
  the callee takes one more argument that was still in its register (0x1414766E0 gets the flag in dl), so no setup
  shows in the listing (0x141476AC0).
- The library's `new[]`: take the allocator first, then `if (nSize == 0) nSize = 1;`, then Allocate; `nSize ? nSize :
  1` in the call reads the table before the test. The build's wide helpers (MakeWide, Narrow), LoadLibraryA with a
  typed pointer and _wgetenv_s gave the rest at once (0x1414766E0).
- `[base + index]` operand orders and the two loads before a store were the reverse of the original's in every string.
  `nSize` read through a small `size()` in `end()` and in push_back's `nSize + 1` turned them all round at once.
  Touches such as `(void)*t.pData;` work only in the function itself, never in a helper that is compiled in. The
  frame's order came right when the second half was a helper of its own, with the act on each folder a helper in that
  (0x141476D80, makes every folder of a path).
- A vector's size stayed in memory while its data pointer and capacity were kept in registers. The text was built from
  the pair (first, last) and took its length as `pLast - pFirst`; reading the size straight kept it in a register,
  too. The capacity test had to be `n >= 16`, and `const String& t = f();` with the text made in a small helper gave
  the frame's order (0x141478020, reads a file into a text).
- Which loop head got the alignment nop was settled by one ordered test, `if (pNode > (Node*)0) break;` in begin()'s
  bucket scan. vary.py ignores a jump that lands elsewhere, so run match.py on each of its zeros: `if (!pNode)` in
  Next() was right, `<=` one byte off (0x141464EB0, a destructor that walks a hash map).
- `lea rdx,[temporary]` after building an argument text, where ours passes `rax`: the text's constructor is an inline
  one that calls 0x14005CDB0 as a void function. A text that sits last in the frame instead of first was bound to a
  reference, `String&& t = Pack();` (0x14147F720, Windows' version from the registry).
- **0x141473BE0** (keeps the flow rules for the next run): only `this` and the argument had each other's register: three members at the end were a member struct of the argument's own type, copied by its assign helper. The text for the serializer bound to a reference (`const String& t = String();`) gave the frame's order.
- **0x1414533D0** (sends what every sampler has): `cond ? Optional() : Optional(n)` had to stand in a small inline helper, which gave the frame pointer, too. In the bucket iterator begin() reads the node first (`t.pNode = *ppBuckets;` before the bucket and the end). `test node` kept after a virtual call: the value was reached through `Sampler* const& p = it.pNode->pSampler;`. The copied count sat in rbx once the shared pointer's destructor read its member twice (`if (pRep) pRep->Release();`) with no local.
- **0x141452C80** (makes metrics): a result moved out of a returned shared pointer, with its count kept in a register and never released: `Shared t; t = f();` with a swapping move assignment.
- **0x141476010** (moves a folder's files): with everything but the frame equal, an inlined compare whose `int r` is set twice left an unused 8-byte slot; `return r != 0 ? r : (int)nA - (int)nB;` has none. `const T& t = Make(...)` from an inline that returns it put the new name's slot behind the old one's.
- **0x1414770B0** (removes empty folders): in the inlined text compare `unsigned long long n = nA; if (nB < n) n = nB;` keeps the length in r8 with a copy in rbx; a Min helper reads it straight into rbx.
- **0x14146E6D0** (hands on a metric's values): a returned owning pointer kept in its slot and register with no test for a destructor after the last call: declare the callee `__declspec(noalias)` and use `T* const& p = tOwner.p;`, then `Add(Owner(tOwner.release()))`. A `has bit` test and clear that stay on the memory go through a pointer: `(*&aHasBits[0] & n) != 0`, `unsigned int* const p = &aHasBits[0]; *p &= n;`.
- **0x141456340** (queues a response, given back one instruction off): `if (!p) return static_cast<Block*>(p); return new (p) Block(t);` in an inline helper keeps the block's members at offsets from the block and gives the null path no code of its own. A compare-and-swap helper that takes the expected count by reference leaves an unused 8-byte slot, as std::atomic does. Arguments in braces, `Item{ Make(t), Copy(u) }`, are evaluated left to right.
- **0x14145F040** (starts the telemetry thread, given back two instructions off): a local struct with a char array gets its cookie only when the array is written through a pointer (`char* const p = t.szName; *p = 0;`), and none with a constructor of its own. A pointer to member of a class that is only declared is 24 bytes: declare it `struct __single_inheritance X;`. `static` on the allocator pointer moves its load in front of the stores before it. A base class that takes the parameters first, then the vtable and an entry struct, orders a runner's stores.
- 0x140C49A20: an inlined strcmp whose loop copies come out as pointer, character, pointer, character: read each character with 'int Next(const unsigned char*& p) { const int n = *p; ++p; return n; }' and loop 'while (a && a == b)'; *p++ in place gives the copies in another order.
- **0x140EC5750** (an array's resize): the loop that destroys the tail counts a negative index up to zero: `T* const pFirst = pData; const long long nEnd = nOld; for (int i = (int)(n - nOld); i < 0; ++i) pFirst[i + nEnd].~T();`. The order in which the constructor writes its members decides which member the loop's pointer is based on.
- **A static guard spelled out by hand** (`mov ebx,18h; add rbx,[rax]`, 0x141459420): add `// iblis: tls:exe` as a first line. **A counter's maximum** as `cmp [mem],reg; cmovae`: `const T& MaxQ(const T& a, const T& b) { return a >= b ? a : b; }` and `nMost = MaxQ(nMost, n);`.
- **0x140FE1C70** (searches a scaled mesh): six more variants of the frame came to nothing, because the 0x10 bytes were a stack argument that its only callee never reads. Count the callee's argument slots before you try local variables.

### From the particle library (2r-l43k, 2026-12-31)
- 0x140F95D10, 0x140FF65C0 (random numbers in a range): `_mm_load_ps` and `_mm_loadu_ps` both come out as `movups`, but the scheduler gives them other places: when one `lea` or `subps` stands one instruction too early or late next to a `movups`, swap the two. Three results kept in a local `__m128 a[3]` get their registers in the reverse order (xmm2, xmm1, xmm0) of three named locals. `mov rdx,r8` before a branch with `sub rdx,30h` in each arm is a second end pointer computed on its own (`pStop = pCur + n;`) and lowered in each arm. A scalar loop that ours vectorises: write it with `_mm_load_ss`/`_mm_store_ss`.
- 0x140FF6730: a member read twice (`cmp [rcx+10h],0`, later `mov eax,[r10+10h]`) came from an inline `IsEmpty()` that returns true early for a null pointer, then tests the count. `__m128 f = _mm_load_ss(p); f = _mm_shuffle_ps(f, f, 0);` gives xmm1 where `_mm_set1_ps` gives xmm0.
- 0x140F95B00: a register saved in a parameter's home slot where ours takes 16 bytes of frame: hand the parameter on through a small class with a constructor (`Handle(p).p`).
- 0x140FF60F0: a constant's `or` that copies the constant first (`movaps xmm3,xmm7; orps xmm3,xmm0`) where ours works in place: the constant stands first in the call as an expression (`_mm_or_ps(_mm_castsi128_ps(_mm_set1_epi32(0x3f800000)), x)`), not as a named local. To share one load between two loops, keep a named `const __m128i tOne` too, and read it with `_mm_castsi128_ps(_mm_load_si128(&tOne))` where the copy is wanted, or as the second operand where it isn't.
- 0x140F50E40: "the given list or a list of one constant": an inline function with a local result that is assigned in both arms, called as `T t; t = Pick(...)`, gives the struct's copy onto itself. `const T t = b ? A() : B();` for two virtual calls that return structs gives each its own temporary, with the first one's slot shared.
- 0x140F47CF0, 0x140F47C00 (still open): `return !p || !n;` in an inline `IsEmpty()` loads the count later than `if (!p) return true; return n == 0;`; try both. A switch value's constant folded into a multiply: hand the stride over as a named local while the switch reads the field again.
- 0x140FF60F0: a caller that relies on which registers its callee leaves alone: copy the callee's verified body into the unit as `static __declspec(noinline)`, with its marker.
- 0x140FCED30, 0x140FDABB0, 0x140FDAA00, 0x140FCC1C0: a table row of three ints read, made positive and lowered by one. Three plain `for (int i = 0; i < 3; ++i)` loops over small arrays (read, `abs`, minus one)
  give the original's registers and its last `lea r13d,[rax-1]`; three locals, a struct or a helper with a switch don't. The compiler unrolls the loops completely.
- The same four: rows of a matrix copied as a struct of four floats (`(Row&)a = b`) give `movups` loads and `movaps` stores, and the stores stay behind the loads that follow. With only struct copies a saved
  register goes to the home slot of the matrix parameter; one row copied with `_mm_store_ps(_mm_load_ps())` counts as handing the pointer to a call and keeps that slot free (functions with a stack cookie).
- 0x140FF8750, 0x140FF7D50: two points a pass. Each load is a statement of its own (`a = _mm_load_ss(p); ... a = _mm_shuffle_ps(a, a, 0);`), and the variables are used again for the third component. The
  second use makes the compiler finish the first sum before the next load, which no nested expression does. The rows come in through `_mm_load_ps`, but the row of the translation through `_mm_loadu_ps`.
- 0x140FF7D50: `movzx r8d,al; test cl,cl; jne; test al,al` for a yes or no that is kept: `bool b = false; if (c) b = F(); if (a || b) { ... }`. With an early `return` in the first `if` the copy goes away.
  Constants keep the order in which the source names them first, so the shuffled axes are named before the plain one. A matrix kept for a call has no stack cookie when it is four small structs with constructors.
- 0x140FD1DF0: an end pointer made with a 32-bit `shl`: `(T*)((char*)p + (n << 4))`. A stride set in both arms wants `if (...) x = 4; else x = 0;`, not `?:`.
- 0x140F505E0: the parameter's own register is lowered while a saved one keeps the end: `T* const pLast = pEnd;`, then `pEnd -= 8;`, and the tail loop runs to `pLast`.

## Lane 31c: arrays of math functions, atomics without std::atomic, and searching (2r-l31k, 2026-12-30)

- **The stream functions at 0x140E36000-0x140E4FFFF** (one operation over vectors of 1, 2, 3 or 4 floats, each side with a byte stride): one template `Stream<Func, FuncSs, N>`; a solved N gives the others. What it takes to get from one N to the next:
  `// iblis: std:c++17` for the tangent and arcsine ones and not for the cosine ones; the inner loop counted in bytes (`for (unsigned long long nOffset = 0; nOffset < sizeof(float) * N; nOffset += sizeof(float))` with `++p; ++q;` in it) is not unrolled where `i < N` is; the output pointer copied to a local in the strided branch only.
- **Table vectors read as `const Vec4& vSin = (const Vec4&)g_...;` instead of `const Vec4 vSin = g_...;`** keep the load next to its first use. By value, both tables were loaded at the top and the function needed two more registers (0x140E3C1A0: 250 differing instructions down to 56).
- **Integer steps on a vector as small functions on the same class** (`AddInt`, `EqualInt`, `ShiftLeft`, `ToInt`, `Ints(n)` made where they are used) got the register numbering right at once; raw `_mm_` calls with the constants in members didn't.
- **Which operand of a commutative SSE operation is copied first** does not follow the source order. It follows from how the two values are held: a class with operators against a raw `__m128`, a value used straight from the parameter against a named copy, a number in a union or an array of four against a plain float (0x140E3D140, 0x140E48B80). Change that, not the order.
- **An atomic with only locked operations needs no std::atomic**: a plain `long` and `_InterlockedExchangeAdd`, `_InterlockedDecrement` (postfix `--` is the decrement, then `++n`), `_InterlockedCompareExchange` give the same bytes. A plain load that must not be folded does need it.
- **A call's argument loaded before `lea` of the first one** (0x1406463F0): pass the text as one struct by reference to a small inline function (`Assign(&p->tText, tText)`), not its two fields.
- `unsigned long long n; QueryPerformanceFrequency((LARGE_INTEGER*)&n);` and not a signed one converted later (0x14078EBC0).
- An 8-byte struct parameter by value moves home slots (0x140C560E0); a member read straight through the pointer a function returned gives the 32-bit load (0x140641CE0).
- A one-byte difference in a jump's target: a statement belongs inside or outside the `if` (0x1400A58C0), or an empty loop between two loops (0x1405959A0, 0x140898BE0).
- A std::deque in the image: copy MSVC's iterator shape (block index, `--end()`, the element in one expression) (0x141299850).
- Compare the open functions with everything matched since the last look (opcode groups of four, registers and constants left out). Many leftovers got a solved neighbour in the meantime.
- **Text comparison is a method of a two-word view, taken by value** (Dec 30; 14 functions, among them seven heap
  managers of 504 bytes and three key lookups). `int TextView::Compare(TextView tOther) const` that calls
  `CompareText(pText, nLength, tOther.pText, tOther.nLength)`, with `nCompare = nLeft; if (nRight < nLeft) nCompare = nRight;`
  and `return (int)(nLeft - nRight);`. The registers follow from it. When the original reads the other side's length again
  for the last subtraction, take that side by `const TextView&`. Example: 0x140853940, 0x1408AF430, 0x140B9EDB0.
- A kind test that the original does with `lea eax, [rcx-3]; cmp eax, 2` and two separate compares after it was written
  `kind == 3 || kind == 4 || kind == 5`, not as a range or a switch (0x140B9EDB0).
- A string's destructor frees a local copy: `char* const pMemory = pData; Allocator()->Free(pMemory);`. With `Free(pData)`
  the text is read again after the call (0x140C007E0: one line, from 20 differences to one).
- A string local under /EHsc: the original's destructor is `noexcept(false)`, returns early when the memory isn't its own
  and has an empty scope object in it (see 0x140AA97D0): no `nop` after the last call, and the out-of-line copy equals
  0x14005FB00. Together with the parameter kept in a small class (`ParamHold`), which frees its argument slot, that gave
  0x140AA8520; early returns instead of a result variable set the last two registers.
- An insert into a tree or hash table that gives a pair: look at the type the node holds first. Ports of solved neighbours
  mostly differ in the element's size or type (0x140BB2350, 0x140E2AD70, 0x14110D830 and 0x1408C1D00 took one edit each).

### The standard library's own code (2026-12-30)

The game builds the MSVC 14.28 library with exceptions switched off, so its containers match from the real headers. This head
matched eleven functions at the first or second try (ready to copy: `docs/handoff/lane31c/stl_head.txt`):

- `// iblis: std:c++17` and `#define _HAS_EXCEPTIONS 0` before the first include. Without the define `_Insert_range`, `_Emplace_reallocate` and
  `append` carry a try block that the image lacks. C++17 decides the order in `_Eos` (text pointer first, then the size).
- `namespace std { template <> void _Deallocate<16>(void*, size_t) noexcept; // 0x140752EC0 ... template <> __declspec(allocator) void* _Allocate<16>(const size_t); // 0x140752F30 }`.
  The `<16, 0>` spelling only compiles without C++17. `_Xlength_error` is 0x1414B8D88, `_Xout_of_range` 0x1414B8DAC, `_Raise_handler` 0x141C76418.
- `operator new` is `void* p = GetAllocator()->Allocate(n, 16); if (!p) return nullptr; return p;` (one register for the null and the result), and
  `g_pAllocator` is `static`: with `extern`, the load for a `delete` moves behind the last stores of the destructor before it.
- Print the function with an explicit instantiation behind its marker: `template size_t Map::_Mybase::count(const Text&) const;`,
  `template void std::vector<T*>::_Insert_range(const_iterator, T* const*, T* const*, std::forward_iterator_tag);`, `_Try_emplace`, `append`.
  A constructor needs a small derived class (0x140753850). A comparison that the image inlines everywhere: a `__forceinline` comparer (0x141309C80).
- One node allocation of three that stays a call: specialise that `std::allocator<Node>::allocate` to call 0x140752F30 (0x1413097A0).
- Two equal calls to a noreturn helper that the image does not merge: give the helper an `int` template parameter (0x1412A8590).
- 0x141307FB0 to 0x14130A180 is **ezOptionParser** (published, MIT), 0x1412A8590 is `std::wstring_convert::from_bytes`.

## A library built from its own sources, second part: FreeType's switches, and functions with jump tables (2r-l34k, 2026-12-30)

- **The build's options are readable from what is missing.** FreeType 2.9.1 here has FT_CONFIG_OPTION_DISABLE_STREAM_SUPPORT set and FT_CONFIG_OPTION_MAC_FONTS, FT_CONFIG_OPTION_GUESSING_EMBEDDED_RFORK and
  FT_CONFIG_OPTION_INCREMENTAL off. A function that is 10% too long with whole calls the image doesn't have usually wants an option turned off, not a rewrite: cff_slot_load and load_truetype_glyph went from
  300 instructions off to a dozen with the last one.
- **Constant arguments make a second copy of a callee.** Where one call of a function passes constants, link-time code generation may inline that call alone: tt_loader_init with TRUE in TT_Load_Glyph
  (0x140993FA0), FT_MulDiv with 64 in Ins_MUL (0x14099D630) and Ins_ISECT, Round_None in Ins_NROUND. Write an inline copy for that call and leave the other calls to the function itself.
- **A static function in the unit whose address goes into a pointer member is called directly after a compare** (`cmp rax, <function>; jne`), once this compiler sees every candidate. The image doesn't have
  those compares. Declare such functions only (`FT_F26Dot6 sub_...(...); // 0x...`) and take their addresses.
- **A table that writes through pointers could change is loaded again; a `static const` one is not.** Pop_Push_Count had to stand in the unit with its values.
- **Arguments read before the first store or after it** tell whether a helper took them by value: `stream->size = args->memory_size` after `stream->base = ...` is stored is no by-value argument.
- **Jump tables end a function's code.** A script that compares up to the next symbol stops at the first table label in our object ($LN...) but reads the whole function from the image, so every distance is
  wrong by the code after the first `jmp rcx`. Cut both at the table that an ADDR32NB relocation (or the displacement in the image) names. 92 open functions have such tables; two were equal all along.

## Lane 38b, fourth part: results set early, unwound time arithmetic, searches (2r-l38k, 2026-12-30)

- **A result flag set to true before the work** (`bFound = true; *pKind = x; ... return bFound;`) moves the scratch copies from eax to ecx (0x140B96F80).
- **A time that must stay `(ticks - epoch) * 100` with the offset added after it**, where ours folds the epoch into one constant: the subtraction in a local of its own and one empty loop before the product.
  Without the loop the local alone gives the unfolded form in a function that takes the file time by pointer (0x140080280, 0x1412E5000) but not once it is inlined (0x140BA18D0).
- **A callback's `Invoke` through a member function with by-value arguments, inlined**, shares the home of a file time read before it; the same call written on the pointer moved the whole frame by 8 (0x140BA18D0).
- **A constructor's member written twice** (`: n30(0) { ...; n30 = 0; }`, one store left) keeps constants as immediates where ours used a zero register (0x140BA18D0).
- **`v.m128_f32[2]` and `_mm_shuffle_ps` for the same element aren't merged**: two shuffles stay two, and the register order changes (0x14085BA90).
- **A cast helper with the null test inside** (`AsRow(p)` that returns nullptr) moves the target of the `je` (0x140C79C00).
- **Plain stores that another branch also does are merged into one tail.** Written through `reinterpret_cast<unsigned int&>` in one of the two they stay apart (0x140115DC0).
- `const unsigned n = nKinds; if (n) { p = pKinds; for ... }` loads the pointer after the count's test (0x140B96DD0).
- **Getters in the early-return form** (`if (!p || p->nType != 4) return 0; Data* d = p->pData; if (!d) return 0; return d->n;`) give `movzx eax` where the one-condition form gives `movzx edx` (0x1401233F0). In a loop, give the
  tests of "not an item" and "no data" their own branch each, with the pointer read before the item is stored.
- **A record copied whole** (`pRecord->tKey = tKey` with a packed 9-byte key) is `movsd` and a byte; three unused bytes after it cleared with memset are `xor eax,eax; mov word; mov byte` (0x140AF2A70). An index that is compared with -1 and
  then used is an unsigned local read once.
- **Objects destroyed by a function without /EHsc that inlined a noexcept destructor from a unit with it** (0x140B8BF70, 0x140AC1610): the code comes out equal with `eh:sc`, but the image's table has the EHs flag clear and starts at +0. No source gives
  that today; `docs/handoff/lane38b/140B8BF70.near.cpp` keeps the source. 0x140AC1EB0, 0x140C08960 and 0x1412A57C0 are of the same kind.
- **Leave the permuter running longer on a source that is one instruction off.** 0x1401233F0 stood at 11 bytes after 90 seconds and came out after 450, with two processes, while other functions were worked on. Then take the changes back one group of
  lines at a time as long as the bytes stay equal; of 40 changes two were needed.

## 2026-12-31 (2r-l34k): ports of siblings, views, noalias

- **Near misses whose source was carried over from build 95032 often have the right code and old offsets.** A score that hides operands doesn't show it. Compare the displacements too, then correct the pads.
- **An untried function is often a sibling of a solved one.** Take the solved source whose instructions are most alike (0.6 and up), move its addresses, and edit what is left. Ten came out this way in one evening
  (0x1409BB800, 0x140094A10, 0x140BC8320, 0x141083A40).
- **`__declspec(noalias)` on the call that comes right after a local was built** (labelled non-original) keeps the local's fields in registers across it, although its address goes to a later call:
  EnterCriticalSection in 0x140BC8320, the two `each` calls in 0x1404B98E0. The sign is `or ebx,1; mov [rbp+20h],ebx` where ours has `or dword ptr [rbp+20h],1`, or a loop over registers where ours loads the fields again.
- **EnTT `candidate()` of a big view** is a chain of `mov rax,[rcx+n]; mov [rsp+m],rax` and one loop: std::min over an initializer list of `std::get<Pool<I>*>(pools)...`; numbered pool types do for the components (0x140532900, 140 pools).
- **Which of the two sizes that search loads first** isn't in the order of the source. Three things moved it: `size()` through a member struct (`packed.size()`), the pools handed to the view's constructor by reference, and one more argument to that
  constructor (0x1404B98E0, two views in one function that load in different orders).
- **A copy loop that counts one pointer and a difference** (`sub rdx,rbx; mov [rdx+rbx],eax`): a second pointer for each element (`T* pAt = pOut; *pAt = *p; ++pOut;`) in an inline template, with one empty loop before it (0x140698C60).
- **`mov rcx,[local]` before the base's vtable is stored, where ours loads it after:** hand the implementation's constructor the members one by one, not the callable (0x141083A40).
- **A search that writes its hit in the loop:** a range `for` over the entries with the setter's value read into a local first gives the pointer in rax and the load before the flag (0x140BC8320).
- **Early returns inside an inlined helper each get their own copy of the destructors;** early returns in the function itself share one (0x140E68EE0).
- **An argument whose value the link folded but that the image still homes** (`mov [rsp+20h],r9d`): pass it as a struct of one member by value and copy it to a local (0x140E6AFB0, 0x140B3B1D0).
- **A frame 0x10 too small with otherwise equal code:** a callee's fifth or later argument was dropped by the link. Library constructors with virtual bases have a hidden "most derived" flag besides the defaults (0x1412BC250).
- **The default constructor of a string that writes the terminator through the pointer it just set** (`pData[0] = 0`) decides the order of the stores (0x14128BC80).
- **Tail calls survive an address-taken local** when that local lives in an inline helper (0x14019BC80).

## 2026-12-31 (2r-l42k): make_shared, shared references, nested pairs

- **A function that makes a shared object** (`mov dword [rax+8],1; mov dword [rax+0Ch],1; lea rax,[0x141645AF8]`) comes out from `"D2R/Allocator.h"`, a `__declspec(novtable)` count base with `long volatile` counts, a block class with real virtuals
  and `// vtable 0x...` on it, and `pMemory ? new (pMemory) Block(...) : nullptr` (or `!pMemory ? nullptr : new ...`: the null branch moves). Models: 0x1408E9470, 0x140698EE0, 0x140C711E0, 0x1412D0910. `contrib/sweep/refs.py 141645AF8 14169B820`
  lists the open ones, `contrib/sweep/vtb.py ADDR` shows how many slots a table has. When a field is stored after its base's vtable but before the derived one, it belongs to the base.
- **The order in which a constructor's arguments are read:** a class argument by value is built before a plain integer is read, wherever it stands. A hash or id read before a moved reference is itself a small class with a copy constructor (0x1408E9470).
- **`T x = None();` as a member initialiser**, an inline function that returns the default object by value, stores the field earlier than `T x;` or `T x = T();` (the `mov byte` of 0x140698EE0; 0x140F414F0). Generator `makeret`.
- **A weak or shared member built from `{ nullptr, nullptr }`** through the constructor that takes object and counts orders its zeroes differently from the default constructor (0x1412D0910). Generator `nullpair`.
- **An optional whose flag is stored before its value**: raw storage, the flag in the initialiser list, the value by placement new in the body (0x140C711E0).
- **Begin and end, or data and count, as a struct of their own** read through its methods: the outer object's register is kept and the two loads get fresh ones (`mov r8,[rcx+30h]; mov rdx,[rcx+38h]`, 0x1405A2750, 0x141286450). Generator `nest`.
- **Create on first use returns the reference by value** from a helper whose local starts empty (0x140F239F0).
- **Shared references, which form the target has:** both fields null after a failed lock is `lock()` with a count read again in each round (do/while); only the object null is a copy that goes on with the value the exchange gave back.
  `mov al,[38h]` is a field read through that nulled object. `lea eax,[rsi-1]; test eax,eax` is `fetch_sub(1) - 1 == 0`, `cmp eax,1` is `n-- == 1`. An address-taken reference reads its count pointer again before DeleteThis. `contrib/sweep/reflib2.py`
  writes the classes with these choices for contrib/vary.py.
- **Unused home slots and pushes in place of home-slot saves:** each `x--` or `x++` of a std::atomic by value leaves one unused slot, `fetch_sub(1)` and `--x` leave none (0x1408B6CE0).
- **A guard whose constructor locks through its parameter, not its member**, keeps the lock's address in one register (generator `ctorparam`); explicit Enter and Leave where the image has several copies of the unlock (0x141307C00).
- **A 16-byte local with an unused half** (a reference and an int) sits in the frame where an 8-byte one takes a home slot (0x14078BA70). An argument struct that is the tail of a bigger unset local explains 16 unused bytes below it (0x1405A2750, 0x1408B5AE0).
- **A swap written as a template helper** gives the image's order of the six moves where the written-out swap doesn't (0x14005D510).
- **Two rewrites at once find what one doesn't**: `contrib/sweep/sweep.py pair GEN1 GEN2 MAX` applies the second set to every result of the first.
- **A search loop in other registers than the image's** (end pointer in r8, not rax, and the start read before the count): the image loops over the container, `for (Item& t : tItems)` with `begin()` and `end()`. No spelling of
  the loop with two pointers gave it (0x1405913D0). Keep `pFound = &t; break;` when the image tests the result again.
- **The null test of a small callable kept as `mov rax,this; test rax,rax`** where ours folds it to `test [r9],-2`: one `if (pNode && pNode->tFunction.Get())` with a single way out; early returns spoil it. The key widened to 64 bits
  before the lookup (`const unsigned long long nId = p->nId;`) puts its load before the table's null test (0x1408B28E0).
- **make_shared of a class with only a virtual table** (0x1402C4660, twin 0x140076980): the block with the object as a real member (`Checker tObject;`), `!pMemory ? nullptr : new (pMemory) Block`, and the shared reference made from
  `&pBlock->tObject`. The table is then stored through the block's register, not the object's.
- **An object with two virtual tables, both stored after its members** (0x140CD2BA0): the members and an enable_shared part in a `novtable` base, a second `novtable` base for the listener, the fields behind it in the class itself.
  The two stores kept their place only with one empty loop behind the constructor's first statement.
- **`contrib/sweep/climb.py VA FILE`** goes on from the best rewrite with the next one, a few sources wide; `rangefor` in muts.py writes pointer loops as loops over a span or the container.
- **bzip2's functions** come out of the published source as C (`// iblis: lang:c`), with 0 for what the link dropped (0x140B653E0).
- **A test against zero as `<= 0` or `> 0` on an unsigned value** keeps the value in a register (`mov eax, [m]; test eax, eax` and later `cmp [m2], eax`) where `== 0` compares
  the memory with 0 (0x140ABF1F0, 0x14145E190, 0x14145E260). With two counters in one condition, a helper `Empty(a, b)` that takes both by value and returns `a == 0 && b == 0` does the
  same with plain comparisons. Generator `uzero`.
- **The allocator's pointer as a static of the unit** (`struct IAllocator; static IAllocator* g_pAllocator;` before `#include "D2R/Allocator.h"`, labelled non-original): the load of
  the pointer then moves above stores, and isn't repeated after calls (0x1412FF610, 0x14145E260). Generator `allocst`; try it on every make_shared near miss.
- **A buffer's pointer still in its register when the destructor frees it**, where ours reads it back from the object: the function that fills the buffer is
  `__declspec(noalias)`, labelled (0x1412A5CF0; guards and helpers that carry the pointer change the tests of the owner bit instead). Generators `noali` (each callee, all, all but one)
  and `ltcg` (all callees noalias, all globals static, both: a starting point for the other generators).
- **Unique insert into a red-black tree** (callers of 0x1400A60F0 and 0x1400A00B0; the older sources with `goto Found` and `goto Exists` stay one register swap or more off):
  a helper that returns the link to hang the node on (null when the key is there) and gives the parent and the found node through two separate references, set in every branch;
  another that makes and hangs the node; the caller fills the result. Eight functions came out equal at once: 0x1412B3F50, 0x1410C3C40, 0x1410C3D90, 0x140C98990, 0x1407AFE90,
  0x14145AD60, 0x1409ED590, 0x140C95880. `contrib/sweep/rbgen.py` writes it. The static bodies of the two callees have to be in the unit.
- **An inlined helper whose last return is inside a block** (`if (ppLink) { ...; return pNew; } return pParent;`) keeps its result in a register of its own, where one return at the
  end lets the compiler fold the caller's `+ 0x30` into it (0x1409ED590). An unreachable loop after the return does the same and shows where to look.
- **A shift count with `mov ecx, r8d; and ecx, 3Fh`**: `1ull << ((unsigned int)nId & 63)` on a 64-bit index (0x1409ABE20).

## Red-black tree searches and inserts, all from one shape (2r-l42k, 2026-12-31)

Callers of 0x1400A00B0 (the node before) and 0x1400A60F0 (the repair after an insert). Keep both bodies in the unit as `static __declspec(noinline)`: they say which registers live on.

- **Insert position with a hint** (0x140C4C880, 0x140BEF1A0, 0x140C05E30, 0x14086B4C0, copy one of them and change the key type and the tree's address): the hint is an **iterator, a one-member struct by value**.
  With a plain node pointer as the parameter the compiler keeps the hint in rbx, a field it should read again in a register, and everything after it moves (58 differences; with the struct 0).
- **Insert position without a hint** (0x140AA1960): write everything in the function itself and return `{node, link}` with braces in each place. A helper that returns the place, or fills it through references, costs 30 to 50 instructions.
  A comparison that has more than one step returns -1, 1 or 0 and the search asks `< 0`.
- **operator[] of a map** (0x140B46830): a helper that returns the link and gives the parent and the node found in two outputs, `pFound = pParent; if (Less(pParent->key, key)) return &pParent->pRight; return nullptr;` at its end,
  then `if (ppLink) pFound = InsertAt(...); return &pFound->tValue;`. The fix-up of the global map at 0x141C2D538 drops its `this`: nullptr there.
- **An intrusive set's insert** (0x1407AF7E0): the comparison takes its keys as `const Place tKey = PlaceOf(pNew)` or by reference; `IsBefore` is one `if` for both, one for each and one for none; the node before is a small loop in the unit, not the call.
- A helper that isn't inlined shows as a function of 36 bytes: use `__forceinline` for the search, `inline` gives up at about the size of two comparisons.
- `const int* const p = &nOffset; return (const char*)p + *p;` gives `movsxd rdx,[..]; lea rax; add rdx,rax` (0x1409ECF40).
- A new map node: `Pair(const K& k) : first(k) { new (&second) V(); }` has a zero register of its own for the value; a parent taken as `const&` and copied after the allocation is read again after the call.
- noalias on the function that gets a temporary's address lets the temporary's stack slot be shared with a spill.
- A string of one character built by a loop over pointers, assigned through a wrapper `Assign(const String&)` (0x140C4C540). A null test after the copy of a counted reference: a labelled empty loop in front, and the target pointer as the first local (0x140E78FF0).

## Component functions with the real EnTT headers, settings read from JSON, and the frame order (2026-12-31, chat 2r-l31k)

- **`emplace`, `emplace_or_replace` and `get_or_emplace` of a component** come out exact from the real headers (`entt/entt.hpp`, `_HAS_EXCEPTIONS 0`,
  `ENTT_PAGE_SIZE 1024`) with an explicit instantiation behind the address. Models: 0x14081DB40 (`sigh_storage_mixin::emplace`), 0x14059B0B0
  (`basic_storage::emplace`, ends in `mov rax,[pool+40h]; sub rax,size`), 0x14080AAD0 and 0x14080C370 (`emplace_or_replace`), 0x1404E8F70
  (`get_or_emplace`), 0x1404F6110 (a component without data, inlined in a loop).
- **Keep the component an aggregate** (no constructor of its own; `C() = default; C(C&&) = default;` are allowed in C++17). EnTT then builds a temporary
  and pushes it back, as the original does, and a temporary that is not zeroed first. A constructor of its own changes even the operand order of the
  lookup (`[rdx+r12]` and `[r12+rdx]`, 0x14080C370). The member types need a declared move assignment or the headers refuse them.
- **The call that moves the temporary in** is `std::_Normal_allocator_traits<std::allocator<C>>::construct<C, C>`, specialised `__forceinline` around the
  verified move constructor. `__declspec(noalias)` on `_Emplace_reallocate` keeps the temporary's values in registers (0x1405B0E00).
- **`patch` as a call of its own** (0x14080C890): specialise `emplace_or_replace` with `template<> template<> decltype(auto)` and EnTT's own body, and call the
  verified function in the first branch.
- **The empty text with a buffer of its own**: `pData = aBuffer; nSize = 0; *pData = 0; nCapacity = n; bLocal = 1;` in this order when stores of
  several texts interleave (0x140824710, 0x14058EFF0). `nSize = 0` first, buffer last, when size and capacity must not merge into one constant (0x14080C370).
- **Zero members**: an `int` 0 shares the zero register, a `float` 0.0f can stay an immediate; try both for each member (0x1405B0E00).
- **RapidJSON lookups**: `FindMember` returns through a hidden pointer; `const JsonObject t(it->value); Find(t, "x") != t.MemberEnd()` keeps the member
  pointer, `it->value.FindMember` folds `+10h` into a register (0x14058F9C0). A text read from the file is built, moved into a short string and
  then assigned: put the first two in a function that returns the short string, so that the first one is gone before the assignment (0x14058EFF0).
- **The frame's order under `/GS`**: locals by size, then the buffers next to the cookie. A struct of more than 8 bytes **without any pointer in it**
  counts as a buffer. If ours puts such a struct at the top and the original does not, one of its members is a pointer there (0x14027D0A0). A hole of
  8 bytes behind a small struct whose address is passed on is a member that nothing sets.
- **Two or more temporaries in one home slot** (`[rsp+78h]` used three times): the callee that got the first one's address needs `__declspec(noalias)` (0x14058F9C0).
- **A constant of 12 or 16 bytes that goes into a constructor**: declare it as `static const T g = {values};` with its address behind it, not `extern` (0x140847660).
- **`_Emplace_reallocate<>()` that clears the element first**: value-initialisation; specialise `construct<C>` with `memset` and `new (p) C` (0x14053EE30).

## Settings read from JSON: known callees, home slots, reloads (2r-l31k, 2026-12-31)
- **The body of a callee has to be `static`** to give its registers away. The verified bodies of FindMember (0x140066420 with 0x140066B50) and GetDouble (0x1400C4D20), as `static __declspec(noinline)` with their markers, keep r9
  alive across the call and let the locals whose address goes to them share one stack slot. A member function written with its object as a plain parameter does (0x140590410, 0x1400D25E0). In a function with a stack cookie the same
  bodies free the home slots for the register saves (0x14007D9F0, 0x140478840).
- **A local of the original lies in the home slot of a parameter that ours keeps for a register save** (every slot 8 bytes on, rbx saved in `[rsp+70h]` instead of the frame): copy the parameter into a local at the
  start, `T* const p = pParameter;`. The parameter is dead then and gives its home up; 0x140590410 went from 61 differences to 5 with that line.
- **The same in a function with a stack cookie**: a wrapper struct around one pointer (rapidjson's GenericObject) needs its own copy constructor; as a plain struct its home slot stays reserved.
- **The object is not read again after a float is stored, but it is after an int**: the float is made with placement new, `new (pValue) float(f);`. The compiler takes that storage for its own. It does the same as `__restrict` on the
  object, without the proof (0x1400D25E0).
- **A default that jumps straight to the store, past both range tests** (`je` over `test/js/cmp/jge`): the tests stand inside the `if (found)`, as two `if`s of their own; with `&&` they become one unsigned compare (0x1400D25E0).
- **The order in which the size and the pointer of `MemberEnd()` are read** turns with small things: the end in a local of its own (`const It tEnd = MemberEnd(p); if (it != tEnd)`), a copy of the iterator, the conversion to float in a helper.
- **`xor` and `lea` operands the other way round in a vector's growth** (`mov rax,old; xor rax,new` and `lea rax,[half+capacity]`): the original has one more loop there, mostly the destruction of the old elements. Where the elements
  need none, an empty loop at the top of Reserve does it (labelled; 0x1404AC670).
- **A raw `char a[N]` lies above the other locals**; wrapped in a struct it takes the place its declaration gives it (0x1404AC010).
- **An optional whose flag is cleared by the destructor**: a plain struct `{ T tValue; bool bHasValue; }`; a union with a class member is laid out differently (0x14047E070).

## Object placement, maze rooms, monsters: register priorities by the way a local is held (2r-l41k, 2026-12-31)
- **One register pair is the other way round, or a loop's locals sit in other registers, and no order of statements helps**: change how one local is *held*, not what it does. Three forms, all plain C++:
  `struct { int n; } t;` instead of `int`, `T* const& p = f();` (a reference to the result), and `const int& n = p->nX + 0;` (a reference to a copied value). Barrels, crates and the shrine test
  (0x140327A90, 0x1403280D0, 0x140325DB0) and rows of objects along a wall (0x1403289F0, four sizes and places read into references before the branch) came right with nothing else.
- **A node pointer tested and stepped in one register, its members read through a reference to it**: `Room* pNode = first; Room*& p = pNode; for (; pNode; pNode = p->pNext)` with `p->` in the body. The bounding box
  loop in 0x1402A7B70 needs it, together with the source room in a one-member struct and `const Coord* const&` for both rectangles of the first distance test.
- **`contrib/permute/fastwalk.py` finds these in a minute or two when the source is within about 60 instructions**. It stops at local minima: take its best, `fastwalk_reduce.py`, rewrite the rest in plain words, start it again
  (0x1402A7B70: 65, 56, 20, 16). Its score doesn't count asserts, so 0 to 2 can be equal: ask the judge.
- **A volatile register still used after a call to a function next door** (rcx not set again for the clean-up call in 0x1402A82C0): the callee's verified body as `static __declspec(noinline)`; without `static` it has no effect.
- **The game's roll with both halves named**: `const ull n = K * low + high; const unsigned nLow = (unsigned)n; const unsigned nHigh = (unsigned)(n >> 32);`, stored low first or high first as the original does, `return nLow;`.
  A one-member struct around the 64-bit value decides the registers (0x1403289F0). `Roll(s) % 3` written directly, not through the limited roll, lets the later rolls take the seed from registers.
- **`Roll() & 7` as an index**: `const int` gives `[rcx+rdx*4]`, `unsigned` gives `lea` first (0x140325DB0).
- **The limited roll with its mask worked out by the caller**: `RollByMask(s, nMax, nMax - 1)` with `const int& nBits = nMask & nMax;` before the test for `nMax <= 0` (0x140326270).
- **A point copied by fields, not as a struct**, keeps two 32-bit moves (0x140325DB0). The other way round, `mov rdx,[p]; mov [slot],rdx; mov edi,edx; mov esi,[slot+4]` is a struct copied whole into a local and read through
  `const int&`; the function that returns the place gives it by value (0x14038E180; 0x1403D0480 is 6 bytes short with it).
- **A value from a call that the caller must see as first argument**: `this` in rcx and the result buffer in rdx is a member function that returns a struct (0x1404AE600).
- **A stack cookie that ours adds or lacks**: put the verified callee's body in the unit (0x14023E300, 0x14044B090).
- **Jump targets one byte off, the rest equal**: one more null test before the second inlined helper (0x1403AD9A0).
- **`xor eax,eax` before a test and a `cmovne` after it**: `switch (b) { case 0: ...; default: ... }` with a result variable (0x140367FB0). `(dw & 0xFFFF) > 0x7FFF` keeps the unsigned compare (0x140307F50).
- **A two-dimensional `extern` table has no usable marker**: `typedef int Pair[2]; extern Pair g_x[2];   // 0x...` has (0x1403289F0).

## Whole-tree passes that paid: results by reference, records cleared whole, turned conditions (2r-l34k, 2026-12-31)
Each of these was tried by script on every open near miss; the numbers say how many came closer.
- **A call's result bound by const reference** (about 215): `const int& x = X(u);`, `T* const& p = f();`, for locals that never change. It turns base and index of a `lea` (0x1400F5EF0, the two unit coordinates), swaps
  registers, and moves loads (0x14039D6C0, 0x140255B30, 0x1402633A0). Try all locals at once, then one at a time; `const int&` and `const unsigned int&` differ (0x14039D6C0 needs the unsigned one for a difference with an unsigned roll).
- **The limited roll** (44 of 151, then 40 more): seed step with the high half stored first, `const int& nMax` or `int nMax`, and the test `(unsigned int)(nMax - 1) & (unsigned int)nMax`. The casts alone gave 0x1402BD410 and 0x1400F5EF0.
- **A record made with `new (p) T()` that the original clears whole and then writes again in part**: T has default member initialisers and at least one member without one. Value-initialisation clears the object first, and only the
  stores for the members without a value (and for padding) are left of it: they stand first, with a zero register of their own. 0x1400657C0 (last int without a value), 0x140AC1C70 (two members and seven bytes of padding),
  0x14034DAB0 (a damage record in a list node). A user-written constructor doesn't clear anything, so an `= {}` where the original stores field by field means the opposite: declare the record plain, with constructors on its parts (0x1403A6E60).
- **`xorps` for the first 16 bytes and a second zero register for the next 4**: one array member, `int a[5]`, value-initialised (0x1402803D0). The same five ints as a pointer pair and an int share the other zero register.
- **A zero in eax for an atomic member, the rest in esi**: the member is built with `new (&p->n) std::atomic<int>(0);`, before a `memset` of the fields behind it (0x140BEE2F0).
- **Turned conditions** (about 160 of the first 1,300): the early return written the other way round, the two branches swapped, or a guarded tail. `if (!(a && !f())) {...}` is `if (a || f())` (0x1404F3600); asserting before the use
  instead of `if (p) {...return;} assert` (0x1402D0290).
- **`cmp eax,2; je; cmp eax,1; ja`**: `if (n == 2 || (unsigned)n > 1) return;` keeps the registers that the `switch` form loses (0x14034DAB0).
- **`lea eax,[rsi-1]; test eax,eax` after a `lock xadd` of -1**: a helper that returns `nBefore - 1` with `nBefore` a const reference (0x1404C57F0). A plain comparison with 1 or `_InterlockedDecrement` gives other code.
- **`std::max` in a growth function**: `Max(8u, Max(nRequired, nCapacity))` written with `a > b ? a : b` on const references (0x140C24090).
- **A null test repeated in front of the second comparison of one pointer** (`cmp [rax],7 ... test rax,rax; je; cmp [rax],5`): a helper `IsType(p, n)` that tests the pointer itself, called twice with the member (0x1400AC000).
- **`not ecx` after a remainder**: `~(Roll(s) % 5)`, not `-1 - n`. Look at the shift behind the multiplication: 2 is a division by 5, 3 one by 10 (0x140125F70). A seed that is a global is passed as `&g_seed`, never copied out and back.
- **An allocator object at a known address**: call it through a pointer (`(&allocator)->Free(p)`, or a function that returns `&allocator`). Called as an object its virtual functions are bound differently (0x1402BD410).
- **`p->next` through a row pointer moved by bytes**: `nStep = nSkip * 2ll` in a local before the loop, the pointer stepped through `char*` (0x1402633A0). The count of rows as `(unsigned)(nBottom - nTop) + 1`.
- **An iterator class instead of a bare pointer** (`*`, `++`, `!=` only), in a range `for` or a plain one, gives the loop's registers (0x140BB2BE0, 0x141299480, 0x140F96A40).
- **An accessor with its own null test as a call argument** (`UNITS_GetCastId(u)`) orders the argument stores (0x140191B90); one that returns `0xFFFFFFFFu` instead of -1 gives `mov r,-1` instead of a `lea` from a known register (0x14010B4C0, 0x1403A6E60).
- **Globals as `static`** keep a seed's stores apart from the globals' own (0x1400AFFA0, 0x1400AFBE0).

## Big functions of published source: PCRE and FreeType (2r-l35k, 2026-12-31)

From pcre_exec (0x14125FAE0), pcre_compile2 (0x141250D50), compile_char1_matchingpath (0x141275E80), cf2_doFlex and the other FreeType functions; still open: _pcre_jit_compile (0x141283C10).

- **First compare the calls, in order, with the image** (`docs/handoff/lane35b/pcre/calls.py`). It shows at once which helpers are inlined, which are kept, and which are inlined at one call and kept at the next.
  For the last kind write the text twice: `x_inlined` (forceinline) at the one call, and the recorded function at the others.
- **A volatile register (r8 to r11) that lives across a call** means the link knew what the callee leaves alone: the callee's recorded body has to stand in the unit, `static __declspec(noinline)`. It must be the
  recorded one with its proven `__restrict`; a body that differs gives other registers, and the judge refuses it.
- **A library's own statics must be `static` in the unit too**, with their address comments (sljit's `sse2_data`, `compiler_initialized`): only then does the compiler know that a store through a pointer doesn't change them.
- **A pointer read back after a call that can't change it** (`c->buf = malloc(..); c->abuf = malloc(..); if (!c->buf)`): the image keeps the first result in a register. Keep it in a local of your own and say so.
- **`__restrict` belongs on the pointer to a fresh block, in its own scope** (`T * __restrict fn = malloc(..); ..; functions = fn;`), not on the variable that can also hold an older pointer: the stores behind it move otherwise.
- **An argument that every caller passes as the same constant**: rename the parameter `passed_x` and define `const T x = 0;`. The callers' setups are gone from the image; the callee needs a reviewed entry.
- **The same test written twice in a function**: `BOOL so = (flags & X) != 0;` and `!so` the second time made pcre_exec equal.
- **Base and index the wrong way round** in one address (`[rbx+r12+2]` for `[r12+rbx+2]`): what the pointer is counted from decides it. `codestart = (pcre_uchar *)re + ((nametable - (pcre_uchar *)re) + n)` for `nametable + n` turned it.
- **A helper written with two returns** (`if (c) return TRUE; return FALSE;` for `return c;`) turned `or rbx, r12` into `or r12, rbx` in its caller: try it before a third empty loop (two are the limit).
- **Two registers swapped in one inlined helper**: 3,500 loops, noalias and `__restrict` settings did nothing, small changes of the helper's own loop did (`i != n`, a cast on `i`): vary the helper's text first.
- **Padding before a loop** is only made when it takes 8 bytes or less. So an argument setup that the link removed (`mov r9d, n`) shifts it: don't chase nops before every setup is accounted for.
- **Search**: `sa.py` (anneals over empty loops, noalias and `__restrict`), `ms.py` (over which callees are bodies, prototypes or inlined), `mn.py` (shrinks a solution), `ex2.py` (every single change, by score). Compare with registers masked first,
  then plainly: the masked score hides swapped bases.

## Hash map emplace, and what the original knew about its callees (2r-l38k, 2026-12-31)
Fourteen functions that several chats had left at "this and the link swap registers" (0x140C68450 and its five twins, 0x140142FB0, 0x1401569D0, 0x140762560, 0x140C685F0, 0x14011B300, 0x14011B4F0, 0x140085CA0, 0x1407DAC90) came
right together. The swap was never the problem; two facts were missing that link-time code generation had:
- **The text hash 0x14005F960 writes nothing.** Declare it `__declspec(noalias) unsigned long long sub_...(unsigned long long pKey, unsigned long long nLength);` with a differs line. With a pointer parameter noalias still allows
  writes through it, so the key has to be an integer there. The sign in the original: members of the map read *before* a branch whose one side calls the hash (`call grow; mov rbx,[rdi]; mov rdi,[rdi+8]; test al,al`), although the
  source reads them after it, in `ppBuckets + nBuckets`. Copies of the members in locals look the same but weigh less, and `this` lands in another register.
- **`memcmp` stays the compiler's own function** (no `#pragma function(memcmp)`). Then the key's text pointer is a value that lives through the search loop. The compiler gives it a callee-saved register and then reads it from memory
  after all: **a callee-saved register that is pushed and popped but never used**. If the original has one, look for a value whose memory can't change, not for an unused local.
- **Which part of the compare counts**: the shorter length by value, `CompareText(const char*, const size&, const char*, const size&)`, `== 0` in a second helper that takes references. `cmp ebp,esi` instead of `mov eax,ebp; sub eax,esi`
  is `(int)nLeft == (int)nRight` or a result variable that starts at 0.
- **The pair's address as a local** (`Pair* const pPair = &pNew->tPair;`, used for the key everywhere, while the node's destructor runs on the node) fits all of them, whether the original keeps it in a register or folds it.
- **Two register orders in one family**: write one template for all members, solved ones included, and keep only the choices that fit every solved one. That shows which choices are free and which facts are missing.
- **A constant argument** (every caller passes the same name): copy the unused parameter into a local, or its home slot isn't free for the spilled bucket.

## Particle samplers and a curve sampler: what a known callee tells, and how to write it (2r-l31k, 2026-12-31)

From 24 functions of the particle library (0x140F61DA0 to 0x140F68230) and the near misses on the way.

- **A callee's body tells more than registers.** With the body of 0x140F609C0 in the unit (`static __declspec(noinline)`, equal to the recorded one) the compiler also knew which locals of the caller that call can't change, and kept two of
  them in registers across it: 0x140F68230 went from 134 lines off to 48 with no other change. Look for it when the image uses a value after a call that ours reads back from the frame, though its address has been handed out.
- **How that body is written matters, even when its bytes are the same.** `const Span& tOut = *pOut;` and `tOut.pData` in the body of 0x140F60B80, where I had `pOut->pData`, makes the compiler expect a write to the argument, so the caller
  reads the fields back after the call as the image does (27 lines off, then 8). If our code forwards a value that the image reads again, vary the callee's text (reference local or pointer), not the caller.
- **`int i` against an unsigned count** in the particle loops (`for (int i = 1; i < nCount; ++i)`) decided registers and operand order in ten functions where every other form left 5 to 40 lines.
- **A context pointer read through a reference** (`void* pHeld = p->pContext; void*& pContext = pHeld;`), and **one small struct for the arguments that every call shares** (`struct Way { unsigned nFlags; const View& tOut; const Vec4& tAxis; bool Run(...) const; }`)
  settled 0x140F63950 and its five twins (22 lines off, then 0).
- **`alignas(8)` on a small constant whose address is handed out** (`alignas(8) const int nZero = 0;`) where the image gives it eight bytes of the frame (0x140F635A0 and five twins).
- **The order in which the values are read at the start of an inlined helper** decides whether the compiler reads the common fields once before the branch. The image of 0x140F60530 reads them in each branch: the helper there reads its constant first
  (`const __m128 v = g; const unsigned nBytes = n * 16; char* p = t.pData + ...`), 165 lines off before, 58 after.
- **Six products, one order**: a determinant (0x140E88330) was 71 lines off by the order of its six named products alone. All 720 orders take a minute with vary.py, and one was exact.
- **`if (!t.Empty())` with a member that tests both fields**, after both were read into locals, puts the second read before the first test (0x140F609C0).
- **An empty array `void* a[3] = { };`** gives `movups` plus one store; the zero of the next local then comes from the same register if that local is declared right after it.
- **Old near misses marked "the link keeps X in a volatile register"** are worth a new look: put the callee's recorded body in the unit with contrib/known.py, then mend what is left. Eight came out equal that way (0x140F7F0E0, 0x140FB4760, 0x140FD30A0, 0x14065FD50 and others).
- **`x == 4 | n == 1`** (one bar) for `sete; sete; or`; a float tested for infinity and NaN with `_mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f)))` keeps the three compares apart, a union merges the first two.
- **`(int)f` written twice, once named and once in place**, keeps `- x + x` from cancelling (0x14060AE20). **`Move(String(text))`** with the temporary handed straight to the inline move gives it the higher stack slot (0x1407D4CC0).
- **Bits set and cleared by a flag** (`if (bOn) a[w] |= m; else a[w] &= ~m;`, word first, then mask) give `shl; or` where `a[n >> 5] |= 1 << (n & 31)` gives `bts` (0x14085FE50).

## Steering without a barrier, structs by value, volatile state enums (2r-l42k, 2026-12-31)

- **A function that is equal only with `volatile` or a barrier that nothing proves**: strip the trick and put a labelled empty loop where it stood
  (`for (int nOnce = 1; nOnce; --nOnce) {}`, "non-original: ..."). It holds loads behind the stores before it, as the volatile read did.
  0x1412DE110, 0x1412E0420 and 0x1412F7BF0 (a base's `pHost->Remove(nId)` behind the member's vtable store) came out equal at the first try.
- **A deleting destructor written as a plain function** and one or two instructions away: write the real classes (`// 0x<VA> thunk vdtor:<Class>`) with the
  allocator header's `g_pAllocator` as a `static` of the unit. The compiler knows its own vtable store can't reach the global, a store through a
  member can (0x140771C40). A derived class whose destructor the compiler makes itself (only a member to destroy) leaves out its own vtable store.
- **A pointer parameter wrapped in a one-member struct by value** (a reference or an iterator class in the original) moves the parameter to another register
  than ours, for unused parameters too: 0x140BEE2F0, 0x140C8D9A0, 0x1401384E0, 0x1408B5E30, 0x1408D9A30, 0x1412B1290, 0x1405FA7A0. Try each parameter alone first.
- **`cmp cl, 4` or ecx for a state that another thread writes**: a `volatile enum class State : unsigned char` (or int) member; `std::atomic`'s load gives al
  or eax. The comment names the locked instruction that writes the same field, without one the reviewer refuses it (0x1408B5E30, 0x1408D9A30).
- **Two callables with one folded vtable** are two classes in the source (0x140C8D9A0).
- **A walk over a hash map**: `const Iterator tBegin = Begin(p); Iterator it = tBegin;` keeps the entry's null test; `operator++` as
  `if (pNode) pNode = pNode->pNext; if (pNode) return *this;` before the search for the next bucket (0x1401384E0).
- **One shared block that returns zero** for several tests: an inline helper with early `return 0;` (0x1412B1290).
- **`mov rax, [rax]; call [rax+8]` for an allocator call** needs `// iblis: std:c++17` (0x140C4B430).

## Counted lists, entity components, upload helpers (chat 2r-l33k, 2026-12-31)

- **Home slots or saved registers one step off in an inlined list copy** (rbx at `[rsp+58]`, not `[rsp+50]`): `nCapacity = n; bNotOwned = 0;` through bit fields leaves a temporary. Write the
  whole word: `nCapacity = n & 0x7FFFFFFFFFFFFFFFull` with a plain 64-bit member (0x1408A9A10, 0x14085AB20).
- **An EnTT visitor that looks a key up, adds a component and fills it** (0x1407C6030, 0x1407C65D0, 0x1408970A0, 0x1408973F0, 0x140897EF0; earlier 0x140898180 and 0x1407C68A0): copy one of these. The search
  goes on from the last hit; when the table and its first entry swap registers, read the first entry through a reference (labelled in 0x1407C68A0). The callback is a functor with `nEntity` by
  value: the copy it makes is the `mov [rsp+20h], edi` after the emplace. The Debug twins of the callbacks are at 0x142EA54C0 to 0x142EA7000.
- **`mov dword [x], 0FFFFh` eight times, ours one `movdqa`**: the fields are `unsigned int`, not `int`. The compiler joins `int` constants, not `unsigned int` ones (0x1408970A0, 0x1408973F0).
- **Two numbers clamped to 0..1 and packed to 16 bits, `lea rax,[hi]; lea r8,[v]; cmovbe rax,r8`**, dead stores of 1.0f and of 0 to the stack: a constructor from `std::initializer_list<float>` with a loop over the two,
  `Clamp(t.begin()[i], fLow, 1.0f) * std::numeric_limits<unsigned short>::max()`, the low bound declared before the loop (Debug 0x1412A3C20; 0x140897EF0).
- **A field stored before the zero of the field in front of it** (`mov [rdx+0Ch],K; xor ecx,ecx; mov [rdx],rcx; mov [rdx+8],ecx`): the vector is filled by a loop, `for (i < 3) a[i] = f` (0x140897EF0).
- **A component's default values as joined 16-byte constants**: default member initializers and an own empty constructor, `__forceinline T() {}`. With `T() = default`, `T{}` clears the whole object first (0x140898790).
- **A returned struct that sits below a bigger temporary in the frame**: the member copied out of it has the target's own class type, not a raw block of the same size (0x1408970A0).
- **A placement `operator new` that keeps its null check** is the game's own, `noexcept`; the one in `<new>` drops it (0x1408BC370).
- **`bool` flags set one by one that become `mov dword [x], 1`**: four separate `= true/false` stores; the 1 is then shared with `fetch_add(1)` (0x1408BC370).
- **A status `{bool; int}` returned by a virtual call** goes to the frame, the handle to the home slot, with a named local in an inner block (0x1409A2380).
- **A callee's volatile registers kept over a call** (r9 to r11 still live): a `static __declspec(noinline)` copy of the matched callee in the unit. It must be `static` (0x14059FC60, 0x140703C70, 0x1405FC3A0).
- **`GetType(p)` whose result is tested twice in a switch**: `int n = 6; if (p) n = p->nType; return n;` (0x1400D6320, 0x1400B94B0).
- **Release of a shared pointer, `lea eax,[rsi-1]; test eax,eax`**: `const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1); if (nLeft - 1 == 0)`, with a local copy of the count's pointer (0x1404C0F70).
- **A stack cookie in a function with no text buffer**: a struct over 8 bytes without pointers is enough; `char aStorage[n]` for a list's inline room gives the cookie, `void* aStorage[n]` doesn't (0x1407C65D0).
- **`unsigned long long n = (unsigned long long)(long long)nSlices << nSamples`** for a sign-extended count shifted as 64 bits (0x14090D490).

## Old attempts of the monster, player and unit code: what brought them back (2r-l41k, 2026-12-31, second part)

- **Look at the offsets first.** Attempts from before Dec 24 were written for build 95032, and several structs moved. Everything behind +0x29C of the client record is 0x30 lower (unit type 0x26C, player 0x278, game 0x2B0, flags 0x4E0, next 0x628), and
  the data tables moved too (0xF98 to 0xF60, 0x11F0 to 0x11B8, 0x1278 to 0x1240). When most of the differences are only a displacement, fix those and compare again before trying anything else: 0x1402F3750, 0x1402E7500, 0x14035FD60 and 0x1403FB620 were equal or nearly so afterwards.
- **`UNITS_GetCoords`, for a point that is read after it.** Copy the static path's point as a whole (`*pCoord = pUnit->pStaticPath->tGameCoords;`) and the dynamic one field by field, and let the caller hold a pointer:
  `D2CoordStrc tCoord; D2CoordStrc* pCoord = &tCoord; UNITS_GetCoords(pUnit, pCoord); f(pCoord->nX, pCoord->nY);`. The original loads eight bytes, stores them and reads the halves back; two int copies never do that. Solved 0x1403D3160 and 0x1403D0480.
- **Getters that test for null.** `UNITS_GetUnitType` gives 6 without a unit, `UNITS_GetClassId` and `UNITS_GetUnitId` give -1, `UNITS_GetAnimMode` 0. Written that way and used in the other getters (`if (!pUnit || UNITS_GetUnitType(pUnit) != 0) return nullptr;`), the second test leaves no
  instruction, but it changes which register things get. It solved 0x1403A59A0 and 0x1402C4460 and was part of 0x14035FD60.
- **What a dropped argument was.** The Debug build still passes it, and debugdis.py shows it: 0x1403130A0 gets the packet number 0x28 as its second argument, 0x14036AB50 the skill's level as its fourth. A value seen there may be written; it can change the registers around the call (0x1403FB620 needs it). Without such evidence pass 0 or nullptr and say so.
- **A call through a virtual function whose address is loaded before the arguments are computed:** C++17's order of evaluation, `// iblis: std:c++17` (0x14035FD60).
- **The original keeps a value it read across a call:** it saw the callee's body and knew that it writes no memory. A copy of the matched callee as `static __declspec(noinline)`, with its address above it, does the same (0x14020BB00 and 0x14020B870 in 0x14035FD60, 0x14032BC10 in 0x1403D0480).
- `std::find_if` with a lambda that captures the key by reference replaces a hand-written loop where the original's looks odd (0x1404BB670).


## Index and step in a product, slots of temporaries, and a population search (2r-l31k, 2026-12-31, second round)

From 0x140F60C70 (986 bytes, moves points by three curves) and 0x140F67F20 (304 bytes, turns a vector by a quaternion). Both sources are in `queue/submitted`.

- **`mov eax, step; imul eax, i` against `mov eax, i; imul eax, step`**: what decides is which variable is older. An index declared at the top of the function (`int k;`, then
  `for (k = 0; ...)`) comes second in every loop below, one declared in its `for` comes first. A step that is chosen (`n ? 12 : 0`) counts as new, because it is a temporary; `unsigned int nStep = 0; if (n) nStep = 12;` is as old as its declaration.
- **`sbb; and 0Ch` with the count beside it in `cmove`**: `unsigned int nTimes = nHere; if (nStride == 0) nTimes = 1;` puts the address computation before the choice, a conditional expression in the constructor's arguments puts it after.
- **Frame slots of 12-byte results in program order**: they are temporaries (`(Vector3*)&Loose()`, with `Loose() {}` so that nothing is zeroed). Named locals are grouped by where they are used.
- **`load a; mulss b` for all three components**: write one operand as a typed view (`tFrom[k]`) and the other as plain arithmetic on the array (`*(const Vector3*)((char*)aValues + nStep * k)`). With two views or two references the operands swap.
- **A result pointer that may alias the input** (`Vector3* Rotate(const Quat*, Vector3* pOut, const Vector3*)`, returning `pOut`) keeps the input's y and z in registers; a result by value reads them from memory again.
  The place in memory of x, y and z is never read in one go here: local copies for y and z, x where it falls.
- **A callee whose registers the caller relies on must be in the unit, and equal**: the loop index of 0x140F60C70 lives in r9 over the call of 0x140F67F20.
- **When only registers differ in a function without branches, search over the order of the statements and over references to locals together, with a population.** Single steps (`fastwalk`) stopped at 29 of 69 lines;
  keeping the best 25 sources of each round, changing one to three things at a time and starting again when nothing improves, went to 0 in about 7,000 compiles (three minutes). Statements like `float x = a * b;`
  one to a line, with their dependencies, are all it needs. The result is then cut back by hand: about half of the references were not needed.

## Views of two components, a dead home slot, and zeros that stay immediates (2r-l33k, 2026-12-31, second part)

- **"The first object that has both components"** (0x140801D40, 0x140801220, 0x140801380, 0x1408010C0): `view.begin() != view.end() ? view.get<First>(*view.begin()).pObject : null` on
  EnTT 3.6. `begin()` is only declared (its own function); `end()` is given again as a `__forceinline` specialization with the library's body and the
  library's `unchecked()` as a lambda in it (labelled non-original). A forceinline helper takes `const View&` and `const View::iterator&`, and copies the view (`const View tSame = tView;`):
  that keeps the returned iterator pointer and the pools in registers over the second `begin()`. Pass `tView.begin()` as the argument itself, not a named local.
- **`mov [rsp+8], rcx` for a parameter that no caller sets**: the parameter is an 8-byte struct by value with an array in it (`std::array<void*, 1>`), copied once and not used.
  The compiler then places an 8-byte local (here the array of the other pools) in that home slot by itself.
- **Zeros as immediates (`mov qword [m], 0` twice, `xor eax, eax`, `xor ecx, ecx`) where ours puts one zero into r10 or rdx before the branch**: a null that lives across a call stops
  the sharing. `Object* pResult = nullptr;` before the calls, set through a reference by the inlined helper, was all it took.
- **Two temporaries in one stack slot, or in two**: `if (a != view.end()) p = get(*view.begin());` lets the two iterators share a slot;
  `p = a != view.end() ? get(*view.begin()) : p;` is one full expression and keeps them apart (0x1408010C0).
- **`view.each(lambda)`**: a functor struct, `namespace std { __forceinline void apply(Visit&, const tuple<const entt::entity&, Comp&>&) }`, and `template void View::each<Visit>(Visit) const;` with the address (0x140525D10, 0x14083F630).
- **Registry calls inlined as in the original**: explicit `__forceinline` specializations of `registry::emplace<Tag>`, `registry::remove<Tag>` and the pool's `sigh_storage_mixin<...>::remove`
  (the pool's before the registry's, or C2908); `assure<T>` and the sparse set's `emplace` declared with their addresses.
- **A default that is copied into a component as two vectors** needs one constexpr struct (`Box tThird = kEmptyBox;`); two vector constants give the xmm registers in the other order (0x1404EDE50).
- **A `static __declspec(noinline)` copy of a matched callee** lets the caller keep values in r11 and the like; a non-static one does not (0x140589C20).

## Debug-build drafts that were close but stuck (2r-l35k, 2026-12-31)

- **Mark every callee of a stuck draft `__declspec(noalias)` and every global whose address nothing takes `static`, then take the marks away one by one while it stays equal.**
  The link had the bodies and saw what each call changes; a unit compiled alone reloads everything after a call. Of 1,298 drafts under the climb's reach this brought 219 closer by
  more than five instructions and made eleven equal at once (0x14065B8C0 from 37 off, 0x140708920 from 75, 0x14038EDB0 from 90, 0x140088610 from 40). One mark is enough in nearly all of
  them. Label it: noalias "because the link had the body", static "nothing takes this global's address". An `extern T g[]` or a class that is only declared can't be `static`.
- **A load placed before a store through a pointer** (`mov rax,[g]` before `mov [rbx+8],r8d`, the allocator's hook in every growing array) is the same thing: make the global `static` (0x1406F2F60).
- **`call [rax+8]` where ours loads the pointer into r9 first**: the call has to be a virtual one, not a call through a pointer that a cast read from the table.
- **A 16-byte struct built in a `char b_[]` buffer and passed by value** needs `alignas(16)` on the buffer: `movaps`/`movdqa` for our `movups`/`movaps` (0x14013EE60).
- **A known body in the unit isn't always better than an extern declaration**: a draft with a hand-written `volatile` in a callee's body was equal without that body (0x1400C7980, 0x140AC46C0).
- **An unused result or a missing return in the Debug source**: when every caller jumps to the function and ignores rax, it is `void` (0x14038EDB0).

## Calls the link step knew all about, and results with a name (2r-l34k, 2026-12-31, second part)

- **The original leaves with a jump (`add rsp,28h; jmp`), ours with a call and `ret`**, though a local's address went to an earlier call.
  The link step knew that the earlier callee doesn't keep the address. Two ways to say so: put the callee's verified body in the file
  (0x140138670, 0x1401A1E50), or `__declspec(noalias)` on its declaration, labelled non-original (0x14015FBC0). Sometimes it is the last call
  itself that needs it (0x14010E730). Start with it on every callee, then drop each one that changes nothing.
- The same `noalias` lets values stay in registers over a call and gives a local its place back: 0x1410C1AF0. It hurts on the allocator getter,
  whose callers read the pointer before the call and free it after.
- **Give a call's result a name before you pass it on** when `lea` of another argument comes too early or a stack argument is copied twice:
  `const int nBias = Bias(); F(nNow, nBias)` (0x140C34680), `Entry* const& pEnd = End(); Erase(Begin() + n, pEnd)` (0x140274BF0).
- A volatile register that keeps its value over a call to a function of the same program (`r10`, `r11`) needs that callee's body in the file as
  `static __declspec(noinline)`; without `static` the compiler doesn't use what it knows (0x1401F5700).
- **Storm's list end** (`mov ecx,1; test ecx,ecx; cmove`): `int bEnd; if ((static_cast<long long>(n) & 1) || !n) bEnd = 1; else bEnd = 0;
  return bEnd;` and `if (IsEnd()) return nullptr; return next;`. The cast to a signed number and the if/else both matter (0x1401F5160,
  0x1401F48F0, 0x140AAB560).
- **Capping with a branch instead of `cmov`**: `if (nWanted >= nHas) return nHas; return nWanted;` in a helper that takes the unit, with the
  "no unit" and "no stats" tests in two helpers of their own (0x14015FBC0).
- `const T& r = f().g` or a helper that returns by value: a dead stack slot of the size of T comes or goes with it (0x1410C1AF0, 0x1404D5F50).
- `if (p) A(); else B();` and `if (!p || !A()) B();` multiply in another order (0x140F67050 and its three siblings).
- An `unsigned` index keeps a -1 argument from sharing a register with a count-down's -1 (0x140E78F50).
- A result checked through a reference taken by rvalue: `Check(Error&& t, Error* pOut) { Error& tOut = *pOut; tOut = static_cast<Error&&>(t);
  return tOut.Failed(); }` replaced an empty loop (0x1409CE480).
- **Protobuf units that match.py "didn't try" without the dropped arguments** ("the preprocessed unit gives other code"): the unnamed namespace
  around ReadVarint32FromArray gets a name from the file's path. `#define IBLIS_NAMED_VARINT` before coded_stream_ltcg.h settles it
  (0x1412103B0, 0x141331FE0).
- After solving something, port it onto the near misses that look alike, not only onto untried functions: 45 of 184 got much closer at once.

## Published C libraries in the game: ICU and LibTomMath, and operand order that depends on a count (2r-l42k, 2027-01-01)

- **Write the library's published text, not a reading of the listing.** ICU (about versions 52 to 58: ucmndata, utf_impl, uhash, ulist, ustr, uarrsort, locmap, uloc_tag, ucase)
  and LibTomMath 1.1.0 (28-bit digits) came out equal or one step away with their own macros, ternaries and statement order: `uprv_min(x,y)` is `x>y?y:x`, UBool is
  `signed char`, `MP_MASK` keeps its casts, a general helper called with constants (itoa with radix 10 and least width 0) gives the shape the link step made.
  One version matters: 1.1.0's fast_mp_invmod has no "too big" loop at its end, and the tables are indexed with `1 << (winsize - 1)`, an int.
- **Put the bodies of the out-of-line callees in the unit, each with its marker, `noinline`.** That alone settled most of LibTomMath (0x1414457E0, 0x141444F00, 0x14144B790,
  0x141448920, 0x14144C190, 0x14144CE00), because the callers keep values in registers that they know the callee leaves alone.
- **The link step inlines a function in one place and calls it in the next.** Compare the calls in the image with the calls in the source, in order, and give the places that were
  expanded an inline copy of the callee (`mp_copy_inline`): mp_copy inside mp_div's last step, s_mp_sub in Karatsuba, mp_init for `mu` and `res` but not for the table.
- **`[rcx+r10]` against `[r10+rcx]`, or `mov eax,[a]; cmp eax,[b]` against `mov eax,[b]; cmp [a],eax`, in a loop that walks two pointers, depends on how many
  temporaries the compiler has numbered before it**, with a period of 8. So a change in one inlined copy of the loop moves the later ones, never the earlier ones.
  Reading one or both values into locals first (`const mp_digit db = *tmpb;`) adds one or two to the count. Choose the form per inlined copy, from the first copy to the last:
  mp_div has six such places, mp_toom_sqr twenty-two (0x141443490, 0x141446930). Unused locals and the order of declarations don't count.
- **`// iblis: lang:c`** for a C file with many `goto`s: C emits one jump where C++ emits two.
- A table pointer read into a local by an inline helper, in place of the macro that reads it twice (ICU's UTRIE2, 0x1413A9xxx), and a table that the unit defines with its contents let
  the compiler fold element 0.

## Registers that follow from a callee's body, index loops, and axis conversions (2r-l43k, 2027-01-02)

- **A caller that keeps a volatile register over a call needs the callee's body in the unit, and the bodies below that one too**, all
  `static __declspec(noinline)` with their markers (0x140E8FF90, 0x140F22750: the body decides the caller's xmm registers). Taking the callee's address anywhere in
  the unit, also through a cast, loses that knowledge again. `contrib/known.py` puts the bodies in; a sweep of all open drafts with it found 0x140DB1670 equal at once.
- `#pragma float_control(precise, off, push)` and `(pop)` around one fast-float callee keep the caller precise (0x140FBE230, 0x14079AE30).
- A leftover `_ReadWriteBarrier` in a copied callee stops the compiler from unrolling loops. Take it out of the copy when the callee stays equal without it.
- **An index loop over an array member brings the stack check back and keeps source order**: `for (int i = 0; i < 3; ++i) v.a[i] = F(src[i]);` against three
  statements (0x140F22320, 0x140F22680). A class with `float a[4]` built from `v[0], v[1], v[2], w` through `operator[]` gives int copies and the check (0x140ED86E0).
- Axis tables: a nested array class whose `operator[]` returns a const reference gives `lea r9,[base+table]` for a row (0x140E84610); arrays of the places and signs,
  made first (`abs(n)`, `n < 0 ? -1 : 1`), come before the loads (0x140E84A40). Places made by one loop and lowered by 1 in a second loop give `dec` after all three `abs`.
- `float w = q[3] * f` with the value loaded first and multiplied by a register: take both numbers through a small class or an inline function with by-value
  parameters. Plain `q[3] * f` folds the load into `mulss` (seen on 0x140E84BD0, still open).
- A range copied with small inline members `Has()` and `Set()` keeps the object's register (0x140FEDBD0).
- An alternative that is tail-called goes first, and the rest into a `__forceinline` helper that returns early: `xor r10b,r10b; jmp` (0x140FD2E30).
- Read a reference count plainly where the original loads it once: an acquiring or `volatile` read puts reloads on both paths (0x1407D6A60, 0x1404DE9D0).
- A value picked by an inline function that returns on each path, and then `n &= mask` as its own statement, moves a later scratch register (0x1404DE9D0).
- One qword constant store may be two ints, `{1, 0}`: the extra zero decides which register holds zero (0x140F8F380).
- A time class with `Count()` and a three-way `Compare(a, b) <= 0` puts the first time in rcx (0x141075FA0).
- Two output references that can't overlap: see the rule on `__restrict` (0x140FF5420). Reading through a reference to the pointer argument reloads it (0x140FB13C0).
- An index passed as a one-member struct by value gives `mov r8d,r8d` (0x141048020). A 16-byte zero local set by an inlined `memset` takes alignment nops away
  (0x140FBE230). `v = p[0]; for (i = 1; i < 3; ++i) v *= p[i];` gives the order of a product (0x140E8FF90). A 4x4 matrix copied two rows per round: 0x140D861B0.
- A struct copied and not used stays in the code when it is reached through a pointer (0x140C93F10).

## Dialogs, packets in byte arrays, and globals the link keeps in a register (2r-l33k, 2027-01-02)

- **Two inlined copies of a helper whose temporaries must share one stack place** (and then merge their tails): keep the small getters `inline`
  or `__forceinline`, and assign the *global* in every branch (`if (a) g = Open(..); else if (b) g = Open(..); else g = OpenAt(320, 100, ..);`),
  then read it back into the local (`Request* const pDialog = g;`). With a local assigned in the branches the two temporaries got two places
  (0x14015EB10, 0x14015EE90; 0x14014D790 matched on the first try with it).
- **A stack object that sits above a larger one, next to the cookie**: it is a real byte buffer. The client's packets are built in `unsigned char aPacket[17]`
  with `*reinterpret_cast<int*>(&aPacket[1]) = ..`, not in a packed struct; only an array is put behind the other locals by /GS (0x140145820).
- **A global's load above a store through a pointer, or a local "reloaded" from a global instead of from the stack**: the link kept the global in a
  register. `static T g_X;   // 0x..` with a one-line non-static setter (marked non-original) gives the first (0x1401486E0). The second also needs the callee in
  between not to touch it: `extern "C" __declspec(noalias) void* memcpy(..)`, and the global read by its name at every use, with no local.
- `cond ? p->nId : 0xFFFFFFFFu` as unsigned int keeps the constant next to its use; `: -1` as int was hoisted and shared with strlen's -1.
- **A call's result pointer that is ignored, with a `lea` of the temporary used afterwards**: the callee is a constructor (`Rect(float)`, 0x1405E65F0), wrapped in
  a `__forceinline` function that returns the object.
- An index instead of a pointer: `const int n = p->nLines++;` and then `p->aLines[n].x = ..` for every member gives `lea r,[n+n*8]` and base+index stores; a
  reference to the element gives one pointer.
- Two functions folded to one address (`lea r9` and `lea r8` of the same address, not a copy): declare the address under two names.
- An object whose zeroed part comes from default member initialisers (`bool b0 = false;`) and not from `= {}` on the member: 9 bytes cleared in one piece (0x1408984F0).
- `n &= nBucketCount - 1;` as its own statement lets the tool take out the dropped argument of 0x140077380.
- A render pass: `nStore = nStore != 2 ? 1 : 3;` through an `unsigned char&` helper puts the compare after the pointer store (0x1409363D0, 0x140935DD0).
