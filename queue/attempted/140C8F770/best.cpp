extern "C" unsigned long long strlen(const char* pString);
extern "C" int strcmp(const char* pLeft, const char* pRight);
#pragma intrinsic(strcmp)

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
struct Message_140621430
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
    virtual void Post(Message_140621430* pMessage);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Allocator_140621430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the allocator, declared opaque so its virtual call is not devirtualized (as 0x1405E7EA0)
extern char g_0000000141998D18[];   // 0x0000000141998D18


// A panel that can be closed: its name follows its vtable.
struct Panel_140C8F770
{
    void* pVtbl;   // 0x00
    const char* pName;   // 0x08
};
Panel_140C8F770* sub_0000000140C8F6C0();   // 0x0000000140C8F6C0
Panel_140C8F770* sub_0000000140609740();   // 0x0000000140609740

static __forceinline void Post_140C8F770(unsigned long long nTarget, unsigned long long nAction, const char* pText)
{
    Message_140621430 tMessage;
    tMessage.pData = nullptr;
    tMessage.bFlag = true;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    if (pText)
    {
        sub_00000001405E7EA0((Buffer_1405E7EA0*)&tMessage, pText, strlen(pText) + 1);
        tMessage.bFlag = true;
    }
    if (g_0000000141E076A8)
        g_0000000141E076A8->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_140621430*>(g_0000000141998D18)->Free(tMessage.pData);
}

static __forceinline bool Equals_140C8F770(const char* pLeft, const char* pRight)
{
    int nLeft = (unsigned char)pLeft[0];
    int nRight = (unsigned char)pRight[0];
    for (unsigned long long i = 0; nLeft && nLeft == nRight;)
    {
        ++i;
        nLeft = (unsigned char)pLeft[i];
        nRight = (unsigned char)pRight[i];
    }
    return nLeft == nRight;
}

// The settings panel's command handler: "Close" asks the panel manager to close both open panels by name; any
// other non-empty command toggles that child panel.
// 0x0000000140C8F770
void sub_0000000140C8F770(void* pThis, const char* szCommand)
{
    if (!szCommand)
        return;
    if (Equals_140C8F770(szCommand, "Close"))
    {
        if (Panel_140C8F770* pPanel = sub_0000000140C8F6C0())
        {
            unsigned long long nTarget = HashName("ClosePanel");
            unsigned long long nAction = HashName("PanelManager");
            Post_140C8F770(nTarget, nAction, pPanel->pName);
        }
        if (Panel_140C8F770* pPanel = sub_0000000140609740())
        {
            unsigned long long nTarget = HashName("ClosePanel");
            unsigned long long nAction = HashName("PanelManager");
            Post_140C8F770(nTarget, nAction, pPanel->pName);
        }
    }
    else if (strlen(szCommand))
    {
        unsigned long long nTarget = HashName("ToggleChildPanel");
        unsigned long long nAction = HashName("SettingsPanelMessage");
        Post_140C8F770(nTarget, nAction, szCommand);
    }
}
