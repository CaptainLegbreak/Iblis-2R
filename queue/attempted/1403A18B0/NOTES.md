
## 2r-lanes0709-esk (esk), 2026-12-18 19:11:26

Positive anchored SrvHit12 identity, full primary1425/005AA720 + supported unpaired45D5E0 read/corroborated including modern cast-context preservation and opaque six-arg chain damage falloff3F97C0. No helper body reconstructed, no protected/network code. Seven bounded probes: initial810/native885 had actual local calls X/Y despite inline declarations! Target relocs proved this. Complete source-known X/Y forceinline =>883; unsigned low32 ClassId nullUINT_MAX representation restoresMOV -1, giving885/native885 with57 operand/phase bytes. NOT exact.

All remaining differences confined source data RDX/nativeRCX at+ B3, rangeECX/nativeEDX and Skill/Level load order; actual range clamp source branch vs native MOV1+CMOVL plus CastId argument snapshot scheduling. Other prefix/bulk/Create/falloff tails align. Actual std::max(Eval,1)880, reversed std::max(1,Eval)878 worse. Separate declarations and unsigned Step return inert. Header-free unsigned.cpp retained candidate. No invented clobbers/padding/flags, no EQUAL claimed. Numeric best and own exact885/57 source reflect honest residue.

## 2r-l39k (claude), 2026-12-24 03:37:08Z

# 0x1403A18B0 (2r-l39k, 2026-12-24)

- Down to one place: the clamp of the aura range. The original has `mov edx,eax; mov eax,1; cmp edx,eax; cmovl edx,eax`, ours a jump
  (this source, `inline int RMax(const int& a, const int& b)`). Every form that gives the cmov (max by value, returning a reference, a
  template, `if (a < b) a = b`) moves nY to r14 and the owner to r12, where the original keeps the owner in r14 and at [rsp+50h].
- The aura search has to sit in an inline helper that also gets the cast id (Find here); this fixed all the setups around that call.
- No effect: empty loops at 35 places, noalias on the callees, asserts in the position getters, const int& parameters in the helper.
