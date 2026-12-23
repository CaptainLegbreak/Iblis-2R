// iblis: eh:sc
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Table_140F3DD50;
void sub_00000001407FD730(Table_140F3DD50* self);   // 0x00000001407FD730

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);


extern const char g_00000001417AFDD0[];   // 0x00000001417AFDD0
extern const char g_00000001417AFE28[];   // 0x00000001417AFE28
struct Member30
{
    char data[8];
    void* pExtra;
    __forceinline void Destroy()
    {
        sub_00000001407FD730((Table_140F3DD50*)this);
        if (pExtra)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pExtra, 0);
            else
                sub_00000001407E3030(pExtra, 0);
            pExtra = nullptr;
        }
    }
};
struct Node_140F3C1A0
{
    const void* pVtbl;
    char pad0x08[0x28];
    Member30 member;
};
// 0x0000000140F3C1A0
Node_140F3C1A0* sub_0000000140F3C1A0(Node_140F3C1A0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417AFDD0;
    pThis->member.Destroy();
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(&pThis->pad0x08[0]));
    pThis->pVtbl = g_00000001417AFE28;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
