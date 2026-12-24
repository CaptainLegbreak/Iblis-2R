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

extern const char g_0000000141668D70[];   // 0x0000000141668D70
extern const char g_0000000141645A60[];   // 0x0000000141645A60
struct Array_1407794D0;
void sub_00000001407794D0(Array_1407794D0* self);   // 0x00000001407794D0
void sub_0000000140778900(void* pMember);   // 0x0000000140778900
// iblis: differs the verified tree declares RefArray_140778900*; this call passes only rcx
void sub_00000001407791E0(void* pMember);   // 0x00000001407791E0
// iblis: differs the verified tree declares a shared pointer parameter; this call passes only rcx

struct Object_140778FC0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0xA0];
    char aMembers[0x20];                    // 0xA8
};

// Scalar deleting destructor: destroys the member at 0xC8, then the member at 0xB8, then walks the two members at
// 0xB0 and 0xA8, and frees the object when bit 0 of the flags is set.
// 0x0000000140778FC0
Object_140778FC0* sub_0000000140778FC0(Object_140778FC0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141668D70;
    sub_00000001407794D0((Array_1407794D0*)(reinterpret_cast<char*>(pThis) + 0xC8));
    sub_0000000140778900(reinterpret_cast<char*>(pThis) + 0xB8);
    char* pMember = reinterpret_cast<char*>(pThis) + 0xB8;
    for (int i = 0; i < 2; ++i)
    {
        pMember -= 8;
        sub_00000001407791E0(pMember);
    }
    pThis->pVtbl = g_0000000141645A60;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
