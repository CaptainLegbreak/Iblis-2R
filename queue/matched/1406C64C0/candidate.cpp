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
struct Message_140690FC0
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
    virtual void Post(Message_140690FC0* pMessage);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Allocator_140690FC0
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

// A widget with children it can propagate an action to.
struct Widget_1406C64C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Refresh();
    char pad08[0x50 - 0x08];
    bool bActive;   // 0x50
    char pad51[7];
    Widget_1406C64C0** ppChildren;   // 0x58
    unsigned long long nChildren;   // 0x60

    void sub_00000001406C64C0();
};
struct Widget_1406C62C0;
extern Widget_1406C62C0* g_0000000141EF6E18;   // 0x0000000141EF6E18

// Unless one is already open, asks the panel manager to close the dropdown list contents; then refreshes each active child of an
// active widget.
// 0x00000001406C64C0
void Widget_1406C64C0::sub_00000001406C64C0()
{
    if (!((void*)g_0000000141EF6E18))
    {
        Message_140690FC0 tMessage;
        unsigned long long nTarget = HashName("ClosePanel");
        unsigned long long nAction = HashName("PanelManager");
        tMessage.pData = nullptr;
        tMessage.bFlag = true;
        tMessage.nAction = nAction;
        tMessage.nTarget = nTarget;
        sub_00000001406577E0((Buffer_1406577E0*)&tMessage, "DropdownListContents", sizeof("DropdownListContents"));
        tMessage.bFlag = true;
        if (g_0000000141EF6910)
            g_0000000141EF6910->Post(&tMessage);
        if (tMessage.pData)
            reinterpret_cast<Allocator_140690FC0*>((char*)&g_0000000141A87F18)->Free(tMessage.pData);
    }
    if (bActive)
    {
        for (Widget_1406C64C0** ppChild = ppChildren, **ppEnd = ppChildren + nChildren; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bActive)
                (*ppChild)->Refresh();
        }
    }
}
