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

extern void* g_0000000141EDAFC8;   // 0x0000000141EDAFC8
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
void sub_00000001401768B0();   // 0x00000001401768B0

struct Event_1401743A0
{
    unsigned long long nManager;        // 0x00
    unsigned long long nEvent;          // 0x08
    void* pData;                        // 0x10
    bool bOwned;                        // 0x18
};

// The part of the UI's vtable this function uses.
struct Receiver_1401743A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401743A0* pEvent);
};

// FNV-1a of a name whose first character the compiler hashed at build time.
static __forceinline unsigned long long HashName_1401743A0(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

// Drops the pending hire buffer, if any, and closes the hireling panel.
// 0x00000001401743A0
bool sub_00000001401743A0(void* pUnused)
{
    if (g_0000000141EDAFC8)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        g_0000000141EDAFC8 = nullptr;
    }
    unsigned long long nEvent = HashName_1401743A0("ClosePanel");
    unsigned long long nManager = HashName_1401743A0("PanelManager");
    Event_1401743A0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "HireMenuPanel", sizeof("HireMenuPanel"));
    tEvent.bOwned = true;
    Receiver_1401743A0* pReceiver = reinterpret_cast<Receiver_1401743A0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(&tEvent);
    if (tEvent.pData)
        reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141A87F18)->Free(tEvent.pData);
    sub_00000001401768B0();
    return true;
}
