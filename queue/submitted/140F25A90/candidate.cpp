extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct _RTL_CRITICAL_SECTION { void* a[5]; };
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION* p);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION* p);

struct Guard
{
    _RTL_CRITICAL_SECTION* p;
    Guard(_RTL_CRITICAL_SECTION* q) : p(q) { EnterCriticalSection(p); }
    ~Guard() { LeaveCriticalSection(p); }
};

struct CallbackList_140F260C0
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    unsigned int nLock;                     // 0x10
    unsigned int volatile nVersion;         // 0x14

    void Call(void* pArgument);   // 0x0000000140F260C0
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

struct Timer_140F25A90
{
    char pad0[0x40];
    CallbackList_140F260C0 tBefore;         // 0x40
    CallbackList_140F260C0 tAfter;          // 0x58

    void sub_0000000140F25E80(int nTick);   // 0x0000000140F25E80
};

struct Node_140F25A90
{
    char pad0[0x10];
    Node_140F25A90* pNext;                  // 0x10
    char pad18[0x18];
    Timer_140F25A90* pTimer;                // 0x30
};

struct Timers_140F25A90
{
    void* pVtbl;                            // 0x00
    _RTL_CRITICAL_SECTION tLock;            // 0x08
    unsigned int nBuckets;                  // 0x30
    Node_140F25A90** ppBuckets;             // 0x38
    unsigned int nFirst;                    // 0x40

    void sub_0000000140F25A90();
};

struct Iterator_140F25A90
{
    Node_140F25A90* pNode;
    unsigned int nIndex;
    unsigned int nCount;
    Node_140F25A90** ppTable;

    Iterator_140F25A90(unsigned int nFirst, unsigned int nBuckets, Node_140F25A90** ppBuckets)
        : nIndex(nFirst), nCount(nBuckets), ppTable(ppBuckets)
    {
        pNode = nIndex != nCount ? ppTable[nIndex] : nullptr;
    }
    bool AtEnd() const { return nIndex == nCount && !pNode; }
    void Next()
    {
        Node_140F25A90* pNext = pNode->pNext;
        pNode = pNext;
        if (pNext)
            return;
        do
        {
            if (++nIndex >= nCount)
            {
                nIndex = nCount;
                return;
            }
            pNode = ppTable[nIndex];
        } while (!pNode);
    }
};

// Walks the timer map under its lock and ticks every timer, with its before and after callbacks.
// 0x0000000140F25A90
void Timers_140F25A90::sub_0000000140F25A90()
{
    int nTick = g_0000000141E75CBC;
    Guard tGuard(&tLock);
    // non-original: uses that leave no code; they only weigh the values for the register allocator
    if ((int)(long long)(nTick)) { _ReadWriteBarrier(); }
    for (Iterator_140F25A90 it(nFirst, nBuckets, ppBuckets); !it.AtEnd(); it.Next()) {
        Timer_140F25A90* pTimer = it.pNode->pTimer;
        if (pTimer) {
            pTimer->tBefore.Call(pTimer);
            pTimer->sub_0000000140F25E80(nTick);
            pTimer->tAfter.Call(pTimer);
        }
    }
}
