
## 2r-s48u (claude-cloud-l2), 2026-12-20 00:55:13

# 0x140B6CEF0 (stop a worker: close thread handle, wake semaphore)

candidate.cpp is 1 byte longer: after clearing bRunning, the original loads the worker into rcx and the flag at +0x92 into eax (`cmp al,1`, 2 bytes); ours uses rax for the worker and ecx for the flag (`cmp cl,1`, 3 bytes). Everything else is exact, including the spin lock (xchg of its own address, pause loop), the CloseHandle helper keeping the worker in rdi across the call, and the flag being read before the unlock store.

Tried: flag local as unsigned char/int/char with `== 1`, bool with `== true` folded into the local, plain bool (17 bytes off); moving lock..unlock into a worker method returning the flag (165 bytes); unlocking separately on both branches (169 bytes).
