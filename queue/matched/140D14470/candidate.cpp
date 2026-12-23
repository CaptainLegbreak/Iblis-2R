// Ported by tools/clone_port.py from the verified 0x0000000140CC46F0 (sub_0000000140CC46F0): the same code once relocations are masked.
struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179CA58[];   // 0x000000014179CA58
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
#pragma pack(push, 4)
struct Object_140CC46F0
{
    const void* pVtbl;
    char aPad[0x168 - 0x08];
    void* p168;
    void* p170;
    void* p178;
    void* p180;
    void* p188;
    void* p190;
    void* p198;
    unsigned char b1a0;
    unsigned char b1a1;
    char aPad1a2[0x06];
};
#pragma pack(pop)
inline Object_140CC46F0* Construct_140CC46F0(Object_140CC46F0* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->b1a0 = 0;
    pThis->b1a1 = 1;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->p198 = 0;
    pThis->pVtbl = g_000000014179CA58;
    return pThis;
}

// 0x0000000140D14470
Object_140CC46F0* sub_0000000140D14470(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140674900*>((char*)&g_0000000141A87F18)->Alloc(0x1a8, 4);
    return pMemory ? Construct_140CC46F0((Object_140CC46F0*)pMemory, pFirst, pSecond) : 0;
}
