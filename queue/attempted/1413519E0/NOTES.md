
## 2r-6yyw (claude), 2026-12-22 11:57:15Z

# 0x1413519E0

WebsocketRpcClient::Reconnect: drops pending requests (0x141356120); when connected, closes the connection
(transport vtable +0x20) and opens a new one via transport slot 0 with the name string, the configured port and a
small-buffer callable capturing the client (vtable 0x1417FA6D0); then resets +0x180 and clears +0x1E0.

candidate.cpp is 14 bytes off, one store scheduled differently: the callable's capture store `mov [rsp+0x28], rbx`
comes before the transport load in ours and between the vtable load and the slot load in the original. What it took
to get this close: the slot pointer read into a local first (as allocator calls in the tree do), the port read
through an inline accessor holding the dead log check (`GetCurrentThreadId` behind the log-enabled flag bit 4 and an
atomic global), the flag test as a bool-returning member, and the string capacity test on the top bit.
Tried six orderings of the callable, slot pointer and port.
