// 0x0000000140175460  tells the vendor panel to reset to idle, then sends a 0x5A/0x0E command with argument 1.

// 0x00000001400649B0
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

struct Heap_140175460
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct D2UiEvent_140175460
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    D2UiEvent_140175460(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~D2UiEvent_140175460()
    {
        if (pData)
            reinterpret_cast<Heap_140175460*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

struct UiManager_140175460
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(D2UiEvent_140175460* pEvent);
};

struct Key_1400FDF80
{
    char aName[0x20];                       // 0x00
    unsigned short nId;                     // 0x20
};

#pragma pack(push, 1)
// The command bytes at the start of the key buffer.
struct Command_1400AB3B0
{
    unsigned char nCommand;                 // 0x00
    unsigned char nAction;                  // 0x01
    unsigned char nArg;                     // 0x02
    unsigned int nValue;                    // 0x03
};
#pragma pack(pop)

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
void sub_00000001401389E0(Key_1400FDF80* pKey);   // 0x00000001401389E0

// 0x0000000140175460
void sub_0000000140175460()
{
    {
        const unsigned long long nTarget = sub_00000001400649B0("VendorPanelMessage", 0xCBF29CE484222325ull);
        const unsigned long long nAction = sub_00000001400649B0("ResetToIdle", 0xCBF29CE484222325ull);
        D2UiEvent_140175460 tEvent(nTarget, nAction);
        UiManager_140175460* pManager = reinterpret_cast<UiManager_140175460*>(g_0000000141EF6910);
        if (pManager)
            pManager->Send(&tEvent);
    }

    Key_1400FDF80 tKey;
    Command_1400AB3B0* pCommand = reinterpret_cast<Command_1400AB3B0*>(tKey.aName);
    pCommand->nCommand = 0x5A;
    pCommand->nAction = 0x0E;
    pCommand->nArg = 1;
    pCommand->nValue = 0;
    sub_00000001401389E0(&tKey);
}
