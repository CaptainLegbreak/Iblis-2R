// 0x000000014014BB60  sends ResetToIdle to the vendor panel and clears the current slot's flag

// 0x000000014005FAB0
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

struct Heap_14014BB60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct D2UiEvent_14014BB60
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    D2UiEvent_14014BB60(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~D2UiEvent_14014BB60()
    {
        if (pData)
            reinterpret_cast<Heap_14014BB60*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

struct UiManager_14014BB60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(D2UiEvent_14014BB60* pEvent);
};

struct SlotFlag_0000000141D22FE1
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1

void sub_00000001400DCEF0(void*, unsigned long long, bool*);   // 0x00000001400DCEF0
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0

// 0x000000014014BB60
void sub_000000014014BB60()
{
    {
        bool bEnabled = true;
        sub_00000001400DCEF0(g_0000000141E076B0, 0x6EC266C97AC2A9D4ull, &bEnabled);
    }

    {
        const unsigned long long nTarget = sub_000000014005FAB0("VendorPanelMessage", 0xCBF29CE484222325ull);
        const unsigned long long nAction = sub_000000014005FAB0("ResetToIdle", 0xCBF29CE484222325ull);
        D2UiEvent_14014BB60 tEvent(nTarget, nAction);
        UiManager_14014BB60* pManager = reinterpret_cast<UiManager_14014BB60*>(g_0000000141E076A8);
        if (pManager)
            pManager->Send(&tEvent);
    }

    const int nSlot = g_PlayerIndex;
    g_0000000141DEBC34 = 2;
    g_0000000141D22FE1[static_cast<unsigned int>(nSlot)].bActive = 0;
    sub_00000001400E98D0(nSlot);
}
