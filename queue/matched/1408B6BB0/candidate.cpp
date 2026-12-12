struct Obj1408B6BB0
{
    void* p0;
    char pad8[8];
    void* p10;
    char pad18[8];
    void* p20;
};

// 0x00000001408B6BB0
void sub_00000001408B6BB0(Obj1408B6BB0* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3))
{
    pfnCallback(pThis->p0, pThis->p10, pThis->p20);
}
