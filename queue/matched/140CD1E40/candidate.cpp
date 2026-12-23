struct Allocator_140CD1E40
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141797538[];   // 0x0000000141797538
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

#pragma pack(push, 4)
struct Object_140CD1E40
{
    const void* volatile pVtbl;             // 0x000 (volatile: the original keeps the order of this store and the members set after it)
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    void* p180;                             // 0x180
    void* p188;                             // 0x188
    void* p190;                             // 0x190
    void* p198;                             // 0x198
    bool b1A0;                              // 0x1A0
    bool b1A1;                              // 0x1A1
    char unk0x1A2[0x1A8 - 0x1A2];
    int a1A8[2];                            // 0x1A8
    void* p1B0;                             // 0x1B0
    void* p1B8;                             // 0x1B8
};
#pragma pack(pop)

inline Object_140CD1E40* Construct_140CD1E40(Object_140CD1E40* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->b1A0 = false;
    pThis->b1A1 = true;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->p198 = 0;
    pThis->pVtbl = g_0000000141797538;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    memset(pThis->a1A8, 0, sizeof(pThis->a1A8));
    pThis->p1B0 = 0;
    pThis->p1B8 = 0;
    return pThis;
}

// Allocates the 0x1C0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140CD1E40
Object_140CD1E40* sub_0000000140CD1E40(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CD1E40*>((char*)&g_0000000141A87F18)->Alloc(0x1C0, 4);
    return pMemory ? Construct_140CD1E40((Object_140CD1E40*)pMemory, pFirst, pSecond) : 0;
}
