
## 2r-f03z (claude), 2026-12-16 13:51:38

The verified child lookup at 1406CC6D0 supplies the same type ancestry walk. Only the scheduling of the expected-type result and vtable load differs. The compiler loads the table into rdx before saving rax to rdi. The image saves rax first and reuses it for the table. Tried C++14/17, volatile and const virtual methods, explicit tables with and without volatile, reference return, a local widget alias, inline predicate and lambdas.
