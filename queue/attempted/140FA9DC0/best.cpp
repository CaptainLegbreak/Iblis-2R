struct _RTL_CRITICAL_SECTION { void* a[5]; };
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION* p);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION* p);

struct CallbackList_140FAA3F0
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    unsigned int nLock;                     // 0x10
    unsigned int volatile nVersion;         // 0x14

    void Call(void* pArgument);   // 0x0000000140FAA3F0
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

struct Timer_140FA9DC0
{
    char pad0[0x40];
    CallbackList_140FAA3F0 tBefore;         // 0x40
    CallbackList_140FAA3F0 tAfter;          // 0x58

    void sub_0000000140FAA1B0(int nTick);   // 0x0000000140FAA1B0
};

struct Node_140FA9DC0
{
    char pad0[0x10];
    Node_140FA9DC0* pNext;                  // 0x10
    char pad18[0x18];
    Timer_140FA9DC0* pTimer;                // 0x30
};

struct Timers_140FA9DC0
{
    void* pVtbl;                            // 0x00
    _RTL_CRITICAL_SECTION tLock;            // 0x08
    unsigned int nBuckets;                  // 0x30
    Node_140FA9DC0** ppBuckets;             // 0x38
    unsigned int nFirst;                    // 0x40

    void sub_0000000140FA9DC0();
};

struct Iterator_140FA9DC0
{
    Node_140FA9DC0* pNode;
    unsigned int nIndex;
    unsigned int nCount;
    Node_140FA9DC0** ppTable;

    Iterator_140FA9DC0(unsigned int nFirst, unsigned int nBuckets, Node_140FA9DC0** ppBuckets)
        : nIndex(nFirst), nCount(nBuckets), ppTable(ppBuckets)
    {
        pNode = nIndex != nCount ? ppTable[nIndex] : nullptr;
    }
    bool AtEnd() const { return nIndex == nCount && !pNode; }
    void Next()
    {
        pNode = pNode->pNext;
        if (pNode)
            return;
        for (++nIndex; nIndex < nCount; ++nIndex) {
            pNode = ppTable[nIndex];
            if (pNode)
                return;
        }
        nIndex = nCount;
    }
};

// Walks the timer map under its lock and ticks every timer, with its before and after callbacks.
// 0x0000000140FA9DC0
void Timers_140FA9DC0::sub_0000000140FA9DC0()
{
    int nTick = g_0000000141F64F2C;
    EnterCriticalSection(&tLock);
    for (Iterator_140FA9DC0 it(nFirst, nBuckets, ppBuckets); !it.AtEnd(); it.Next()) {
        Timer_140FA9DC0* pTimer = it.pNode->pTimer;
        if (pTimer) {
            pTimer->tBefore.Call(pTimer);
            pTimer->sub_0000000140FAA1B0(nTick);
            pTimer->tAfter.Call(pTimer);
        }
    }
    LeaveCriticalSection(&tLock);
}
