// Forwarder: calls 0x140B5D550 with the arguments swapped and the value 0x140AA4010 computes from the first.
// Written from the disassembly.

void* sub_0000000140AA4010(void* pFirst);   // 0x0000000140AA4010
void sub_0000000140B5D550(void* pSecond, void* pFirst, void* pValue);   // 0x0000000140B5D550

// 0x0000000140AA3EE0
void sub_0000000140AA3EE0(void* pFirst, void* pSecond)
{
    sub_0000000140B5D550(pSecond, pFirst, sub_0000000140AA4010(pFirst));
}
