// Closes the friends list panel and clears the panel state behind it.

// 0x00000001400649B0
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

struct Heap_1401932C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct D2UiEvent_1401932C0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    D2UiEvent_1401932C0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~D2UiEvent_1401932C0()
    {
        if (pData)
            reinterpret_cast<Heap_1401932C0*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct UiManager_1401932C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(D2UiEvent_1401932C0* pEvent);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

void sub_00000001400A0E00(int, int);   // 0x00000001400A0E00
void sub_00000001400F8DE0(void*, unsigned long long, bool*);   // 0x00000001400F8DE0
void sub_00000001401976F0(int);   // 0x00000001401976F0
void sub_0000000140197540();   // 0x0000000140197540

// 0x00000001401932C0
void sub_00000001401932C0()
{
    {
        const unsigned long long nAction = sub_00000001400649B0("ClosePanel", 0xCBF29CE484222325ull);
        const unsigned long long nTarget = sub_00000001400649B0("PanelManager", 0xCBF29CE484222325ull);
        D2UiEvent_1401932C0 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "FriendsListPanel", sizeof("FriendsListPanel"));
        tEvent.bEnabled = true;
        UiManager_1401932C0* pManager = reinterpret_cast<UiManager_1401932C0*>(g_0000000141EF6910);
        if (pManager)
            pManager->Send(&tEvent);
    }
    sub_00000001400A0E00(0x16, 0);
    {
        bool bVisible = false;
        sub_00000001400F8DE0(g_0000000141EF6918, 0x92290AB1A63553B9ull, &bVisible);
    }
    sub_00000001401976F0(0);
    sub_0000000140197540();
}
