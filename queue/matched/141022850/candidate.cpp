struct Buf { void* p; unsigned stride; unsigned count; };
void sub_0000000140805540(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140805540

// 0x0000000141022850
void sub_0000000141022850(Buf* b)
{
    unsigned n = b->count ? b->count * b->stride : 4;
    sub_0000000140805540((unsigned int*)b->p, 0x7F800000, n >> 2);
}
