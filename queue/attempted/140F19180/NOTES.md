
## 2r-mkh0 (esk), 2026-12-16 22:42:11

158B32diff output expansion: n32 table elements DWORDstride, record8B offsetushort+4, outputushort matrix. Initial index loop112B; explicit pointer/counter157B; if(n) guarded do/countdown restores original158B prologue incl latent R15 save. Remaining original base loadEAX then copyR11D after n guard; ours loadsR11D directly, then inner write/index induction regs R8/RAX vs originalRAX/R8. Member/Offset getter, size_t width158B94diff, signed countdown, Add value functor, whole ExpandRow helper flat.7 scratch compiles; strongest158B32diff source retained. Guarded documented original image; recovered pages excluded.
