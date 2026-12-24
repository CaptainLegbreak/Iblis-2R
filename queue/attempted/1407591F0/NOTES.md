
## 2r-m14k (claude), 2026-12-22 11:02:47Z

Resume of a job owner: re-arms its entries, then queues a job with a copy of the request (a weak-like reference whose use
count is raised by a cmpxchg loop, the pointer dropped when the count was 0). Left: the original reuses rdx in the entry
loop (it holds the request in rsi and reads it from there), the returned job pointer sits in rdx's home (+58h), ours in rcx's.
Tried: member and free function, the request through a reference, the copy as member or delegating constructor or with the
counts read first, automut depth 1.
