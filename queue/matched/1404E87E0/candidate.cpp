// Refreshes the menu owner: records whether its state is in mode 0, updates its views, and in HD mode asks the
// main menu to update its button legend, then refreshes the focused views when this owner holds the focus.
// 0x00000001400649B0
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

struct Heap_1404E87E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct D2UiEvent_1404E87E0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    D2UiEvent_1404E87E0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~D2UiEvent_1404E87E0()
    {
        if (pData)
            reinterpret_cast<Heap_1404E87E0*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

struct Owner_1404E80C0;
struct Owner_1404E7510;

struct Focus_1404E87E0
{
    char unk0x000[0x188];
    Owner_1404E80C0* pFocused;              // 0x188
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(D2UiEvent_1404E87E0* pEvent);
    char unk0x08[0xD0 - 0x08];
    Focus_1404E87E0* group;                 // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct State_1404E8740 { char pad[0xDC4]; int mode; };
struct Owner_1404E80C0
{
    char pad[0x170];
    State_1404E8740* state;
};

extern int g_0000000141D706B0;   // 0x0000000141D706B0
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

void sub_00000001404E8740(Owner_1404E80C0* p);   // 0x00000001404E8740
void sub_00000001404E8250(Owner_1404E80C0* p);   // 0x00000001404E8250
void sub_00000001404E7510(Owner_1404E80C0* pThis);   // 0x00000001404E7510

// 0x00000001404E87E0
void sub_00000001404E87E0(Owner_1404E80C0* pOwner)
{
    g_0000000141D706B0 = pOwner->state->mode == 0;
    sub_00000001404E8740(pOwner);
    sub_00000001404E8250(pOwner);
    if (!g_0000000141EBE4B7)
        return;
    {
        D2UiEvent_1404E87E0 tEvent(sub_00000001400649B0("MainMenuHD", 0xCBF29CE484222325ull), sub_00000001400649B0("UpdateButtonLegend", 0xCBF29CE484222325ull));
        if (g_0000000141EF6910)
            g_0000000141EF6910->Send(&tEvent);
    }
    if (g_0000000141EF6910->group->pFocused == pOwner)
        sub_00000001404E7510((Owner_1404E80C0*)((Owner_1404E7510*)pOwner));
}
