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
struct Message_1406217B0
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
    virtual void Post(Message_1406217B0* pMessage);

};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Allocator_1406217B0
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

struct Widget_1406569E0;
extern Widget_1406569E0* g_0000000141E07B48;   // 0x0000000141E07B48

// A dropdown list: the message it posts when shown.
struct Dropdown_140656620
{
    char unk000[0x558];
    Message_1406217B0 tShowMessage;         // 0x558

    void Open();
};

// Opens the dropdown: the first one open posts OpenPanel to PanelManager with "DropdownListContents"; then the
// dropdown's own message is posted when it has one.
// 0x0000000140656620
void Dropdown_140656620::Open()
{
    Message_1406217B0 tMessage;
    if (!((void*)g_0000000141E07B48))
    {
        g_0000000141E07B48 = (Widget_1406569E0*)this;
        unsigned long long nTarget = HashName("OpenPanel");
        unsigned long long nAction = HashName("PanelManager");
        tMessage.pData = nullptr;
        tMessage.bFlag = true;
        tMessage.nAction = nAction;
        tMessage.nTarget = nTarget;
        const char* pName = "DropdownListContents";
        if (pName)
        {
            sub_00000001405E7EA0((Buffer_1405E7EA0*)&tMessage, pName, strlen(pName) + 1);
            tMessage.bFlag = true;
        }
        if (g_0000000141E076A8)
            g_0000000141E076A8->Post(&tMessage);
        if (tMessage.pData)
            reinterpret_cast<Allocator_1406217B0*>((char*)&g_0000000141998D18)->Free(tMessage.pData);
    }
    if (tShowMessage.nAction && tShowMessage.nTarget && g_0000000141E076A8)
        g_0000000141E076A8->Post(&tShowMessage);
}
