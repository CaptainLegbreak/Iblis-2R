
## 2r-8hy5 (claude), 2026-12-21 03:05:02Z

# 141284940
Builds a protobuf message on the stack (vtable g_1417D3E60; metadata +8 = 0, +0x10 dword 0, +0x14 qword 0),
calls the global service g_141EBC5B8's vtable slot 5 with (this->n8, this->nC, param->n0, param->p18, &message);
when it returns true, hands &message to vtable slot 1 of this's unknown-field container (this+0x10, tagged
pointer, low bit = heap container); then the message's destructor runs inline (vptr reset, 140A7CCF0 on its
metadata). /GS frame. Not attempted in detail: the message class and the service interface are unknown.
