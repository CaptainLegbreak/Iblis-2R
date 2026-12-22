
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:35:09Z

# 0x141255F40 and twin 0x141256210 (lane 2, 2r-s48u)
Client::Run, like verified 0x1412287F0: a reply message on the stack (vtable 0x1417DC3E8 / 0x1417DC350, two
optional sub-messages at +0x18/+0x20 deleted in the destructor unless this is default_instance_ 0x141E0FE00 /
0x141E0FE08), the service's slot 5 read into a local function pointer (call r10) returning bool, and on success
the callback (inline-or-heap function object at +0x10) invoked with the reply.
Instructions match; only the order of the stack stores before the call differs: the original computes &reply and
stores the sixth argument first, then metadata, counters, vtable, sub-messages; ours stores the vtable first.
Tried the vtable assigned in the constructor body after the counters, and the reply address taken first.
