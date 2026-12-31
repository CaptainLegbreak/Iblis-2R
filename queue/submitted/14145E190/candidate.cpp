struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
int sub_000000014144F570();   // 0x000000014144F570

struct Table_14146F460;
unsigned long long sub_000000014146F460(Table_14146F460* p);   // 0x000000014146F460

struct Service_14145E190
{
    virtual void Slot0();
    virtual void Stop();                    // +0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Flush();                   // +0x30
};

struct Queue_14145E190
{
    char unk0x00[0x10];
    unsigned long long nPending;                         // 0x10
};

struct Cache_14145E190
{
    char unk0x00[0x18];
    unsigned long long nUsed;               // 0x18
};

struct State_14145E190
{
    char unk0x00[0x10];
    bool bStopped;                          // 0x10
};

struct System_14145E190;
void sub_000000014145CD80(System_14145E190* pThis);   // 0x000000014145CD80

struct System_14145E190
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Finish();                  // +0xA0

    char unk0x08[0x28 - 0x08];
    char tSection[0x50 - 0x28];             // 0x28 (a critical section)
    Queue_14145E190* pQueue;                // 0x50
    char unk0x58[0x60 - 0x58];
    Cache_14145E190* pCache;                // 0x60
    char unk0x68[0x90 - 0x68];
    Service_14145E190* pFirst;              // 0x90
    char unk0x98[0xA0 - 0x98];
    Service_14145E190* pSecond;             // 0xA0
    char unk0xA8[0xD0 - 0xA8];
    State_14145E190* pState;                // 0xD0

    void Shutdown();
};

// Shuts the system down under its lock: flushes and stops its services, logs what is still queued or cached, marks it
// stopped, then finishes outside the lock. (The log calls' arguments were dropped by the linker.)
// Whether nothing waits, neither in the queue nor in the cache.
inline bool Empty(unsigned long long a, unsigned long long b) { return a == 0 && b == 0; }
// 0x000000014145E190
void System_14145E190::Shutdown()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
    EnterCriticalSection((CRITICAL_SECTION*)tSection);
    pFirst->Flush();
    pSecond->Stop();
    const unsigned long long nWaiting = pQueue->nPending;
    if (!Empty(nWaiting, pCache->nUsed))
    {
        if (nWaiting > 0)
        {
            if (sub_000000014144F570())
                sub_000000014144F570();
        }
        if (sub_000000014146F460((Table_14146F460*)pCache))
        {
            if (sub_000000014144F570())
                sub_000000014144F570();
        }
    }
    pState->bStopped = true;
    LeaveCriticalSection((CRITICAL_SECTION*)tSection);
    sub_000000014145CD80(this);
    Finish();
}
