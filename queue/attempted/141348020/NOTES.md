
## 2r-cx7a (claude), 2026-12-23 23:22:41Z

911 of 910 bytes: registers (this in rsi, the socket in rbx) and one stack slot: the job's result shares [rsp+28h] with the weak owner's pointer in the original, ours has two. Same shape as the other TcpHostImpl callbacks
