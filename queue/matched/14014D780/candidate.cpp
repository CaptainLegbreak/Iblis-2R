extern "C" unsigned long long strlen(const char* pString);

// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName, 0xCBF29CE484222325ull);
}

struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

// A UI message: its target and action names' hashes and a copied payload.
struct Message_14014D780
{
    unsigned long long nAction;     // 0x00
    unsigned long long nTarget;     // 0x08
    void* pData;                    // 0x10
    bool bFlag;                     // 0x18
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Post(Message_14014D780* pMessage);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Allocator_14014D780
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the allocator, declared opaque so its virtual call is not devirtualized (as 0x1406577E0)
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

struct Screen_14014D780
{
    char pad00[0x88];
    int n88;                                // 0x88
    int nState;                             // 0x8C
};

// Asks the panel manager to open the given panel exclusively.
inline void OpenPanel_14014D780(const char* pPanel)
{
    Message_14014D780 tMessage;
    unsigned long long nTarget = HashName("OpenExclusivePanel");
    unsigned long long nAction = HashName("PanelManager");
    tMessage.pData = nullptr;
    tMessage.bFlag = true;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    if (pPanel)
    {
        sub_00000001406577E0((Buffer_1406577E0*)&tMessage, pPanel, strlen(pPanel) + 1);
        tMessage.bFlag = true;
    }
    if (g_0000000141EF6910)
        g_0000000141EF6910->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_14014D780*>((char*)&g_0000000141A87F18)->Free(tMessage.pData);
}

// Clears +0x88, then opens the end screen panel for state 5 (when the setting at +0x5C is 1) or the expansion's
// end screen panel for state 7.
// 0x000000014014D780
void sub_000000014014D780(Screen_14014D780* pScreen)
{
    int nState = pScreen->nState;
    pScreen->n88 = 0;
    if (nState == 5)
    {
        if (g_0000000141E11688 && g_0000000141E11688->n5C == 1)
            OpenPanel_14014D780("EndScreenPanel");
    }
    else if (nState == 7)
        OpenPanel_14014D780("EndScreenPanelExpansion");
}
