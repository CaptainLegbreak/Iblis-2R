struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Array_14106FEC0;
struct Array_141070150;
struct Map_14088F1C0;
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0
void sub_0000000141070150(Array_141070150* pArray);   // 0x0000000141070150
extern char g_00000001416D2598[];   // 0x00000001416D2598
extern const char g_00000001416D2860[];   // 0x00000001416D2860

struct Object_14109A580
{
    const void* pVtbl;                      // 0x00
    char aUnknown08[0x10 - 0x08];
    char aItems[0x30 - 0x10];               // 0x10
    char aMember[0x50 - 0x30];              // 0x30
    char aLock[0x28];                       // 0x50, a CRITICAL_SECTION
};

// Deleting destructor: deletes the lock, destroys the member at +0x30, drops to the base vtable, clears and frees the
// items at +0x10, and with bit 0 of the flags returns the object to the default allocator.
// 0x000000014109A580
Object_14109A580* sub_000000014109A580(Object_14109A580* pThis, unsigned nFlags)
{
    pThis->pVtbl = g_00000001416D2598;
    DeleteCriticalSection((_RTL_CRITICAL_SECTION*)pThis->aLock);
    sub_000000014088F1C0((Map_14088F1C0*)pThis->aMember);
    pThis->pVtbl = (char*)g_00000001416D2860;
    sub_000000014106FEC0((Array_14106FEC0*)pThis->aItems);
    sub_0000000141070150((Array_141070150*)pThis->aItems);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
