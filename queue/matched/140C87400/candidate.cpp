struct IAllocator_140605050
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416ADE50[];   // 0x00000001416ADE50
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
#pragma pack(push, 4)
struct Object_140C87400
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
inline Object_140C87400* Construct_140C87400(Object_140C87400* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416ADE50;
    pThis->n180 = 0x258;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->n184 = 0x0f;
    pThis->n188 = 0x14;
    pThis->n18c = 0x4e;
    return pThis;
}
// 0x0000000140C87400
Object_140C87400* sub_0000000140C87400(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140605050*>((char*)&g_0000000141998D18)->Alloc(0x198, 4);
    return pMemory ? Construct_140C87400((Object_140C87400*)pMemory, pFirst, pSecond) : 0;
}
