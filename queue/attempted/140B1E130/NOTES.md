
## 2r-5d28 (claude), 2026-12-19 22:38:29

# 0x140B1E130: poll() emulated with select() (ws2_32)

Unnamed import slots, worked out from the calls: 0x14154F110 WSASetLastError (10022 = WSAEINVAL),
0x14154F098 select, 0x14154F090 __WSAFDIsSet. Entries are 16 bytes {SOCKET fd; short events; short revents}.
Logic (best.cpp, 967 of 1058 bytes): no socket other than INVALID_SOCKET (or no array) -> 0 for timeout 0,
Sleep(min(timeout, 0xFFFFFFFE)) and 0 for timeout > 0, WSAEINVAL and -1 for timeout < 0. Otherwise build read
(0x300), write (0x10) and except (0x600) fd_sets with the winsock FD_SET macro (skip INVALID_SOCKET and entries
with none of 0x710; a following `fd >= INVALID_SOCKET` test sets WSAEINVAL and returns -1; the original keeps it as
`cmp rdx,-1 / je / jae`), track the largest socket, then the same sleep logic if all sets are empty, else select()
with a timeval (seconds clamped to INT_MAX, usec = (t % 1000) * 1000, NULL for t < 0, {0,0} for 0). If the result
is > 0, fill revents from __WSAFDIsSet and count the entries with revents set.
What is left: the original shrink-wraps rbx/rdi/r12 (saved after the early-out), keeps the array pointer spilled at
[rsp+0x38], nFds in r13d, the timeout in rsi and zero in r14; ours pushes all eight registers up front. FD_SET's
index is re-zero-extended (mov eax, ecx) every iteration in the original. Tried do-while loops (poll4) and a
goto-based early check (poll3): no closer.
