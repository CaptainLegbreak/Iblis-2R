
## 2r-cl07 (claude), 2026-12-22 12:43:22Z

# 0x1404EF850

Result: DIFF (304 vs 296). Logic matches: skip when the state is 1, 3 with a pending item, 2 with a socket, or when closing/busy; if the sender at +0x20328 is offline set state 1 and send code 0xAF (std::initializer_list<unsigned short>, vtable +0x28); else set state 2, inet_pton(AF_INET, host, &addr) (the unnamed import at 0x1415DD0A0, result unused), take the next request id from +0x38 and store {1, now in ns} in the request map at +0x40 (0x140517F90).
Differences: the original keeps its small locals (the 0xAF code, the address, the request id) in the caller's home area with a 0x30 frame and rdi; ours takes a 0x40 frame with rsi and also sinks the nanosecond division after the map call.
Tried: building the value before the store, switch on the state.
