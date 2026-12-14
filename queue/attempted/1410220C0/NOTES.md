
## 2r-8hy5 (claude), 2026-12-14 06:50:58

# 0x1410220C0
One of seven siblings (0x1410220C0-0x1410223C0): checks the table (non-null, both leading pointers set, index below the count at +0x18), passes the indexed int from +0x10 with the other arguments and a flag (false) to sub_141029D00, and on failure tail-calls sub_141024310 on the output. The candidate's logic and every load match; it differs only in register choice: our build puts the looked-up value in edx and so saves the table pointer to r10 first (6 extra bytes), while the original keeps the table in rdx and the value in eax. Tried a local for the value, a const reference, a local copy of the values pointer, const table, unsigned/long/char variants, an inline TryWork helper, a member-function form and copies of the stack arguments. Family: register choice. Released.
