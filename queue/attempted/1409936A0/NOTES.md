
## 2r-mkh0 (esk), 2026-12-17 00:04:50

Documented authenticated original compatibility runner, recovered pages excluded. Best159B16 byte scheduling difference. Resource/slot48B/context interfaces inferred and labelled. Direct type==2?3:1 yielded18diff (constant register roles/cmov inversion plus stores). Inline Flag(old,flag){if(old==2)return flag|2;return flag;} withflag1 restores nativeECX1/EAX3/CMOVNE, leaving comparison hoisted before handle/active writes. Labelled compiler barrier61diff changes allocation, discarded. Volatile write/read views161B add MOVZX; ordinary read with volatilewrites156B, rejected. Best ordinary helper16diff retained. Nine bounded compiles; need actual slot construction/write helper mechanism to preserve store/cmp schedule.
