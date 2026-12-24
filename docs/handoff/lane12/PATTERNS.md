# Lane 12: source forms that worked, by subject


## 1. The allocator pointer with internal linkage (21 functions in one family, 3 older near misses)

LTCG knew that nobody takes the address of the current-allocator pointer (g_pAllocator, 0x141E3F510), so its load can move above stores
through other pointers. `D2R/Allocator.h` declares it `extern`, which our compiler must assume can alias.

- **Spot it:** the unit inlines GetAllocator() (`mov rcx,[141E3F510]; test rcx,rcx; jne`) and the only difference is where that load sits: the
  original loads it before stores into a result or a member, ours after them. match.py often shows it as "X is marked ... but the
  original uses <nonsense address>" at the first `lea` after the call.
- **Fix:** copy D2R/Allocator.h into the unit with `static IAllocator* g_pAllocator;   // 0x0000000141E3F510` in place of the extern, a
  `// non-original:` comment, and `// iblis: differs the compiler declares it this way itself` under `_purecall`.
- **Example:** 0x140518AE0 (EnTT meta `internal::invoke` whose result is copied to the heap). `geninv.py VA...` writes such units: it reads the
  result's size, its copy and every address from the disassembly.
- **Sweep:** `sweepA.py` made this one change to the best source of all 172 released functions that use the allocator: 0x1409AF530, 0x1414853E0
  and 0x140CE09B0 became EQUAL. Worth trying on any other global the link knew was private.
- A struct member copied with `movsd` and then a dword (12 bytes) is one `float[3]` member, not three fields; it also decides ecx or eax
  for the copies after it.

## 2. EnTT single-component views, from the published header (15 functions)

`basic_view<Entity, exclude_t<>, T>::each(functor)` compiles to the original from Source/Include/entt as it stands.

- **Spot it:** about 350 bytes; one call to an `assure` function (EnTT pool getter), two 32-byte iterator pairs built with movaps/movups,
  `psrldq xmm0,8`, then a loop counting down with `mov edx,[rax+rbx*4-4]` and one call.
- **Write it:** the functor as a struct whose `operator()(entt::entity, T&) const` carries the marker, and the pool getter returning
  `entt::storage_traits<entt::entity, T>::storage_type*`. sizeof(T) is the step (`add r8,-0x70`).
- **Example:** 0x1405133A0; with three captures 0x1405B9430, with a flag 0x1405B95A0. `geneach.py VA...` writes all three forms.
- **Still open:** 0x140519ED0, 0x140683A30, 0x140828C30, 0x140891520, where std::apply's helper stayed out of line and takes the tuple.

## 3. Shared blocker: EnTT `assure` with the type index inlined (0x1404CDC70 and ten copies)

0x1404CDC70, 0x14051D2E0, 0x14051E550, 0x1405219A0, 0x140522F10, 0x140536710, 0x1405373A0, 0x140537C10, 0x140538690, 0x140849E60 (the queue
counts 11 with this code). `genassure.py VA...` writes them from the verified 0x1404C7860 (C++17 decides the Allocate call).

- tools/pgo.py doesn't move the second guard's initialiser, because a `mov` sits between its `cmp` and `jg`: pgo-guard-mov.patch, with lane 15.
- With that, 13 bytes are left, one swap: the original keeps `this` in rsi and the pool data in rdi, ours the reverse.

## Tools here

- `od.py VA`: our code and the original side by side, only the differences. `sd.py VA1 VA2`: two functions of the image.
- `m.sh VA...`: scratch matches, four at a time. `var.py`: tries a list of (old, new) edits on one candidate.
- `mkidx.py` and `nn.py`: finds the nearest solved and unsolved functions by instruction shape (about 15 seconds for the whole image).

They use /root and the repo at /home/claude/iblis-2r; adjust the paths and the chat id.

## Callback setters and Battle.net RPC stubs (50 functions, Dec 22 08:30 UTC)

- **Storage owner.** The `Payload_1412F4B00` constructor that builds a function object on the heap needs a small owner object
  (`Storage`, released after construction) and real classes with real vtables, for every callable in the function. Without it `this` and the
  new pointer swap rsi and rdi. Example: 0x141325B70 (22 copies). `rpc/gencb2.py` writes them.
- **RPC stub.** GetConnection, GetResponses, IsReady, then token, header, Send. Example: 0x141186170, `rpc/genrpc.py` writes both forms.
  `Compare`: use `nSize` members directly, no named locals (a named local adds 8 bytes of frame); when the string is a
  parameter, the left side goes through a two-field `StringView` by const reference and the right side stays a `const String&`.
- **Still open, same start and end:** group 4 of lane 14's list (0x1411AB4F0 ... 0x141197320): the handler there holds two callables and the
  result carries an empty response message. `rpc/1411AAA80.cpp` is the closest solved source.
- 0x141325200 is the same code as 0x141325B70 and is still claimed by the stopped chat 2r-5d28.

## From the published libraries (Dec 22)
- Declare memset by its own name, not by address: small clears are inlined only for the intrinsic, and a clear shrinks when the next line stores its first field.
- Define small constant tables in the file (`static const`), not `extern`: it changes store order and gives aligned loads.
- Functions with a jump table score badly in a plain instruction compare (the table is read as code). Run match.py on them.
- Pass nullptr or 0 for an argument the callee ignores, then ask for the table entry.
- `// iblis: eh:sc` when the unwind data names __CxxFrameHandler4. Without it the result-is-built flag of a returned object is missing.
- std::string and std::map: `#include` the real one and declare the shared pieces as specializations with markers (`template<> std::string& std::string::assign(const char*, size_t);   // 0x0000000140752A90`, append 0x140B47040, insert 0x1413B42F0, reserve 0x1414A4650, push_back 0x140753900, std::_Deallocate<16, 0> 0x140752EC0). For std::map, give it an allocator whose allocate goes straight to GetAllocator()->Allocate(n, 16).
- A reference or address-taken local that the game keeps in a register across a call: copy it to a local first (link-time code knew the callee doesn't change it).
- A product by 8 or 16 in a pointer: try the factor at the use (`data + w2*y2*8 + x2`) instead of in the variable.
- A small struct copied per loop pass: give it a copy constructor that assigns member by member (last member first if the original loads it first). A plain copy goes through the stack.
- Iterator pair and back inserter (0x140BFFFA0): pass the output iterator itself as the by-value argument, not the vector pointer; the registers then line up.
- Shared pointers released in a loop: clear the object pointer in the caller, release the count in the inlined member (0x14092FE80); otherwise the load moves above the store.
- A value the original loads before a branch, where ours loads it inside the branch: copy it into a local struct holding a one-element array (`struct { Key a[1]; } t; t.a[0] = ref;`). The load then stays where it is written, with no volatile. (0x1412FCC50)
- Small vectors: a two- or three-component value worked out with a loop over `a[i]` (min, compare, subtract) leaves two signs in the code: the parts are stored to the stack and read back as one 8-byte value, and a `nop` pads a block that is no loop any more (the unrolled loop's head). Write the loop. (0x141055750)
- `// iblis: std:c++17` can change which register an inlined allocation uses; try it when only that differs. (0x1412B27C0)
- "Unit is dead" test: the null check belongs inside it (`!pUnit || flags & 0x10000` returns true) and the assert in the getter called next; that gives the original's block order. (0x140418C00)

## Argument slots, checks and stores (Dec 22, evening)
- **Free an argument's home slot:** copy the parameter into a local first (`T x = x_p;`) and use the copy. The slot is then reused for a saved register or a temporary, and an extra 8 or 16 bytes of frame goes away. `param-copies/pc.py` tries every subset over old drafts. For a parameter that is never used, a named copy is refused (warning C4189, unused variable): see "waits-ruling" drafts in wip.
- **A type check made twice** (`cmp type,1` again after `data == null`): the getter tests the pointer it is given, though the caller already did: `Data* Get(Unit* u) { if (u && u->type == 1) return u->data; return nullptr; }` then `Data* p = Get(u); return p && (p->flags & n);` (0x14035F7D0).
- **lea/cmove into a new register** where ours has dec and a jump: keep the bool result in a local, set the new value first and undo it (`n = i - 1; if (!b) n = i;`), and read the bool through a reference (0x140749860, EASTL adjust_heap).
- **/GS order:** a local whose struct holds an array sits higher, next to the cookie. Give a type an array member or not to steer the order (0x14108E3B0).
- `n &= nCount - 1;` then two uses of `[n]` gives `and rax,rcx` and `[rcx+rax*8]`; the mask written twice gives the other order.
- `nResult = (a == 7) || (a == 1);` puts the found block in line; `if (...) nResult = 1;` moves it away (0x141322DD0).
- `*p` of an out pointer in a local (`char* q = *ppData; *q++ = 0; *ppData = q;`) fixes rcx/rdx swaps (0x1413247A0).
- malloc declared as its own header does (`<stdlib.h>`) lets loads move over stores.
- A separate move constructor and copy constructor store the vtable at different points (0x14108E3B0).
- A solved callee in the unit as `static __declspec(noinline)` tells the compiler which registers it leaves alone (0x1412A2C50; also contrib/callees.py).
- `contrib/permute/walk.py` on a draft that is structurally right (score under about 40) often finishes it in seconds: `SRC=file SECS=90 JOBS=4 walk.py VA OUT.jsonl`.

## Dec 23

- **Holder in a local before the assignment** (`Holder* pHolder = tHolder.pObject; pHolder->tService = MakeShared<...>();`) made a service creator equal (0x14128A9E0). scripts/bodyv.py writes about 1,100 forms of that body.
- **EASTL heap sort:** `for (; pLast - pFirst > 1; ) { --pLast; tValue = *pLast; *pLast = *pFirst; adjust_heap(...) }` and adjust_heap with top, size and position as three parameters settles r8/r9 (0x140AFA9E0). scripts/heap_forms.py writes 288 forms.
- **A size subtracted twice** (`mov r14,rbp; sub r14,rdi; add r14,16; ... sub rbp,rdi`): the count of 1 as a constant the compiler learns late, `size_t k_ = 1; size_t& k = k_; ... + sizeof(T) * k` (0x1404810C0).
- **Widget casts:** `bool IsA(Widget*, Type*)` with its own loop, then `return p && IsA(p, T()) ? p : nullptr;` instead of the loop inside the cast rotates the saved registers into place (0x1401A8410). Pass a one-member parameter class by reading the field through it, not by building one.
- **Hash map operator[]:** key as signed int needs all three xor-shifts of the finalizer; keep the bucket count in a local after `++nSize` (0x1407D18D0, 0x14009C860).
- **By-value struct argument** of 8 bytes: give the class a constructor and it is read from its home slot (0x140B3C160).
- **A local whose destructor's last vtable store must stay:** placement new in an aligned buffer and an explicit destructor call (0x1412A1560).
- **EnTT view each:** a functor that takes the pair by value puts `lea rdx,[pack]` first (0x140683A30, 0x140828C30); the order of default member values in a nested constructor settles the store order (0x14051ACF0).
- **Early returns** instead of an else-if chain put the shared tail at the first branch (0x141064820).
- scripts/dv.py scores variants of a function that is longer than functions.json says.

## Dec 23, second part

- **A flag and the text after it as one nested struct** with its own Init (`bool b; Text t;`) keeps the flag's store between the stores of the text; written
  one after the other in the outer constructor they come out swapped (0x140CB5290).
- **Two locals, count first, for the last arguments of a call:** `int n = p->n; T* pResult = ppResult;` before a call that also takes a string by value
  settled rbx and rsi (0x1412A0810).
- **A 64-bit local for a 32-bit count** (`const unsigned long long nSlots = p->nSlots;`) and the wanted type id in a local before the search loop moved the loads up (0x140FFF6F0).
- **`x ? 2 : 1`** from a bool is `setne al; inc al`.
- **A copy from a cast that may be null** (`pPanel->tName = pText->tText;`): the null check is missing in the original too; the operator's self check stays.
