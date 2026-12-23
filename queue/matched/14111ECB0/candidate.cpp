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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Array_1410F41A0;
struct Array_1410F4430;
struct Map_140900760;
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0
void sub_00000001410F4430(Array_1410F4430* pArray);   // 0x00000001410F4430
extern char g_00000001417BFB78[];   // 0x00000001417BFB78
extern const char g_00000001417BFE40[];   // 0x00000001417BFE40

struct Object_14111ECB0
{
    const void* pVtbl;                      // 0x00
    char aUnknown08[0x10 - 0x08];
    char aItems[0x30 - 0x10];               // 0x10
    char aMember[0x50 - 0x30];              // 0x30
    char aLock[0x28];                       // 0x50, a CRITICAL_SECTION
};

// Deleting destructor: deletes the lock, destroys the member at +0x30, drops to the base vtable, clears and frees the
// items at +0x10, and with bit 0 of the flags returns the object to the default allocator.
// 0x000000014111ECB0
Object_14111ECB0* sub_000000014111ECB0(Object_14111ECB0* pThis, unsigned nFlags)
{
    pThis->pVtbl = g_00000001417BFB78;
    DeleteCriticalSection((_RTL_CRITICAL_SECTION*)pThis->aLock);
    sub_0000000140900760((Map_140900760*)pThis->aMember);
    pThis->pVtbl = (char*)g_00000001417BFE40;
    sub_00000001410F41A0((Array_1410F41A0*)pThis->aItems);
    sub_00000001410F4430((Array_1410F4430*)pThis->aItems);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
