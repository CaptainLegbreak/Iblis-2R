# Levers from the particle samplers (lane 14, 2026-12-22)

Seen on 41 functions in 0x14101E000-0x14102A200; all matched but 0x141028590 and 0x141028730.

- **Every register after some point is shifted by one, with the loop pointers in another order:** put one loop pointer in a one-member struct
  (`template <class T> struct Walk { T v; }; Walk<const int*> pId = {p->pValues};`). Try it on each local in turn, 2 to the n variants; a wrong
  one costs nothing. It took 0x141029850 from 39 differing lines to 4 and solved nine functions.
- **A plain `int` parameter or local that only travels:** try `struct Id { int nValue; }` first. It solved 0x14101E3F0 (8 functions) after 1,300
  tries with `int`.
- **Copies of all pointer parameters at entry that the original lacks, in a function with a stack cookie:** the compiler copies a pointer
  parameter when it is read after an array is set up. Put the verified body of the constructor or function that receives the parameters in the
  unit (`static __declspec(noinline)`, with its marker), and the copy goes for parameters that are only passed on. For one that is read, read it
  through a by-reference lambda: `[&] { return pIds; }()->pValues`.
- **`mov dword [m],0` against `xor r13d,r13d` before the loop, or xmm1 against xmm0:** the callee's verified body in the unit. Also check the
  field's type: a float 0 stays an immediate, an int 0 is kept in a register.
- **Dead stores to a local struct before a loop:** the struct is one object with the part whose address goes to the call.
- **Two calls to one address that ours merges:** if the paths save different registers, declare the callee twice with two parameter types (two
  folded template instances). If only a `mov rcx,rbx` is jumped over, write the checks as an inline `bool Find(..., Id* pOut)` with if/else.

## Found Dec 22, afternoon

- **Only a jump goes to another place** (scorers that ignore jump targets call these solved): move the statement after an `if` into its
  body (`if (p) { Free(p); p = nullptr; }`), or out of it; repeat a `return` inside the block; `if (!a) return x;` in place of
  `if (a) ... return x;`; an early-return getter where two getters are chained; for shared loop exits, give each exit its own
  `++p; goto Next;`.
- **Base and index swapped in an address** (`[rcx+rax]` for `[rax+rcx]`): the order follows the age of the variables. Give one side a fresh
  local (`nCopy = a < b ? a : b;` instead of changing `b`), or index through a small view (`struct View { T* p; T& operator[](unsigned long long) const; }`
  reached by a const reference). Handle lookups also want the handle as one `unsigned long long`.
- **Two registers swapped:** a fresh copy of the parameter or local from some statement on (`Unit* pUnit = u;`), or the one-member struct.
- **`x = f(); x -= y;`** and `x = f() - y;` allocate differently.
- **`lea rdi,[rax+0xB0]` kept apart from the first load:** `T* const& pThis = this;` in the inlined member, and use `pThis->`.
- **`movd xmm0,eax; cvtdq2ps xmm0,xmm0`** is a plain `static_cast<float>(n)`. The intrinsic form needs a second register.
- A volatile that kept a store late may be unnecessary once the store sits after the `if`.
- Tools: `/mnt/project-files/d2r/lane14/tools/` has sweep3.py (these edits over many near misses), bz (the same, several steps deep) and pz (strict compare
  of a list of variants).

## Found Dec 22, evening

- **Const reference to a local or parameter** (`T const& r = x;`, then use `r` from there on): the most productive edit of the third search, 11 of its hits. Often on a helper's pointer parameter right before a loop or an assert.
- A volatile read added earlier to force a load can often go once such a reference is there (1404146C0).
- Two stack temporaries in swapped slots: put both locals in one struct (14104E780).
- A struct-wrapped parameter of the target itself is not needed: take the plain type and wrap a local copy, or take the reference on another local (14032D450, 1403B2AB0).
- A constructor that writes its table pointer after its members (member first, then `pVtbl = ...` in the body) moves the store (group 4).
- **The class's operator new with a null check of its own** (`void* p = Alloc(...); if (!p) return nullptr; return p;`): where `new T(temporaries)` returns null, the compiler then skips the first temporary's flag test. Solved all 20 two-callable network calls (group 4). A by-value constructor parameter or an outer `if (p)` drops both flag tests instead.
- Two adjacent pointers cleared with `movdqu xmm`: plain `p1 = nullptr; p2 = nullptr;`; `memset` over both gives `movups`.
- `aHasBits[0] = 0` against `memset(aHasBits, 0, sizeof(aHasBits))` decides whether a generated message's has-bits get their own zeroed register.
- `std::vector` reallocation inlined: a const reference to the new size right after it is computed (`const U64& nSize = nNewSize;`) and one to the new element (`Element* const pAt = pNew + nOff; Element* const& pNewRecord = pAt;`) settled the registers (1406FD390).
- Arguments that a caller passes on the stack and the function only forwards: a one-pointer struct by value (`Handle { const void* pObject; }`) keeps them in their caller slots; a plain pointer is loaded and spilled at entry (1413147B0 family).
- A big constructor inlined into its caller: one nested constructor too many changes the caller's registers. Give a zeroed vector member no constructor of its own (`void* p = nullptr; U64 n = 0; U64 nMax = 0;` in the owner). To see whether this is it, delete one member at a time and watch the prologue (1405F7240).
- Two constants copied together (`movaps` both, `movups` both): a file-level `static const Bounds kEmpty` with two `__m128` members, copied into the field. `_mm_setr_ps` stores hoist the loads to the top instead.
- **Reference counts as plain `long`, not `long volatile`** (cast at the Interlocked call if needed): volatile stores of the initial 1, 1 pin the stores around them and change registers (141311B90: 15.35 to 2.3).

## Added 22:15 UTC, Dec 22
- **`this` and a reference parameter swapped in two registers (r14/r15):** bind `this` to a const reference near its last use, `Owner* const& pSelf = this;`, and use pSelf from there on (0x141107400).
- **Placement and class `operator new` with a named result and null check** (`void* pNew = ...; if (!pNew) return nullptr; return pNew;`) also solves a protobuf_AddDesc of 3,789 bytes (0x14119BDC0) and an EnTT invoke (0x1408310B0), where a store sat one place off.
- **Protobuf child messages in requests:** read the verified constructor of the class (grep the vtable in queue/matched). Usual order: read the empty string, `nCachedSize = 0`, `memset(has_bits, 0, sizeof)`, then the string pointer.
- **default_instance_ of a generated class:** declare it as a file-level `static` pointer, not a class static, or the inlined destructor schedules differently (0x141114AD0).
- **Vector growth and EnTT storage (Dec 22, 22:40 UTC):** write them on the real std::vector and EnTT headers (`lane14/vector-growth/rl.py`, `rl2.py`): nearly every one is equal at the first compile.
  Component is an aggregate: EnTT pushes a temporary. Has a constructor: `emplace_back(args...)`, zero is written through eax. Default member values: element loops, not memmove.
- **A register that survives a call to a small function** (r9, r10 or rcx live across it): put that function's body in the unit as `static __declspec(noinline)`; the compiler then knows which registers it leaves alone (0x1408C11A0 with 0x1408BFA60).

## Growing arrays and in-place arrays (2026-12-23)
- The capacity word of an in-place array is a bit field: `unsigned long long nCapacity : 63; unsigned long long bInPlace : 1;`. That decides whether the memset before it keeps those 8 bytes.
- A value-initialised record (`E()`): leave fields the image doesn't store after the memset without an initialiser.
- Copy of an in-place array: keep the destination in a local (`T* pTo = pData; if (n > N) { pTo = Allocate; pData = pTo; ... }`), copy in an inline function `Copy(first, last, to)` with ++ on both.
- Address operand order of `pLast` (`lea rbp,[ptr+size]` or `[size+ptr]`): `pLast = pFirst + nSize` gives [size+ptr]; `pLast = other.pData + other.nSize` after pFirst gives [ptr+size];
  if neither fits, go through `const Array* const& pOther = &tOther;`.
- Freeing in a destructor: `void* pMemory = pData; Allocator()->Free(pMemory);` loads the pointer before the call.
- `void Release()` as a member of the count object lets the pointer stay in rcx for the virtual call.
- A pointer with a freeing function (function first, pointer second) is `std::unique_ptr<void, void (*)(void*)>` with a user-written move constructor on the record.
- `push_back(const T&)` in C++17 where the image returns nothing; `emplace_back` where it returns the element.
- If r9, r10, rcx or rdx live across a call, the callee's body has to be in the unit (`static __declspec(noinline)`, with its address marker).
- Write order of a record's constructor: MSVC moves a read-modify-write (a bit field cleared) to the front of its group of stores. A new group starts where one inner struct's constructor ends
  and another's begins, so an `and` in the middle of the stores means the record is made of inner structs (140836950: head struct, a bool on its own, then a struct with two ints and the bits).
- EnTT library functions (create, sparse_set::emplace, vector::resize) match from the header with the game allocator as `std::allocator<T>`; `resize` needs `template __forceinline` instantiations of `_Resize`, `_Resize_reallocate`, `_Change_array`.
- `lea [old + half]` instead of `[half + old]` in the growth: write `_Calculate_growth` out with `const size_t& nOld = ...` (14053CC70).

## A solved helper's body beside the function that calls it (Dec 23)
If the unit holds the body of a callee as `static __declspec(noinline)` with its `// 0x...` marker, the compiler knows which registers the callee leaves alone and keeps values in volatile registers across the call, as the linker did for the retail build. Without the body it saves them. Signs of it in the original: a value stays in rcx/rdx/r8-r11 across a call, or a function has fewer pushes than ours.
- It has to be a static free function. A non-static noinline member or constructor did not work; forward the member to a static free function.
- Take the body from the callee's own matched source, so it compares equal too. Every helper it calls in turn can be only declared.
- It works together with the small edits (const reference, copied local), so run those again from the source with the body in it.
- search/bodyin2.py OUT.jsonl NPROC [VA...] tries every matched callee's body alone and all together on the near misses; bodyin4.py does it for members and constructors; SRC=dir takes the sources from a folder (bodyin3, bodyin5). bihits.py OUT.jsonl lists the solved ones and marks the ones that need reading.

## Published library code with real std types (Dec 23; 0x141537630, 0x1415321B0 of JsonCpp 0.5.0)
- Start from the published source with <string>, <vector>, <map>, <ostream> and `// iblis: eh:sc`. Keep a std helper out of line by declaring its explicit specialisation with the address: `template <> string& string::assign(const char*, size_t);   // 0x...`, `vector<string>::_Reallocate_exactly`, `push_back`, `_Xlength`, `_Deallocate<16, 0>(void*, size_t) noexcept`.
- One extra `nop` after a call at the end of a destructor: the callee is thought to throw. Declare it `noexcept`.
- Code equal but `$ip2state$` differs: decode both tables (search/ip2.py). The first entry is the first call that may throw, so a call before it has to be `noexcept`; a state that starts late means the same for the calls in between.
- std::_Destroy_range as a `__forceinline` specialisation that calls the recorded two-argument helper drops the allocator argument.
- `out << str` where the size is read before the text: write operator<< with `const size_t n = s.size();` first. string::_Eos with the size written after the pointer is found.
- Two overloads of one member with different addresses confuse the marker check: forward one through a derived struct with a name of its own. The free operators << can't carry a marker: call a named function instead.
- **A function-local static whose block retail keeps in place (guard written out, allowed 04:52 UTC Dec 23 only where the plain `static` isn't equal, and labelled):**
  `if (g > _Init_thread_epoch) { _Init_thread_header(&g); if (g == -1) { new (&obj) T(...); atexit(dtor); crt::_Init_thread_footer(&g); } }` with
  `extern "C" __declspec(thread) int _Init_thread_epoch;`. Declare the footer in a namespace and keep the header's plain name: only when both have their
  plain names does the compiler move the block to the end, and match.py's two-guard pass needs the header's plain name.
- **Tables filled at run time:** type the extern table at 16-byte alignment (`typedef __declspec(align(16)) T AlignedT; extern AlignedT g[];`), or the
  compiler merges stores across two rows. Fill rows field by field, and the closing row with placement new of `{ nullptr, 0, 0, nullptr, {} }`. (25 property tables)
