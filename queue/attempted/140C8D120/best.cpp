struct IAllocator_140605050
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416A63E8[];   // 0x00000001416A63E8
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
struct Object_140C8D120
{
    const void* pVtbl;
    char aPad[0x168 - 0x08];
    void* p168; void* p170; void* p178; void* p180; void* p188; void* p190; void* p198;
    bool b1A0;
    bool b1A1;
};
inline Object_140C8D120* Construct_140C8D120(Object_140C8D120* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416A63E8;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->p198 = 0;
    pThis->b1A0 = false;
    pThis->b1A1 = true;
    return pThis;
}
// 0x0000000140C8D120
Object_140C8D120* sub_0000000140C8D120(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140605050*>((char*)&g_0000000141998D18)->Alloc(0x1A8, 4);
    return pMemory ? Construct_140C8D120((Object_140C8D120*)pMemory, pFirst, pSecond) : 0;
}
