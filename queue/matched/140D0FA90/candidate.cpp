struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141793988[];   // 0x0000000141793988
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
struct Object_140D0FA90
{
    const void* pVtbl;
    char aPad[0x168 - 0x08];
    void* p168; void* p170; void* p178; void* p180; void* p188; void* p190; void* p198;
    bool b1A0;
    bool b1A1;
};
inline Object_140D0FA90* Construct_140D0FA90(Object_140D0FA90* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141793988;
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
// 0x0000000140D0FA90
Object_140D0FA90* sub_0000000140D0FA90(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140674900*>((char*)&g_0000000141A87F18)->Alloc(0x1A8, 4);
    return pMemory ? Construct_140D0FA90((Object_140D0FA90*)pMemory, pFirst, pSecond) : 0;
}
