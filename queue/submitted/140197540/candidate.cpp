struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1406577E0;
struct UI;

extern void* g_0000000141EDB0B0;   // 0x0000000141EDB0B0
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
// iblis: differs the map and the unread argument are only passed on here, their classes are not needed
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern bool g_0000000141E14998;   // 0x0000000141E14998
typedef long long (*FrequencyGetter)();
union _LARGE_INTEGER;
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

struct Event_140197540
{
    unsigned long long nManager;        // 0x00
    unsigned long long nEvent;          // 0x08
    void* pData;                        // 0x10
    bool bOwned;                        // 0x18
};

// The part of the UI's vtable this function uses.
struct Receiver_140197540
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140197540* pEvent);
};

// FNV-1a of a name whose first character the compiler hashed at build time.
static __forceinline unsigned long long HashName_140197540(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

static __forceinline void ClosePanel_140197540()
{
    unsigned long long nEvent = HashName_140197540("ClosePanel");
    unsigned long long nManager = HashName_140197540("PanelManager");
    Event_140197540 tEvent;
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "NpcDialogPanel", sizeof("NpcDialogPanel"));
    tEvent.bOwned = true;
    Receiver_140197540* pReceiver = reinterpret_cast<Receiver_140197540*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(&tEvent);
    if (tEvent.pData)
        reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141A87F18)->Free(tEvent.pData);
}

// Drops the pending dialog buffer and closes the NPC dialog panel, and closes it again when the flag at
// 0x141E14998 asks for it.
// 0x0000000140197540
void sub_0000000140197540()
{
    if (g_0000000141EDB0B0)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        ClosePanel_140197540();
        g_0000000141EDB0B0 = nullptr;
    }
    if (g_0000000141E14998)
    {
        unsigned long long nCounter;
        QueryPerformanceCounter(reinterpret_cast<_LARGE_INTEGER*>(&nCounter));
        g_0000000141D1CA38();
        g_0000000141E14998 = false;
        ClosePanel_140197540();
    }
}
