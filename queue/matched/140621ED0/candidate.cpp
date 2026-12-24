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
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// A widget with children it can propagate an action to.
struct Widget_140621ED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Pad2();
    virtual void Pad3();
    virtual void Pad4();
    virtual void Pad5();
    virtual void Pad6();
    virtual void Update();
    char pad08[0x50 - 0x08];
    bool bActive;   // 0x50
    char pad51[7];
    Widget_140621ED0** ppChildren;   // 0x58
    unsigned long long nChildren;   // 0x60
    char pad68[0x178 - 0x68];
    int n178;   // 0x178
    void* p180;   // 0x180
    char pad188[0x1B8 - 0x188];
    int n1B8;   // 0x1B8

    struct Range
    {
        Widget_140621ED0** pData;
        unsigned long long nSize;

        Widget_140621ED0** begin() const { return pData; }
        Widget_140621ED0** end() const { return pData + nSize; }
    };
    const Range& Children() const { return *(const Range*)&ppChildren; }
    void sub_0000000140621ED0();
};
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Initializer_140621ED0
{
    Initializer_140621ED0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

// Drops one from the count of open blocking panels, asks the panel manager to close the confirmation window when
// it is this widget's (state 2), clears the state and calls each active child.
// 0x0000000140621ED0
void Widget_140621ED0::sub_0000000140621ED0()
{
    static Initializer_140621ED0 s_tInit;
    --*(int*)g_0000000141E9ACD0;
    if (n1B8 == 2)
    {
        Message_140621430 tMessage;
        unsigned long long nTarget = HashName("ClosePanel");
        unsigned long long nAction = HashName("PanelManager");
        tMessage.pData = nullptr;
        tMessage.bFlag = true;
        tMessage.nAction = nAction;
        tMessage.nTarget = nTarget;
        sub_00000001405E7EA0((Buffer_1405E7EA0*)&tMessage, "ConfirmationModal", sizeof("ConfirmationModal"));
        tMessage.bFlag = true;
        if (g_0000000141E076A8)
            g_0000000141E076A8->Post(&tMessage);
        if (tMessage.pData)
            reinterpret_cast<Allocator_140621430*>((char*)&g_0000000141998D18)->Free(tMessage.pData);
    }
    n1B8 = 0;
    n178 = 0;
    p180 = nullptr;
    for (Widget_140621ED0* pChild : Children())
    {
        if (pChild->bActive)
            pChild->Update();
    }
}
