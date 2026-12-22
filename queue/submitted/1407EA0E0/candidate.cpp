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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_0000000141755E28[];   // 0x0000000141755E28
extern const char g_00000001417320E0[];   // 0x00000001417320E0
void sub_00000001407EA5F0(void* pMember);   // 0x00000001407EA5F0
void sub_00000001407E9A20(void* pMember);   // 0x00000001407E9A20
// iblis: differs the verified tree declares RefArray_1407E9A20*; this call passes only rcx
void sub_00000001407EA300(void* pMember);   // 0x00000001407EA300
// iblis: differs the verified tree declares a shared pointer parameter; this call passes only rcx

struct Object_1407EA0E0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0xA0];
    char aMembers[0x20];                    // 0xA8
};

// Scalar deleting destructor: destroys the member at 0xC8, then the member at 0xB8, then walks the two members at
// 0xB0 and 0xA8, and frees the object when bit 0 of the flags is set.
// 0x00000001407EA0E0
Object_1407EA0E0* sub_00000001407EA0E0(Object_1407EA0E0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141755E28;
    sub_00000001407EA5F0(reinterpret_cast<char*>(pThis) + 0xC8);
    sub_00000001407E9A20(reinterpret_cast<char*>(pThis) + 0xB8);
    char* pMember = reinterpret_cast<char*>(pThis) + 0xB8;
    for (int i = 0; i < 2; ++i)
    {
        pMember -= 8;
        sub_00000001407EA300(pMember);
    }
    pThis->pVtbl = g_00000001417320E0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
