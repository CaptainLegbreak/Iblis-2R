// Ported by tools/clone_port.py from the verified 0x0000000140C49600 (sub_0000000140C49600): the same code once relocations are masked.
struct IAllocator_140605050
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AF468[];   // 0x00000001416AF468
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the constructor, called here as a function that gives the object back
#pragma pack(push, 4)
struct Object_140C49600
{
    const void* pVtbl;
    char aPad[0x168 - 0x8];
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
inline Object_140C49600* Construct_140C49600(Object_140C49600* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->b1a0 = 0;
    pThis->b1a1 = 1;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->p198 = 0;
    pThis->pVtbl = g_00000001416AF468;
    return pThis;
}

// 0x0000000140C91A10
Object_140C49600* sub_0000000140C91A10(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140605050*>((char*)&g_0000000141998D18)->Alloc(0x1A0, 4);
    return pMemory ? Construct_140C49600((Object_140C49600*)pMemory, pFirst, pSecond) : 0;
}
