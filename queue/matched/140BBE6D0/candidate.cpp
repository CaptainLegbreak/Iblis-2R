struct Obj140BBE6D0
{
    void* p0;
    void (*pfn8)(void* p1, int n2, int n3);
    void* p10;
    void* p18;
};

// 0x0000000140BBE6D0
void sub_0000000140BBE6D0(Obj140BBE6D0* pThis, const int* pA, const int* pB)
{
    pThis->pfn8(pThis->p18, *pA, *pB);
}
