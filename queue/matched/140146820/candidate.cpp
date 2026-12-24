// 0x0000000140146820  tells the vendor panel to reset to idle, then sends a 0x5A/0x0E command with argument 1.

// 0x000000014005FAB0
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

struct Heap_140146820
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct D2UiEvent_140146820
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    D2UiEvent_140146820(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~D2UiEvent_140146820()
    {
        if (pData)
            reinterpret_cast<Heap_140146820*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

struct UiManager_140146820
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(D2UiEvent_140146820* pEvent);
};

struct Key_1400E1E00
{
    char aName[0x20];                       // 0x00
    unsigned short nId;                     // 0x20
};

#pragma pack(push, 1)
// The command bytes at the start of the key buffer.
struct Command_14009A650
{
    unsigned char nCommand;                 // 0x00
    unsigned char nAction;                  // 0x01
    unsigned char nArg;                     // 0x02
    unsigned int nValue;                    // 0x03
};
#pragma pack(pop)

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
void sub_00000001401163A0(Key_1400E1E00* pKey);   // 0x00000001401163A0

// 0x0000000140146820
void sub_0000000140146820()
{
    {
        const unsigned long long nTarget = sub_000000014005FAB0("VendorPanelMessage", 0xCBF29CE484222325ull);
        const unsigned long long nAction = sub_000000014005FAB0("ResetToIdle", 0xCBF29CE484222325ull);
        D2UiEvent_140146820 tEvent(nTarget, nAction);
        UiManager_140146820* pManager = reinterpret_cast<UiManager_140146820*>(g_0000000141E076A8);
        if (pManager)
            pManager->Send(&tEvent);
    }

    Key_1400E1E00 tKey;
    Command_14009A650* pCommand = reinterpret_cast<Command_14009A650*>(tKey.aName);
    pCommand->nCommand = 0x5A;
    pCommand->nAction = 0x0E;
    pCommand->nArg = 1;
    pCommand->nValue = 0;
    sub_00000001401163A0(&tKey);
}
