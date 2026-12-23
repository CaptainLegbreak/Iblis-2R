struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
int sub_00000001414DDBA0();   // 0x00000001414DDBA0

struct Table_1414FDA90;
unsigned long long sub_00000001414FDA90(Table_1414FDA90* p);   // 0x00000001414FDA90

struct Service_1414EC7C0
{
    virtual void Slot0();
    virtual void Stop();                    // +0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Flush();                   // +0x30
};

struct Queue_1414EC7C0
{
    char unk0x00[0x10];
    void* pPending;                         // 0x10
};

struct Cache_1414EC7C0
{
    char unk0x00[0x18];
    unsigned long long nUsed;               // 0x18
};

struct State_1414EC7C0
{
    char unk0x00[0x10];
    bool bStopped;                          // 0x10
};

struct System_1414EC7C0;
void sub_00000001414EB3B0(System_1414EC7C0* pThis);   // 0x00000001414EB3B0

struct System_1414EC7C0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Finish();                  // +0xA0

    char unk0x08[0x28 - 0x08];
    char tSection[0x50 - 0x28];             // 0x28 (a critical section)
    Queue_1414EC7C0* pQueue;                // 0x50
    char unk0x58[0x60 - 0x58];
    Cache_1414EC7C0* pCache;                // 0x60
    char unk0x68[0x90 - 0x68];
    Service_1414EC7C0* pFirst;              // 0x90
    char unk0x98[0xA0 - 0x98];
    Service_1414EC7C0* pSecond;             // 0xA0
    char unk0xA8[0xD0 - 0xA8];
    State_1414EC7C0* pState;                // 0xD0

    void Shutdown();
};

// Shuts the system down under its lock: flushes and stops its services, logs what is still queued or cached, marks it
// stopped, then finishes outside the lock. (The log calls' arguments were dropped by the linker.)
// 0x00000001414EC7C0
void System_1414EC7C0::Shutdown()
{
    if (sub_00000001414DDBA0())
        sub_00000001414DDBA0();
    EnterCriticalSection((CRITICAL_SECTION*)tSection);
    pFirst->Flush();
    pSecond->Stop();
    if (pQueue->pPending || pCache->nUsed) { 
        if (pQueue->pPending)
        {
            if (sub_00000001414DDBA0())
                sub_00000001414DDBA0();
        }
        if (sub_00000001414FDA90((Table_1414FDA90*)pCache))
        {
            if (sub_00000001414DDBA0())
                sub_00000001414DDBA0();
        }
    
pState->bStopped = true;
LeaveCriticalSection((CRITICAL_SECTION*)tSection);
sub_00000001414EB3B0(this);
Finish(); } else { 
pState->bStopped = true;
LeaveCriticalSection((CRITICAL_SECTION*)tSection);
sub_00000001414EB3B0(this);
Finish(); }
}
