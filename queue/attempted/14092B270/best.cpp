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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct ThreadSlot_140EDE1C0
{
    unsigned long nThreadId;                // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
extern ThreadSlot_140EDE1C0* g_0000000141E2A280;   // 0x0000000141E2A280
extern ThreadSlot_140EDE1C0 g_0000000141E2A268;    // 0x0000000141E2A268
extern CRITICAL_SECTION g_0000000141E2AE98;   // 0x0000000141E2AE98
extern int g_0000000141E2AE90;                // 0x0000000141E2AE90
extern unsigned int g_0000000141E2AE94;       // 0x0000000141E2AE94
extern int g_0000000141D38140;   // 0x0000000141D38140

extern const char g_000000014175CF00[];   // 0x000000014175CF00
extern const char g_00000001417569A8[];   // 0x00000001417569A8

// Gives a thread's slot back to the registry.
__forceinline void ReleaseThreadSlot_14092B270(unsigned long long nSlot)
{
    EnterCriticalSection(&g_0000000141E2AE98);
    ThreadSlot_140EDE1C0* pEntry = &g_0000000141E2A280[nSlot];
    *pEntry = g_0000000141E2A268;
    --g_0000000141E2AE90;
    unsigned int nFirstFree = g_0000000141E2AE94;
    g_0000000141E2AE94 = (unsigned int)nSlot < nFirstFree ? (unsigned int)nSlot : nFirstFree;
    LeaveCriticalSection(&g_0000000141E2AE98);
}

struct Member_1407FFE20;
void sub_00000001407FFE20(Member_1407FFE20* pMember);   // 0x00000001407FFE20

struct ThreadObject_14092B270
{
    void* p00;                              // 0x00
    char tMember08[8];                      // 0x08
};

struct Slot_140931D10
{
    ThreadObject_14092B270* pObject;

    ~Slot_140931D10();   // 0x0000000140931D10
};

struct Table_14092B270
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10 - 0x08];
    Slot_140931D10 aSlots[0x80];            // 0x10
    char pad410[0x428 - 0x410];
    CRITICAL_SECTION tSection;              // 0x428
};

// 0x000000014092B270
Table_14092B270* sub_000000014092B270(Table_14092B270* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014175CF00;
    for (unsigned int i = 0; i < 0x80; ++i)
    {
        if (pThis->aSlots[i].pObject)
        {
            if ((int)i > 0 && (int)i != g_0000000141D38140)
                ReleaseThreadSlot_14092B270(i);
            ThreadObject_14092B270* pObject = pThis->aSlots[i].pObject;
            pThis->aSlots[i].pObject = nullptr;
            if (pObject)
            {
                sub_00000001407FFE20(reinterpret_cast<Member_1407FFE20*>(pObject->tMember08));
                GetAllocator()->Free(pObject);
            }
        }
    }
    DeleteCriticalSection(&pThis->tSection);
    Slot_140931D10* pSlot = pThis->aSlots + 0x80;
    for (unsigned long long n = 0x80; n; --n)
        (--pSlot)->~Slot_140931D10();
    pThis->pVtbl = g_00000001417569A8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
