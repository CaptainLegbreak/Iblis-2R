// Scalar deleting destructor of a per-thread object table: frees each thread's object (giving the thread's slot
// back to the registry for all but the first), deletes the table's critical section, destroys the slots and
// frees the table itself when asked.
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);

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
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct ThreadSlot_140E59EF0
{
    unsigned long nThreadId;                // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
extern ThreadSlot_140E59EF0* g_0000000141D3AFD0;   // 0x0000000141D3AFD0
extern ThreadSlot_140E59EF0 g_0000000141D3AFB8;    // 0x0000000141D3AFB8
extern CRITICAL_SECTION g_0000000141D3BBE8;   // 0x0000000141D3BBE8
extern int g_0000000141D3BBE0;                // 0x0000000141D3BBE0
extern unsigned int g_0000000141D3BBE4;       // 0x0000000141D3BBE4
extern int g_0000000141C48F60;   // 0x0000000141C48F60

extern const char g_000000014166FFD0[];   // 0x000000014166FFD0
extern const char g_0000000141669828[];   // 0x0000000141669828

// Gives a thread's slot back to the registry.
__forceinline void ReleaseThreadSlot_1408B9CA0(unsigned long long nSlot)
{
    EnterCriticalSection(&g_0000000141D3BBE8);
    ThreadSlot_140E59EF0* pEntry = &g_0000000141D3AFD0[nSlot];
    *pEntry = g_0000000141D3AFB8;
    --g_0000000141D3BBE0;
    unsigned int nFirstFree = g_0000000141D3BBE4;
    g_0000000141D3BBE4 = (unsigned int)nSlot < nFirstFree ? (unsigned int)nSlot : nFirstFree;
    LeaveCriticalSection(&g_0000000141D3BBE8);
}

struct Member_14078ED00;
void sub_000000014078ED00(Member_14078ED00* pMember);   // 0x000000014078ED00

struct ThreadObject_1408B9CA0
{
    void* p00;                              // 0x00
    char tMember08[8];                      // 0x08
};

struct Slot_1408C04A0
{
    ThreadObject_1408B9CA0* pObject;

    ~Slot_1408C04A0();   // 0x00000001408C04A0
};

struct Table_1408B9CA0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10 - 0x08];
    Slot_1408C04A0 aSlots[0x80];            // 0x10
    char pad410[0x428 - 0x410];
    CRITICAL_SECTION tSection;              // 0x428
};

// 0x00000001408B9CA0
Table_1408B9CA0* sub_00000001408B9CA0(Table_1408B9CA0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014166FFD0;
    for (unsigned int i = 0; i < 0x80; ++i)
    {
        if (pThis->aSlots[i].pObject)
        {
            if ((int)i > 0 && (int)i != g_0000000141C48F60)
                ReleaseThreadSlot_1408B9CA0(i);
            ThreadObject_1408B9CA0* pObject = pThis->aSlots[i].pObject;
            pThis->aSlots[i].pObject = nullptr;
            if (pObject)
            {
                sub_000000014078ED00(reinterpret_cast<Member_14078ED00*>(pObject->tMember08));
                GetAllocator()->Free(pObject);
            }
        }
    }
    DeleteCriticalSection(&pThis->tSection);
    Slot_1408C04A0* pSlot = pThis->aSlots + 0x80;
    for (unsigned long long n = 0x80; n; --n)
        (--pSlot)->~Slot_1408C04A0();
    pThis->pVtbl = g_0000000141669828;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
