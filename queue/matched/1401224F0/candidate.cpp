extern "C" unsigned long long strlen(const char* pString);

// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName, 0xCBF29CE484222325ull);
}

struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

// A UI message: its target and action names' hashes and a copied payload.
struct Message_1401224F0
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
    virtual void Post(Message_1401224F0* pMessage);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Allocator_1401224F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the allocator, declared opaque so its virtual call is not devirtualized (as 0x1405E7EA0)
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct Screen_1401224F0
{
    char pad00[0x88];
    int n88;                                // 0x88
    int nState;                             // 0x8C
};

// Asks the panel manager to open the given panel exclusively.
inline void OpenPanel_1401224F0(const char* pPanel)
{
    Message_1401224F0 tMessage;
    unsigned long long nTarget = HashName("OpenExclusivePanel");
    unsigned long long nAction = HashName("PanelManager");
    tMessage.pData = nullptr;
    tMessage.bFlag = true;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    if (pPanel)
    {
        sub_00000001405E7EA0((Buffer_1405E7EA0*)&tMessage, pPanel, strlen(pPanel) + 1);
        tMessage.bFlag = true;
    }
    if (g_0000000141E076A8)
        g_0000000141E076A8->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_1401224F0*>((char*)&g_0000000141998D18)->Free(tMessage.pData);
}

// Clears +0x88, then opens the end screen panel for state 5 (when the setting at +0x5C is 1) or the expansion's
// end screen panel for state 7.
// 0x00000001401224F0
void sub_00000001401224F0(Screen_1401224F0* pScreen)
{
    int nState = pScreen->nState;
    pScreen->n88 = 0;
    if (nState == 5)
    {
        if (g_0000000141D22448 && g_0000000141D22448->n5C == 1)
            OpenPanel_1401224F0("EndScreenPanel");
    }
    else if (nState == 7)
        OpenPanel_1401224F0("EndScreenPanelExpansion");
}
