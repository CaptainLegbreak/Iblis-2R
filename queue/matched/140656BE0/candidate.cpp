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
struct Widget_140656BE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Refresh();
    char pad08[0x50 - 0x08];
    bool bActive;   // 0x50
    char pad51[7];
    Widget_140656BE0** ppChildren;   // 0x58
    unsigned long long nChildren;   // 0x60

    void sub_0000000140656BE0();
};
struct Widget_1406569E0;
extern Widget_1406569E0* g_0000000141E07B48;   // 0x0000000141E07B48

// Unless one is already open, asks the panel manager to close the dropdown list contents; then refreshes each active child of an
// active widget.
// 0x0000000140656BE0
void Widget_140656BE0::sub_0000000140656BE0()
{
    if (!((void*)g_0000000141E07B48))
    {
        Message_140621430 tMessage;
        unsigned long long nTarget = HashName("ClosePanel");
        unsigned long long nAction = HashName("PanelManager");
        tMessage.pData = nullptr;
        tMessage.bFlag = true;
        tMessage.nAction = nAction;
        tMessage.nTarget = nTarget;
        sub_00000001405E7EA0((Buffer_1405E7EA0*)&tMessage, "DropdownListContents", sizeof("DropdownListContents"));
        tMessage.bFlag = true;
        if (g_0000000141E076A8)
            g_0000000141E076A8->Post(&tMessage);
        if (tMessage.pData)
            reinterpret_cast<Allocator_140621430*>((char*)&g_0000000141998D18)->Free(tMessage.pData);
    }
    if (bActive)
    {
        for (Widget_140656BE0** ppChild = ppChildren, **ppEnd = ppChildren + nChildren; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bActive)
                (*ppChild)->Refresh();
        }
    }
}
