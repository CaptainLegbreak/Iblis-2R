struct Obj140845730
{
    void* p0;
    char pad8[8];
    void* p10;
    char pad18[8];
    void* p20;
};

// 0x0000000140845730
void sub_0000000140845730(Obj140845730* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3))
{
    pfnCallback(pThis->p0, pThis->p10, pThis->p20);
}
