# Levers found on PopcornFX readers (lane 16)

- A member array walked in a loop whose data pointer is read again on every pass while the count is not: take the array by pointer or reference
  first (`ItemSpan* pSpan = &pThis->tItems;`) and index through it (0x140EE3940).
- `mov eax,[m]; test eax,eax` where ours compares memory: a volatile field. Check that something exchanges it (0x140EE45E0 xchg on +0x88).
- movdqu then pcmpeqb with memory: `_mm_load_si128` for both operands, the second pointer passed first to the inline compare (0x1407E5650).

- **An empty 8-byte place at the bottom of the frame, or an unused first home slot, in code that releases a counted object:** the count is a
  `std::atomic<int>` and the release is its post-decrement, `(*(std::atomic<int>*)&nRefs)-- == 1` (`// iblis: std:c++17`, `#include <atomic>`).
  fetch_sub, fetch_add, pre-decrement and `_InterlockedExchangeAdd` don't leave it. Solved 0x140F6C600, 0x140F68DD0, 0x140F68F20 (2026-12-22 18:20 UTC).

## Shared text (0x1407E4900 family): the form that gives the image's null tests and reloads (21:55 UTC Dec 22)
Natural source, no volatile reads: AddRef()/Release() are members of the counted class (std::atomic post-decrement; Release destroys `this`), the
reference holder is `~Ref() { S* q = p; if (q) q->Release(); }`, and the readers are
`const char* Data() const { const char* sz = aText; if (nLength >= 0) return sz; return *(const char* const*)sz; }` (early return, not `if (<0) sz = ..`)
and `return p ? p->Data() : nullptr;`. That alone gives the reload after `lock inc`, and the second `test p` that the compiler otherwise threads away.
Callees that get the object's address are `__declspec(noalias)` (0x1407E4FE0, 0x1407E4C80). Source: lane16/binding/path_ok.cpp (0x140806BE0, equal).
Further (22:40 UTC Dec 22):
- The holder must be a class of its own inside the text (Text { Ref tRef }), with `tRef->Data()`; one flat class gives `cmp [mem],0` instead of `test reg`.
- Copied-in static callee that gets the address of a local: `const_cast<T&>(t).p = t.p;` for each parameter (no code, callee still equal) makes the caller read the
  local again after the call. The barrier doesn't do that. WAITING for the coordinator's ruling (0x140801110, 0x140801330, 0x140800D60).
- Placement new with the null test: a placement operator of your own (`inline void* operator new(unsigned long long, void* p, Place) noexcept`); <new>'s has none.
- `mov ecx,[0x10]` on a null path: `const S* p = ref.p; n = p ? p->nLength & M : 0; return p->Data()[n - 1]`.
- Vtable whose slot 0 is a verified deleting destructor: declare slot 0 as `virtual void* Destruct(unsigned int nFlags); // 0x0000000140802220`, base class `__declspec(novtable)`.
- **Stores that must stay in front of (or behind) others although nothing depends on them: a label.** `if (nCount < nCapacity) goto Store; if (!Grow(nCount + 1)) return false; Store: ...`
  keeps a block boundary that the scheduler can't move stores over; the same code with if/&&/switch/do is merged into one block. Solved 0x140857E10 (Dec 22 23:30 UTC).
- Local held in a `union Held { Text t; long long n; ... }`: the compiler doesn't keep its value over calls.
- Function that returns by pointer and isn't noalias: its temporary is released without a reload.
- One-member struct index (`struct Index { int nValue; }`, `*(const Index*)&g_0000000141D38140`) gives the index a register of its own.
- **A repeated `test rax,rax` after a call that was tested already** (`mov rax,r12; jmp X ... X: test rax,rax`): the result goes through an int that also has the "no need" value:
  `int nOk = 1; if (nOld >= nCapacity) nOk = Grow(nOld + 1); if (nOk) goto Store; return false; Store: ...`, with bool Grow/SetCapacity ending in `return pNew != nullptr;`.
  A bool in place of the int is threaded away. Solved 0x140859D20 and its family (source: lane16/binding/859D20_ok.cpp, generator bind.py).
- **Functions that link script functions one after the other (0x141083170 kind):** `binding/gen_link.py VA` writes the whole source from the image (up to 16 KB equal at once). The result
  registers sil/r14b depend on how the first two results are named: four forms (`true`, `first`, `base`, `second`), try each.
- **`lea` of the same function address again although a callee-saved register is free:** folded template instances. Give each its own overload of the name with `// iblis: differs ...` (binding/ovl.py).
- **Stack places of equal-weight objects that are cyclically off by one (first object last):** the number of stack objects is wrong. In the script-link functions the truth is the
  `std::atomic` post-decrement (its 8-byte temporary sits at [rsp+20]) and a bare Binding (no wrapper struct in front): 0x140FD7070.
- **Two hoisted addresses with swapped caller-saved registers (rcx/rdx/r8, r9/r10):** the address that gets the first register has a second use later that is loaded again with `lea`. Use one name for both
  uses (no overload). An own overload is right only where the register is still alive and yet not used. Solved 0x140FBEAB0.
- **One of four branches skips a second test of the same flag, the other three share a tail:** `if (a && b) Set(A); else { if (a) B; else if (b) C; else D; Set(...) }` (0x140FBEAB0).

## 23:59 UTC: shared text length read, then `cmp [text+10h],0` reads it again (not merged)
`mov eax,[rcx+10]; lea rdx,[rcx+20]; and eax,3FFFFFFF; cmp [rcx+10],0; jge; mov rdx,[rdx]; test eax,eax` comes from
`Data()` with its own result variable: `const char* x = nullptr; if (pShared) x = pShared->Data(); return x;` while Length() stays
`return pShared ? pShared->Length() : 0;`, the length taken first (`const unsigned int n = t.Length(); const char* p = t.Data();`),
and the inner Data() `const char* sz = aText; if (!(nLength >= 0)) sz = *(const char* const*)sz; return sz;`.
Example: 0x140FE2730. Loops that count down in a register (`sub r14,1`) come from `for (unsigned int i...)` over a table.

## 00:15 UTC, Dec 23: more on the shared text form (it replaces a volatile read in the target)
- 0x1407EF9F0, 0x1407F7E40, 0x140F3DB20, 0x1407E9270, 0x140F9CFF0 were stuck on a volatile length read. Without it: `n = Length()` as `p ? p->nLength & 0x3FFFFFFF : 0`, then
  `Data()` as `const char* x = nullptr; if (p) { x = p->aNear; if (p->nLength < 0) x = *(const char* const*)x; } return x;` The second null test keeps the two reads apart.
- With an inner variable (`const char* q = p->aNear; ...; x = q;`) the length and the pointer swap registers (0x1407E9270 second loop, 0x140EA60C0).
- `if (HasText(p))` whose read is not merged with the later one: `int n = 0; if (pText && *pText) n = 1; return n != 0;` in an inline function, called with the member itself (0x140F9CFF0).
- A `test rdi,rdi` repeated after a search loop: the search is an inline function that leaves by `break` and returns the node (0x1407EF9F0).
- PURE CALLEES (big one). MSVC works out per file that a function writes nothing, and then keeps loads in registers across its calls. So when the image doesn't
  reload a field after a call, copy the matched callee into the source as `static __declspec(noinline)`. 0x1407E6080 (text == view) is such a callee only when memcmp is
  NOT switched to `#pragma function(memcmp)`; it still equals its address without the pragma. 0x140818040 went from 30 to 12.5 points that way. The hash 0x1407E73C0 too.
- `lea rcx,[rbp*2]; add rcx,rbp` or `lea r14,[rdi*4]; [r14+rbp]` in the image where ours has one lea: only the register is different (rbp/r13 can't be a plain base).
- Emptying a text: `unsigned int n = p->nLength & 0x3FFFFFFF; while ((int)(n - nNew) > 1) { --n; pText[n] = 0; }` gives `cmp ecx,1; jbe` first and `jg` in the loop (0x1407E4D20).
- 0x1407E6080: first `Empty()` through an int (`int n = 0; if (p && *p) n = 1; return n == 0;`), second as `return !p || !*p;`, compared `tText.Empty2() == tView.Empty()`.
- Two class temporaries in a ternary (`Link(t, nWay ? TextView(a) : TextView(b))`) give a cmov on their addresses (0x140FC7670).
- A struct returned by a hidden pointer plus a guard object for the critical section gives the shared exit with the early return copied out (0x14108DFD0).
- An unused argument that is the address of an empty tag still takes a home slot for the tag, so the other locals move by 16 (0x1410D8860).
- HasText once more: `const bool bHas = pText && *pText; if (bHas) nHas = 1;` instead of `if (pText && *pText)` moved the registers right in 0x1407F0B30. Try both.
- Path + loader functions (0x1407F0B30, 1407F1190, 1407F1330, 1410D9490): `Whole : Ref` built in its constructor from `{node, name}`, `// iblis: std:c++17`; see text/lib.py, i1.py to i9.py.
- `Tag{}` (empty struct by value) gives `xor r9d, r9d`; `Tag()` gives a load of a byte that was never written.
- `static_cast` to the derived type kept in a pointer of its own before taking a member gives `lea rdx,[rax+10h]` and a separate function pointer load (0x1410D9490).
- A reference that is read again after `lock xadd` (`mov rbx,[rsp+58h]` a second time): destructor as `if (p && p->Drop()) p->Delete();`. Read once: `if (p) p->Release();`.
- TEXT VIEW with the text read first (0x140F692B0, equal): `pText = Data(p); nLength = Length(p);` where Data is `const char* x; if (p) { x = p->aText; if (p->nLength < 0) x = *(const char* const*)x; } else x = nullptr; return x;`
  (the null in an ELSE, not set before) and Length is `return p ? p->nLength & 0x3FFFFFFF : 0;`. The two reads of the length then stay apart (`cmp [p+10h],0` ... `mov eax,[p+10h]; and`).
- `Last()` as an inline member (`p[n - 1]`) in a do-while over `n != 0` keeps `mov ecx,[n]; mov rax,[p]; dec ecx` at the top and `cmp [n],0` at the bottom.
- `Release()` with a real `std::atomic<int> nRefs` member and `nRefs-- == 1` also leaves the first home slot empty (0x1410D8860).
- LENGTH SCAN OF A LITERAL (sixteen at a time) handed to an append (0x1407E3510, equal): a view with a constructor from `const char*` (`pData(sz) { nLength = StringLength(pData); }`), appended by const reference;
  in the scan `unsigned long long nShift = (unsigned long long)p & 15;` with `>> (int)nShift) << (int)nShift` (gives `mov rdx,p; and edx,0Fh; mov ecx,edx`), and the result
  `(int)((unsigned long long)pBlock - (unsigned int)(unsigned long long)p) + nIndex` (block 64 bits, text 32) gives the r8/r9/r10 allocation of the later literals. A view type with a constructor also comes back by pointer without a copy.
- PATH functions (0x140800250, equal): take the helper classes of queue/matched/140800D60 (Ref/Text/Tidy/AsFolder) whole, add a move constructor to Ref; `Text tReal = ...; Tidy(tReal); return tReal;`. Right the first time but for 9 bytes.
  A text and its length handed to a call as a pair: `nLength = Len(p); pText = Data(p);` (Data with its null in an else) reads the length first and tests it again.
  Scan's last step `nIndex = !_BitScanForward(&nLast, m) ? 32 : nLast;` gives `mov eax,20h; mov [home],ecx; cmove ecx,eax`.
- A saved register that's never used, and `this` in rdi (0x140F88940, equal): the original inlined its small neighbours. Write each neighbour as its recorded body (`Ref* pText = &pThis->tText; ...`) in a static inline function and call them in turn; the `? :` form of Chars.
  ALWAYS look at the recorded neighbours first and inline their bodies as they are.
- A CALLEE THAT'S RECORDED, COPIED IN AS IT IS (0x1409B5FC0): paste the whole recorded unit of the callee, mark the function `__declspec(noinline)`, and build the target on its classes. The compiler then knows which registers and
  memory the callee leaves alone (a temporary handed over by const reference isn't read again after the call, `this` stays in r13). The result says "data ... (N bytes equal)" for the callee.
  A text made from characters: constructor `p(nullptr) { if (sz && *sz) { Raw t; Take(*F(&t, sz)); } }` with Take = `p = t.p; t.p = nullptr; Set(&t, nullptr);`, and a destructor written out as `if (p && p->nRefs-- == 1) {...}`.
- `static noinline` copy of 0x14061D0E0's recorded body in the unit brings back the TAIL JUMP at the end (0x1407FEB70, equal): the compiler then sees that the local's address isn't kept. Also try with and without `// iblis: std:c++17`: it swaps rbx and rdi.
- git: a `.git/rebase-merge` with only `autostash` in it (a pull that was cut off) silently stops every push of the tools. Move it aside, pull again. work/scan/round_twins_wide3_scan.py has CRLF in the repo: put `<path> -text` in .git/info/attributes.
- ORDER OF `mov [ret],value` AND `mov rax,ret` at the end (0x1407E4430, equal): the target is a WRAPPER, `return Insert(tEntry);`, around a __forceinline member that returns the small struct at two places. One function with a goto or one exit gives them the other way round.
  A value still held after a call (`mov rbp,[key]` used again behind the hash): copy the hash function's recorded unit in as `__declspec(noinline)`, and leave the comparing call extern so its loop reads again.
