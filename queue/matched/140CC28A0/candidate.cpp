extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Loot filter item panel entry: toggles its state, refreshes, and keeps a "ToggleEntry" message for the loot
// filter item panel carrying (entry id, new state), which it posts at once.
unsigned long long sub_00000001400649B0(const char*, unsigned long long);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct sub_00000001406B9730_Owner;
void sub_00000001406B97E0(sub_00000001406B9730_Owner* pThis);   // 0x00000001406B97E0

struct Allocator_140CC28A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Message_140CC28A0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18

    Message_140CC28A0& operator=(Message_140CC28A0&& tOther)
    {
        nTarget = tOther.nTarget;
        nAction = tOther.nAction;
        // non-original: a compiler barrier standing in for whatever keeps the old payload read after the two copies
        _ReadWriteBarrier();
        void* pOld = pData;
        pData = tOther.pData;
        if (pOld)
            reinterpret_cast<Allocator_140CC28A0*>((char*)&g_0000000141A87F18)->Free(pOld);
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
    virtual void Post(Message_140CC28A0* pMessage);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct TogglePayload_140CC28A0
{
    unsigned short nEntry;
    unsigned char nState;
};

struct LootFilterEntry_140CC28A0
{
    char aUnk000[0x558];
    Message_140CC28A0 tMessage;             // 0x558
    char aUnk578[0xA88 - 0x578];
    int nState;                             // 0xA88
    char aUnkA8C[0xBD0 - 0xA8C];
    unsigned short nEntry;                  // 0xBD0

    void Toggle();
};

// 0x0000000140CC28A0
void LootFilterEntry_140CC28A0::Toggle()
{
    nState = (unsigned char)nState != 1;
    sub_00000001406B97E0((sub_00000001406B9730_Owner*)this);

    TogglePayload_140CC28A0 tPayload;
    tPayload.nEntry = nEntry;
    tPayload.nState = (unsigned char)nState;
    unsigned long long nAction = sub_00000001400649B0("oggleEntry", 0xaf64094c86023903ull);
    unsigned long long nTarget = sub_00000001400649B0("ootFilterItemPanelMessage", 0xaf64014c86022b6bull);
    Message_140CC28A0 m;
    m.pData = nullptr;
    m.nTarget = nTarget;
    m.nAction = nAction;
    m.bFlag = false;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), &tPayload, sizeof(tPayload));
    tMessage = static_cast<Message_140CC28A0&&>(m);

    if (tMessage.nTarget && tMessage.nAction && g_0000000141EF6910)
        g_0000000141EF6910->Post(&tMessage);
}
