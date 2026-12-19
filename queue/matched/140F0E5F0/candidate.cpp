extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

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

extern int g_0000000141D38140;   // 0x0000000141D38140

struct List_140F0E5F0
{
    void** pData;                     // 0x00
    unsigned int nSize;               // 0x08
    unsigned int nCapacity;           // 0x0C

    void sub_0000000140EFF120(unsigned int nIndex);   // 0x0000000140EFF120

    unsigned int Find(void* pItem)
    {
        for (unsigned int i = 0; i < nSize; ++i)
        {
            if (pItem == pData[i])
                return i;
        }
        return g_0000000141D38140;
    }
};

struct Guard_140F0E5F0
{
    CRITICAL_SECTION* pLock;
    Guard_140F0E5F0(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Guard_140F0E5F0() { LeaveCriticalSection(pLock); }
};

struct Owner_140F0E5F0
{
    char _unk0x00[0x20];
    List_140F0E5F0 tItems;            // 0x20
    CRITICAL_SECTION tLock;           // 0x30
};

struct Listener_140F0E5F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

struct Source_140F0E5F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
};

struct Object_140F0E5F0
{
    char _unk0x00[0x10];
    Owner_140F0E5F0* pOwner;          // 0x10
    Source_140F0E5F0* pSource;        // 0x18
    Listener_140F0E5F0* pListener;    // 0x20
    char _unk0x28[8];
    long volatile nClosed;            // 0x30

    void Close();
};

// Notifies the listener and the source, then, the first time only, removes this object from its owner's list.
// 0x0000000140F0E5F0
void Object_140F0E5F0::Close()
{
    if (pListener)
        pListener->Slot2();
    if (pSource)
        pSource->Slot6();
    if (_InterlockedCompareExchange(&nClosed, 1, 0) == 0)
    {
        Owner_140F0E5F0* pList = pOwner;
        Guard_140F0E5F0 tGuard(&pList->tLock);
        unsigned int nIndex = pList->tItems.Find(this);
        if (nIndex != g_0000000141D38140)
            pList->tItems.sub_0000000140EFF120(nIndex);
    }
}
