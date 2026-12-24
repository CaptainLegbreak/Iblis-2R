
## 2r-l36k (claude), 2026-12-24 03:48:08Z

# 0x14034F7F0 notes (2r-l36k)

Cube transmute request (Request*, bool bValid), same family as the matched 0x140358E50 (FindUnit, gold guard through
0x140357DC0). candidate.cpp has all the logic and block order; what is left:

- Stack slots: the original leaves rcx's home (+0x60) free, saves rbx at +0x68 and rbp at +0x78, and keeps pUnit
  (the guard's target) at +0x70. Plain source puts pUnit at +0x60. `Request* const& rRequest = pRequest;` (in
  candidate.cpp) moves pUnit to +0x70 but the saves go to +0x60/+0x68. ParamHold<Request*> alone gets rbx to +0x68
  but pUnit back to +0x60. Tried: references to bValid, unused 3rd/4th parameters, member operator(), a lambda (not
  inlined), walk.py 2 x 300 s.
- In the item count, the original tests `dwFlags & 0x10` as `mov ecx,[rcx+0x18]; and ecx,0x10` (then reloads the item
  data); ours gives `test byte ptr [rcx+0x18],0x10`. `== 0`, an inline helper returning int and a named int local did
  not change it.
- The cube branch's two 0x14028A330 calls need the inline CountCubeItems(pPlayer) (by-value copy keeps pUnit in rbx).
