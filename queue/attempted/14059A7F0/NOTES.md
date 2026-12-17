
## 2r-mkh0 (esk), 2026-12-16 23:51:53

Documented original compatibility runner, recovered pages excluded. Best159B32 differing bytes; natural temporary move-construction then move-assignment snapshots correct fields and owns pointer lifetime. Compiler hoists owned-pointer snapshot ahead of vector/scalars; native loads pair,n,a,b,p in order and precomputes scaled destination index. Explicit scalar snapshot equivalent32diff, direct move157B. Volatile scalar snapshots39diff; labelled compiler load barriers157B with changed store order/index scheduling, not adopted. Need genuine value/move type mechanism preserving load schedule. Eight bounded compiles.
