
## 2r-mkh0 (esk), 2026-12-16 17:32:23

Compatibility provenance: guarded documented original dump, recovered105 code pages excluded.

Closest153B/6diff, all in initial prologue stores: ours moves this from rcx to rsi before the first null pointer store; original moves it after that store. Original start after lea r14,[rcx+28] is store+8, movrsi, store+18; ours movrsi,store+8,store+18. Entire remainder including both constructor loops, all save slots, epilogue and final pointers matches. Arrays need align8 first element size20h/count64, second element size2Ch/count16; second ctor uses verified Settings name/prototype and additional opaque tail.

Tried direct scalar member initializer list (19diff); header/base constructor explicitly writing pointers before counts (6diff); volatile first pointer; forceinline header ctor; pointer initializers with count assignments in body; two nested vector constructors; C++17. All later forms remain6diff. Kept compact plain header constructor best, no volatility. No arbitrary clobber source or helper added.
