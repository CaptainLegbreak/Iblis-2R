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

extern void* g_0000000141DEBD58;   // 0x0000000141DEBD58
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
void sub_0000000140147D10();   // 0x0000000140147D10

struct Event_140145720
{
    unsigned long long nManager;        // 0x00
    unsigned long long nEvent;          // 0x08
    void* pData;                        // 0x10
    bool bOwned;                        // 0x18
};

// The part of the UI's vtable this function uses.
struct Receiver_140145720
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140145720* pEvent);
};

// FNV-1a of a name whose first character the compiler hashed at build time.
static __forceinline unsigned long long HashName_140145720(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

// Drops the pending hire buffer, if any, and closes the hireling panel.
// 0x0000000140145720
bool sub_0000000140145720(void* pUnused)
{
    if (g_0000000141DEBD58)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
        g_0000000141DEBD58 = nullptr;
    }
    unsigned long long nEvent = HashName_140145720("ClosePanel");
    unsigned long long nManager = HashName_140145720("PanelManager");
    Event_140145720 tEvent;
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "HireMenuPanel", sizeof("HireMenuPanel"));
    tEvent.bOwned = true;
    Receiver_140145720* pReceiver = reinterpret_cast<Receiver_140145720*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(&tEvent);
    if (tEvent.pData)
        reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(tEvent.pData);
    sub_0000000140147D10();
    return true;
}
