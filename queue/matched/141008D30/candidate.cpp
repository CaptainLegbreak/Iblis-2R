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

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Table_140EB9A20;
void sub_000000014078C610(Table_140EB9A20* self);   // 0x000000014078C610

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);


extern const char g_00000001416CF960[];   // 0x00000001416CF960
extern const char g_00000001416C27D0[];   // 0x00000001416C27D0
struct Member30
{
    char data[8];
    void* pExtra;
    __forceinline void Destroy()
    {
        sub_000000014078C610((Table_140EB9A20*)this);
        if (pExtra)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pExtra, 0);
            else
                sub_0000000140771F10(pExtra, 0);
            pExtra = nullptr;
        }
    }
};
struct Node_141008D30
{
    const void* pVtbl;
    char pad0x08[0x28];
    Member30 member;
};
// 0x0000000141008D30
Node_141008D30* sub_0000000141008D30(Node_141008D30* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416CF960;
    pThis->member.Destroy();
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(&pThis->pad0x08[0]));
    pThis->pVtbl = g_00000001416C27D0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
