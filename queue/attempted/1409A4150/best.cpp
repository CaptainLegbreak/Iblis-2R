// Constructor: sets the vtable and owner, clears the state, sets the default limits (0x10000, 0x40, -1) and initialises the lock.
// iblis: std:c++17
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);

extern const void* g_0000000141675EB8[];   // 0x0000000141675EB8

struct Object_1409A4150
{
    const void* const* pVtbl;               // 0x00
    char tLock[0x28];                       // 0x08 (CRITICAL_SECTION)
    void* pOwner;                           // 0x30
    bool bFlag;                             // 0x38
    void* a40[7];                           // 0x40
    int nLimit78;                           // 0x78
    int nLimit7C;                           // 0x7C
    int nLimit80;                           // 0x80
    void* a88[5];                           // 0x88
    int nB0;                                // 0xB0

    Object_1409A4150(void* pOwnerIn)
        : pVtbl(g_0000000141675EB8), pOwner(pOwnerIn), bFlag(false), a40(), nLimit78(0x10000), nLimit7C(0x40), nLimit80(-1),
          a88(), nB0(0)
    {
        InitializeCriticalSection(tLock);
    }
};

// 0x00000001409A4150
Object_1409A4150* sub_00000001409A4150(Object_1409A4150* pThis, void* pOwner)
{
    return new (pThis) Object_1409A4150(pOwner);
}
