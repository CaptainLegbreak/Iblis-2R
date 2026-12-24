struct IAllocator_140605050
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416A8D50[];   // 0x00000001416A8D50
struct Panel_14060E770;
Panel_14060E770* sub_000000014060E770(Panel_14060E770* pThis, void* szName, void* pOwner);   // 0x000000014060E770
struct Object_140C488E0
{
    const void* pVtbl;
    char aPad[0x830 - 0x08];
    void* p830; void* p838; void* p840; void* p848; void* p850; void* p858; void* p860; void* p868; void* p870;
};
inline Object_140C488E0* Construct_140C488E0(Object_140C488E0* pThis, void* pFirst, void* pSecond)
{
    sub_000000014060E770((Panel_14060E770*)pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416A8D50;
    pThis->p830 = 0;
    pThis->p838 = 0;
    pThis->p840 = 0;
    pThis->p848 = 0;
    pThis->p850 = 0;
    pThis->p858 = 0;
    pThis->p860 = 0;
    pThis->p868 = 0;
    pThis->p870 = 0;
    return pThis;
}
// 0x0000000140C488E0
Object_140C488E0* sub_0000000140C488E0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140605050*>((char*)&g_0000000141998D18)->Alloc(0x878, 4);
    return pMemory ? Construct_140C488E0((Object_140C488E0*)pMemory, pFirst, pSecond) : 0;
}
