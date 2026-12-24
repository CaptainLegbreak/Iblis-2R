extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Loot filter item panel entry: toggles its state, refreshes, and keeps a "ToggleEntry" message for the loot
// filter item panel carrying (entry id, new state), which it posts at once.
unsigned long long sub_000000014005FAB0(const char*, unsigned long long);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct sub_0000000140649F80_Owner;
void sub_000000014064A030(sub_0000000140649F80_Owner* pThis);   // 0x000000014064A030

struct Allocator_140C477C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Message_140C477C0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18

    Message_140C477C0& operator=(Message_140C477C0&& tOther)
    {
        nTarget = tOther.nTarget;
        nAction = tOther.nAction;
        // non-original: a compiler barrier standing in for whatever keeps the old payload read after the two copies
        _ReadWriteBarrier();
        void* pOld = pData;
        pData = tOther.pData;
        if (pOld)
            reinterpret_cast<Allocator_140C477C0*>((char*)&g_0000000141998D18)->Free(pOld);
        bFlag = tOther.bFlag;
        return *this;
    }
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Post(Message_140C477C0* pMessage);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct TogglePayload_140C477C0
{
    unsigned short nEntry;
    unsigned char nState;
};

struct LootFilterEntry_140C477C0
{
    char aUnk000[0x558];
    Message_140C477C0 tMessage;             // 0x558
    char aUnk578[0xA88 - 0x578];
    int nState;                             // 0xA88
    char aUnkA8C[0xBD0 - 0xA8C];
    unsigned short nEntry;                  // 0xBD0

    void Toggle();
};

// 0x0000000140C477C0
void LootFilterEntry_140C477C0::Toggle()
{
    nState = (unsigned char)nState != 1;
    sub_000000014064A030((sub_0000000140649F80_Owner*)this);

    TogglePayload_140C477C0 tPayload;
    tPayload.nEntry = nEntry;
    tPayload.nState = (unsigned char)nState;
    unsigned long long nAction = sub_000000014005FAB0("oggleEntry", 0xaf64094c86023903ull);
    unsigned long long nTarget = sub_000000014005FAB0("ootFilterItemPanelMessage", 0xaf64014c86022b6bull);
    Message_140C477C0 m;
    m.pData = nullptr;
    m.nTarget = nTarget;
    m.nAction = nAction;
    m.bFlag = false;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), &tPayload, sizeof(tPayload));
    tMessage = static_cast<Message_140C477C0&&>(m);

    if (tMessage.nTarget && tMessage.nAction && g_0000000141E076A8)
        g_0000000141E076A8->Post(&tMessage);
}
