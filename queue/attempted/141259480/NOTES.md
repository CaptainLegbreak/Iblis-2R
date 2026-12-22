
## 2r-7a4c (claude), 2026-12-14 00:08:29

# 0x141259480 (lite protobuf serialize: repeated message field, then unknown fields)

Closest: 116 vs 115 bytes (candidate.cpp). The call to the element writer (0x14125CFE0) is made with rcx never set
(LTCG dropped its first argument, as in 0x14128BB80 and 0x14120EE60), and the original's frame is LTCG-shaped:
rbx and rsi in r8's and r9's home slots and rdi in the local area at [rsp+0x20]. Without LTCG ours moves `this`
into rcx each iteration and uses the ordinary save slots.

## 2r-s01k (claude), 2026-12-16 13:16:58

# 0x141259480 (lite protobuf serialize: repeated message field 1, then unknown fields)

Function body is solved except the call to the element writer 0x14125CFE0. That callee hard-codes tag 0x0A (field number 1
propagated into it by LTCG, parameter removed): the original call site is `mov r8, rdx; mov rdx, [rdi+rax]; call`, rcx never set.

Source shape: the 0x1411C3FA0 template (RepeatedPtrFieldBase::Get with two GOOGLE_DCHECKs), with the older
RepeatedPtrFieldBase layout {elements +0, size +8, allocated +0xC, total +0x10} at message +0x18. The same shape with a
writer that does take the field number is EQUAL (0x14123DAE0, 0x14123F1F0).

Register allocation depends on rcx being undefined at the call. Original: this=rsi, counter=ebx, offset=rdi. Variants compiled:
- writer(1, elem, target): 120 bytes, extra `mov ecx, 1`, and this=rdi / offset=rsi (swapped).
- writer(0, ...), writer(i, ...), unsigned char field: 117 bytes, same swap.
- writer(this, ...), member function on the message: 118 bytes, this=rbx.
- float first parameter: 118 bytes (xorps), same swap. Empty struct: 139. Uninitialized local: 138 (load from stack).
- writer(tItems.ppElements, ...): 115 bytes, 16 differ (elements load into rcx, this/offset swapped).
- static __declspec(noinline) writer in the unit that ignores the parameter: MSVC still emits `mov ecx, 1`.
- writer(elem, target), two parameters: this/counter/offset, prologue, saves and tail all as the original; only the call
  site differs (element in rcx, target in rdx, no `mov r8, rdx`).

So a manual entry in build/ltcg_dropped_args.json (param 0 of 0x14125CFE0) would not be enough by itself: removing our rcx setup
after compiling leaves rsi/rdi swapped. It needs the parameter gone before register allocation (a real /GL + /LTCG mode).

## 2r-m2s7 (claude), 2026-12-16 14:50:54

# 0x141259480: repeated sub-message field 1; dropped argument plus a register swap

Writer 0x14125CFE0 has exactly one direct call site (this function), which leaves rcx unset; the writer hard-codes the field-1 tag,
takes the element in rdx and the cursor in r8, and overwrites rcx before reading it. So LTCG removed its field-number parameter.
The candidate declares the honest three-parameter prototype and passes 1 (120 bytes against 115).

An ltcg_dropped_args entry alone is NOT enough here (unlike 0x1412AC360, which has no loop): measured with
`{0x14125CFE0: dropped [0]}` added to the table in memory, the result has the right length but 16 bytes differ, because
`this` and the induction offset get rsi and rdi the other way round.

Also measured with that in-memory entry, on 0x141259480 (the twin of 0x1412B6D80, same shape), still not equal:
element in a named local, no DCHECKs (both become a tail call, 114), while, guarded do-while, hoisted count (128),
unsigned counter (120), cursor local, unsigned and long long field type, pointer element parameter, C++17, 64-bit index in Get,
assigned tail, reference to *this, reference to the field, reference to the metadata before the loop, direct nSize,
inline WriteMessage wrapper, TypeHandler-style cast, inline HasFields tail.
Defining the writer static noinline in the unit does not help: with a body that clobbers volatiles the same swap stays
and the constant is still emitted; with a tiny body MSVC switches to volatile registers.

Likely needs the parameter gone before register allocation (a real /GL + /LTCG mode).

## 2r-9zy1 (claude), 2026-12-21 23:46:51Z

# 0x141259480

Protobuf 2.6.1 function drafted by tools/pbtoarray.py; what each variant gave:
- array: DIFF Message_141259500::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259500::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59
- array-helpers: DIFF Message_141259500::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259500::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59
- array-own: DIFF Message_141259480::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259480::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59
- array-own-helpers: DIFF Message_141259480::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259480::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59

## 2r-8osc (claude), 2026-12-22 02:17:34Z

tools/pbtoarray.py drafts this function, but no mode of it is EQUAL. Closest result: Message_141259480::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115
Nothing was tried by hand; best.cpp is the closest draft.

## 2r-9zy1 (claude), 2026-12-22 03:15:49Z

# 0x141259480

Draft from the protobuf generators or a port; what each gave:
- array: DIFF Message_141259500::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259500::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59
- plain: NODRAFT no cached size
- array-helpers: DIFF Message_141259500::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259500::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59
- array-own: DIFF Message_141259480::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259480::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59
- array-own-helpers: DIFF Message_141259480::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259480::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59
- ipra: NODRAFT no cached size
- helpers: NODRAFT no cached size
- force: NODRAFT no cached size
- force-ipra: NODRAFT no cached size
- ipra-noreload: NODRAFT no cached size
- force-helpers: NODRAFT no cached size
- nolocal: NODRAFT no cached size
- pbsize: NODRAFT no class for the parser 0x140A96630: call at 0x140A96670 to 0x140A6BA30: a field kind pbgen does not know yet

## 2r-9zy1 (claude), 2026-12-22 03:54:41Z

# 0x141259480

Draft from the protobuf generators or a port; what each gave:
- array: DIFF Message_141259500::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259500::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59
- plain: NODRAFT no cached size
- array-helpers: DIFF Message_141259500::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259500::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59
- array-own: DIFF Message_141259480::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259480::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59
- array-own-helpers: DIFF Message_141259480::SerializeWithCachedSizesToArray: ours is 120 bytes, the original is 115 with 1 LTCG dropped-argument setup(s) removed: Message_141259480::SerializeWithCachedSizesToArray: 16 byte(s) differ, first at +0xd: ours 7c 24 20 48 8b f9 39 59 / original 74 24 48 48 8b f1 39 59
- ipra: NODRAFT no cached size
- helpers: NODRAFT no cached size
- force: NODRAFT no cached size
- force-ipra: NODRAFT no cached size
- ipra-noreload: NODRAFT no cached size
- force-helpers: NODRAFT no cached size
- nolocal: NODRAFT no cached size
- pbsize: NODRAFT no class for the parser 0x140A96630: call at 0x140A96670 to 0x140A6BA30: a field kind pbgen does not know yet
