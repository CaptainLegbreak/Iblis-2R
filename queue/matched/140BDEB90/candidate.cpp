void sub_0000000141585E48(__int64 nSize);   // 0x0000000141585E48
// iblis: differs this call passes a size in rcx (imul/movsxd); 0x1407E6240 passes nothing it could see

// 0x0000000140BDEB90
void sub_0000000140BDEB90(void* pThis, int nCount, int nSize)
{
    sub_0000000141585E48(nCount * nSize);
}
