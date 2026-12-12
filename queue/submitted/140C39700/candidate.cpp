struct Obj140C39700
{
    void* p0;
    void (*pfn8)(void* p1, int n2, int n3);
    void* p10;
    void* p18;
};

// 0x0000000140C39700
void sub_0000000140C39700(Obj140C39700* pThis, const int* pA, const int* pB)
{
    pThis->pfn8(pThis->p18, *pA, *pB);
}
