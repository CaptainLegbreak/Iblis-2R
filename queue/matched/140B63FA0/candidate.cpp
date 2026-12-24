void sub_00000001414F7728(__int64 nSize);   // 0x00000001414F7728
// iblis: differs this call passes a size in rcx (imul/movsxd); 0x140775120 passes nothing it could see

// 0x0000000140B63FA0
void sub_0000000140B63FA0(void* pThis, int nCount, int nSize)
{
    sub_00000001414F7728(nCount * nSize);
}
