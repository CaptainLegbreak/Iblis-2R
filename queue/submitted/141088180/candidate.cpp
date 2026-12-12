struct Obj141088180
{
    void* p0;
    char pad8[8];
    int n10;
    char pad14[0xC];
    void* p20;
};

// 0x0000000141088180
void sub_0000000141088180(Obj141088180* pThis, void* p2, void (*pfnCallback)(void* p1, int n2, void* p3))
{
    pfnCallback(pThis->p0, pThis->n10, pThis->p20);
}
