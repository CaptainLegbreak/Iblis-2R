// 0x000000014017DCF0  sends ResetToIdle to the vendor panel and clears the current slot's flag

// 0x00000001400649B0
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

struct Heap_14017DCF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct D2UiEvent_14017DCF0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    D2UiEvent_14017DCF0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~D2UiEvent_14017DCF0()
    {
        if (pData)
            reinterpret_cast<Heap_14017DCF0*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

struct UiManager_14017DCF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(D2UiEvent_14017DCF0* pEvent);
};

struct SlotFlag_0000000141E12221
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221

void sub_00000001400F8DE0(void*, unsigned long long, bool*);   // 0x00000001400F8DE0
void sub_00000001401073B0(unsigned int nIndex);   // 0x00000001401073B0

// 0x000000014017DCF0
void sub_000000014017DCF0()
{
    {
        bool bEnabled = true;
        sub_00000001400F8DE0(g_0000000141EF6918, 0x6EC266C97AC2A9D4ull, &bEnabled);
    }

    {
        const unsigned long long nTarget = sub_00000001400649B0("VendorPanelMessage", 0xCBF29CE484222325ull);
        const unsigned long long nAction = sub_00000001400649B0("ResetToIdle", 0xCBF29CE484222325ull);
        D2UiEvent_14017DCF0 tEvent(nTarget, nAction);
        UiManager_14017DCF0* pManager = reinterpret_cast<UiManager_14017DCF0*>(g_0000000141EF6910);
        if (pManager)
            pManager->Send(&tEvent);
    }

    const int nSlot = g_PlayerIndex;
    g_0000000141EDAEA4 = 2;
    g_0000000141E12221[static_cast<unsigned int>(nSlot)].bActive = 0;
    sub_00000001401073B0(nSlot);
}
