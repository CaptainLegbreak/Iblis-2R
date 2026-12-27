typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct Connection_140C09A10
{
    char unk0x000000[0x5081C8];
    unsigned int nId;                                // +0x5081C8
};

// The service's connection: its state, the connection itself and its last error.
struct Service_140C09A10
{
    int nState;                                      // +0x00
    char unk0x04[0x14];
    Connection_140C09A10* pConnection;               // +0x18
    char unk0x20[4];
    int nError;                                      // +0x24

    unsigned __int64 GetId() const
    {
        if (nState == 6 && pConnection && nError != 11)
            return pConnection->nId;
        return 0;
    }
};

struct Registry_140B8B7B0
{
    char unk0x000000[0x508578];
    Service_140C09A10 tService;                      // +0x508578
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct Slot_140C0BAA0
{
    char unk0x00[0x10];
    unsigned int nHasBits;                           // +0x10
    char unk0x14[0xC];
    __int64 nElapsedMs;                              // +0x20
    unsigned __int64 nId;                            // +0x28
};
struct Manager_C84210;
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
struct Owner_140064230;
Slot_140C0BAA0* sub_0000000140064230(Owner_140064230* self);   // 0x0000000140064230

struct Time_140C09A10
{
    unsigned __int64 nNanoseconds;
    Time_140C09A10(unsigned __int64 n) : nNanoseconds(n) {}
};

struct Start_140C09A10
{
    char unk0x00[0x38];
    Time_140C09A10 tStart;                           // +0x38
    bool bStarted;                                   // +0x40
};

inline Time_140C09A10 Now_140C09A10()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 nCount = counter;
    unsigned __int64 nFrequency = g_0000000141C2D860();
    unsigned __int64 nWhole = nCount / nFrequency;
    unsigned __int64 nPart = nCount % nFrequency;
    return Time_140C09A10(nWhole * 1000000000 + nPart * 1000000000 / nFrequency);
}

// Writes the milliseconds since the start time and the connection's id into the manager's current slot.
// 0x0000000140C09A10
void sub_0000000140C09A10(Start_140C09A10* pStart)
{
    Slot_140C0BAA0* pSlot = sub_0000000140064230((Owner_140064230*)(reinterpret_cast<char*>(sub_0000000140C088E0()) + 0x2B08));
    Time_140C09A10 now = Now_140C09A10();
    auto& tNanoseconds = now.nNanoseconds;
    __int64 nElapsedMs = 0;
    if (pStart->bStarted)
        nElapsedMs = (__int64)(tNanoseconds - pStart->tStart.nNanoseconds) / 1000000;
    unsigned __int64 nId = sub_0000000140B8B7B0()->tService.GetId();
    pSlot->nHasBits |= 6;
    pSlot->nId = nId;
    pSlot->nElapsedMs = nElapsedMs;
}
