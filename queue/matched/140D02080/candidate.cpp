struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179A920[];   // 0x000000014179A920
struct Panel_14067E100;
Panel_14067E100* sub_000000014067E100(Panel_14067E100* pThis, void* szName, void* pOwner);   // 0x000000014067E100
struct Object_140D02080
{
    const void* pVtbl;
    char aPad[0x830 - 0x08];
    void* p830; void* p838; void* p840; void* p848; void* p850; void* p858; void* p860; void* p868;
    char aPad870[0x08];
    void* p878;
};
inline Object_140D02080* Construct_140D02080(Object_140D02080* pThis, void* pFirst, void* pSecond)
{
    sub_000000014067E100((Panel_14067E100*)pThis, pFirst, pSecond);
    pThis->pVtbl = g_000000014179A920;
    pThis->p830 = 0;
    pThis->p838 = 0;
    pThis->p840 = 0;
    pThis->p848 = 0;
    pThis->p850 = 0;
    pThis->p858 = 0;
    pThis->p860 = 0;
    pThis->p868 = 0;
    pThis->p878 = 0;
    return pThis;
}
// 0x0000000140D02080
Object_140D02080* sub_0000000140D02080(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140674900*>((char*)&g_0000000141A87F18)->Alloc(0x880, 4);
    return pMemory ? Construct_140D02080((Object_140D02080*)pMemory, pFirst, pSecond) : 0;
}
