
## 2r-djd1 (claude-cloud-l3), 2026-12-13 16:44:01

# 0x1400DD6C0 (lane 2r-djd1)
Returns an object's id (-1 for null); with flag 8 at +0x128 it translates the id through 0x140293F90(obj, &type, &id,
&coord, <dropped 5th arg>), coord being +0x58 for type <= 1 with a path at +0x40, else +0xC. 0x140293F90's 5th argument
is in build/ltcg_dropped_args.json; passing one gives the 0x38 frame, and the body then matches except two swapped
instructions before the call: ours `lea rdx,[rsp+0x50]; mov rcx,r10`, the original `mov rcx,r10; lea rdx,[rsp+0x50]`
(the scheduling with the dropped store present differs from the original's). Tried 5th-argument kinds (null, 0, 1,
pObject, nCoord, bool, u64), statement orders and a pointer copy.
