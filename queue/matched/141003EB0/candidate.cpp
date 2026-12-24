struct Obj141003EB0
{
    void* p0;
    char pad8[8];
    int n10;
    char pad14[0xC];
    void* p20;
};

// 0x0000000141003EB0
void sub_0000000141003EB0(Obj141003EB0* pThis, void* p2, void (*pfnCallback)(void* p1, int n2, void* p3))
{
    pfnCallback(pThis->p0, pThis->n10, pThis->p20);
}
