
## 2r-8hy5 (claude), 2026-12-22 08:57:05Z

# 14081BDD0: socket address to text ("%s" of sub_14081C900) into an engine string

Best: same size, 14 bytes differ (work/14081BDD0/candidate.cpp).
- Port: family 2 or 23 ? ntohs(port) : 0, kept as unsigned short; sub_14081C900's port parameter is int (movzx r8d,cx).
- The address is a temporary Value_14081C560 (kind 1 IPv4 scalar, kind 2 IPv6 16 bytes, kind 3 owned text)
  built inside the call expression, so the port is evaluated first and the value is freed after the format call.
  Clearing it with memset(this, 0, 0x18) gives the xorps + qword zero store; separate stores do not.
- Dtor: `if (kind == 3) { void* p = payload.pointer; if (p) Free(p); }`.

Still different: the original clears with `xor eax,eax; mov [rsp+0x30],rax` and only then reloads the family into
eax; ours loads the family first and zeroes edx. Tried a switch, a delegating zero ctor plus Set(), and three other
clearing forms: no change (a volatile read makes it worse).
