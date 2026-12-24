struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_1405E7EA0;
struct UI;

extern void* g_0000000141DEBE48;   // 0x0000000141DEBE48
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
// iblis: differs the map and the unread argument are only passed on here, their classes are not needed
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
extern bool g_0000000141D25718;   // 0x0000000141D25718
typedef long long (*FrequencyGetter)();
union _LARGE_INTEGER;
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

struct Event_14015F090
{
    unsigned long long nManager;        // 0x00
    unsigned long long nEvent;          // 0x08
    void* pData;                        // 0x10
    bool bOwned;                        // 0x18
};

// The part of the UI's vtable this function uses.
struct Receiver_14015F090
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14015F090* pEvent);
};

// FNV-1a of a name whose first character the compiler hashed at build time.
static __forceinline unsigned long long HashName_14015F090(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

static __forceinline void ClosePanel_14015F090()
{
    unsigned long long nEvent = HashName_14015F090("ClosePanel");
    unsigned long long nManager = HashName_14015F090("PanelManager");
    Event_14015F090 tEvent;
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "NpcDialogPanel", sizeof("NpcDialogPanel"));
    tEvent.bOwned = true;
    Receiver_14015F090* pReceiver = reinterpret_cast<Receiver_14015F090*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(&tEvent);
    if (tEvent.pData)
        reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(tEvent.pData);
}

// Drops the pending dialog buffer and closes the NPC dialog panel, and closes it again when the flag at
// 0x141D25718 asks for it.
// 0x000000014015F090
void sub_000000014015F090()
{
    if (g_0000000141DEBE48)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
        ClosePanel_14015F090();
        g_0000000141DEBE48 = nullptr;
    }
    if (g_0000000141D25718)
    {
        unsigned long long nCounter;
        QueryPerformanceCounter(reinterpret_cast<_LARGE_INTEGER*>(&nCounter));
        g_0000000141C2D860();
        g_0000000141D25718 = false;
        ClosePanel_14015F090();
    }
}
