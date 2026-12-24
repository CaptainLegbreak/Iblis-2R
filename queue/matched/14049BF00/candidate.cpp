// Refreshes the menu owner: records whether its state is in mode 0, updates its views, and in HD mode asks the
// main menu to update its button legend, then refreshes the focused views when this owner holds the focus.
// 0x000000014005FAB0
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

struct Heap_14049BF00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct D2UiEvent_14049BF00
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    D2UiEvent_14049BF00(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~D2UiEvent_14049BF00()
    {
        if (pData)
            reinterpret_cast<Heap_14049BF00*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

struct Owner_14049B870;
struct Owner_14049ACC0;

struct Focus_14049BF00
{
    char unk0x000[0x188];
    Owner_14049B870* pFocused;              // 0x188
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(D2UiEvent_14049BF00* pEvent);
    char unk0x08[0xD0 - 0x08];
    Focus_14049BF00* group;                 // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct State_14049BE60 { char pad[0xDC4]; int mode; };
struct Owner_14049B870
{
    char pad[0x170];
    State_14049BE60* state;
};

extern int g_0000000141C814A4;   // 0x0000000141C814A4
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

void sub_000000014049BE60(Owner_14049B870* p);   // 0x000000014049BE60
void sub_000000014049BA00(Owner_14049B870* p);   // 0x000000014049BA00
void sub_000000014049ACC0(Owner_14049B870* pThis);   // 0x000000014049ACC0

// 0x000000014049BF00
void sub_000000014049BF00(Owner_14049B870* pOwner)
{
    g_0000000141C814A4 = pOwner->state->mode == 0;
    sub_000000014049BE60(pOwner);
    sub_000000014049BA00(pOwner);
    if (!g_0000000141DCF25F)
        return;
    {
        D2UiEvent_14049BF00 tEvent(sub_000000014005FAB0("MainMenuHD", 0xCBF29CE484222325ull), sub_000000014005FAB0("UpdateButtonLegend", 0xCBF29CE484222325ull));
        if (g_0000000141E076A8)
            g_0000000141E076A8->Send(&tEvent);
    }
    if (g_0000000141E076A8->group->pFocused == pOwner)
        sub_000000014049ACC0((Owner_14049B870*)((Owner_14049ACC0*)pOwner));
}
