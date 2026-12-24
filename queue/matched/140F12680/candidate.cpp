struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_0000000140F12680
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18 - 0x08];
    char tBase18[0x58 - 0x18];              // 0x18
    char tMember58[0x68 - 0x58];            // 0x58
    char tMember68[0x10];                   // 0x68
};

extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

struct Array_140F13400;
void sub_0000000140F13400(Array_140F13400* pThis);   // 0x0000000140F13400
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

// Scalar deleting destructor: tears down the members at +0x68 and +0x58, drops to the base vtable, destroys the base part at +0x18, then frees through the default allocator when bit 0 is set.
// 0x0000000140F12680
Object_0000000140F12680* sub_0000000140F12680(Object_0000000140F12680* pThis, unsigned int nFlags)
{
    sub_0000000140F13400((Array_140F13400*)pThis->tMember68);
    sub_0000000140778900((RefArray_140778900*)pThis->tMember58);
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->tBase18);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
