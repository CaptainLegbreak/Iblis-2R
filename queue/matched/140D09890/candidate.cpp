struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179B3E8[];   // 0x000000014179B3E8
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
#pragma pack(push, 4)
struct Object_140D09890
{
    const void* pVtbl;
    char aPad[0x168 - 0x08];
    void* p168;
    void* p170;
    void* p178;
    int n180;
    int n184;
    int n188;
    unsigned long long n18c;
    char aTail[0x04];
};
#pragma pack(pop)
inline Object_140D09890* Construct_140D09890(Object_140D09890* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_000000014179B3E8;
    pThis->n180 = 0x258;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->n184 = 0x0f;
    pThis->n188 = 0x14;
    pThis->n18c = 0x4e;
    return pThis;
}
// 0x0000000140D09890
Object_140D09890* sub_0000000140D09890(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140674900*>((char*)&g_0000000141A87F18)->Alloc(0x198, 4);
    return pMemory ? Construct_140D09890((Object_140D09890*)pMemory, pFirst, pSecond) : 0;
}
