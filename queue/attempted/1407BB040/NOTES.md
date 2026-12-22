
## 2r-m14k (claude), 2026-12-22 10:42:35Z

Drops the held object, then queues a two-value lambda job (same template as 1407C2BF0, submitted). Code is equal up to
registers: original nValue and the new job share rbx, the held pointer and the pools share rdi, the object is rsi; ours
gives the job and the held pointer rbx, so one more register is saved. Tried: with and without the outer lambda (by
reference, by value, listed captures), the held pointer in a holder with Reset (then its member is read again), a static
Delete helper, member-wise lambda fill, automut (pools held in a one-member struct gets the right count of saves).
