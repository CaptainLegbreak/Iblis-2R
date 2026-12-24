
## 2r-5fe7 (claude), 2026-12-22 08:10:58Z

Same instruction selection and size (288) is reachable; only register allocation and one load's position differ.
Original: now in rbx (the register the counter used), bucket cursor rdi, node rsi, end rbp, this r14, and the bucket-array
load is scheduled before the first div. Ours: bucket rbx, node rdi, end rsi, this rbp, now r14.
Closest form: the map passed by value-of-ref to an inline RunMap(tMap) with the range loop inside (66 instructions, all registers).
Tried without effect: order of the seconds/remainder addition, const and ref locals for now, in-place accumulation,
member/ref/by-value ForEach with lambdas (four capture kinds), Begin/End and First() loops, Timer&/Entry& references
(adds an r14 save, worse), an IsDue helper, __restrict on this, inline vs __forceinline time helper, seconds and rest as named locals.
Not tried: a std::chrono-shaped clock wrapper.
