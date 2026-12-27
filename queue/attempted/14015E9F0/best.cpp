struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern void* g_0000000141DEBE40;   // 0x0000000141DEBE40
extern unsigned int g_0000000141DEBE30;   // 0x0000000141DEBE30
extern int g_0000000141D25690;   // 0x0000000141D25690
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct IdObjectMap_1400DD120;
// non-original: an unread argument, left as it is
struct Unread_14014ED20
{
    unsigned long long n;
};
void sub_000000014014ED20(IdObjectMap_1400DD120& tMap, Unread_14014ED20 tUnread, const void* pSource);   // 0x000000014014ED20
extern const char g_000000014162C849[];   // 0x000000014162C849
extern const char g_000000014162C3C1[];   // 0x000000014162C3C1
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
void sub_000000014015BFC0(int nValue);   // 0x000000014015BFC0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Message_14015E9F0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pData;                            // 0x10
    bool bText;                             // 0x18

    Message_14015E9F0(unsigned long long nTo, unsigned long long nWhat) : pData(nullptr), bText(true)
    {
        nTarget = nTo;
        nAction = nWhat;
    }
    ~Message_14015E9F0()
    {
        if (pData)
            reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(pData);
    }
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message_14015E9F0* pMessage);   // +0x20
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void SetValue_14015E9F0(unsigned long long nValue)
{
    Unread_14014ED20 tUnread;
    sub_000000014014ED20(*static_cast<IdObjectMap_1400DD120*>(g_0000000141E076B0), tUnread, &nValue);
}

// Ends the talk: lets the text go, closes the dialog panel and tells the server.
// 0x000000014015E9F0
bool sub_000000014015E9F0()
{
    SOUNDINST_PlaySound(2, nullptr, nullptr, nullptr, false);
    sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
    g_0000000141DEBE58 = nullptr;
    SetValue_14015E9F0(0);
    {
        const unsigned long long nAction = sub_000000014005FAB0(g_000000014162C849, 0xaf63fe4c86022652ull);
        const unsigned long long nTarget = sub_000000014005FAB0(g_000000014162C3C1, 0xaf640d4c86023fcfull);
        Message_14015E9F0 tMessage(nTarget, nAction);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessage), "NpcDialogPanel", 15);
        tMessage.bText = true;
        if (g_0000000141E076A8)
            g_0000000141E076A8->Send(&tMessage);
    }
    g_0000000141DEBE40 = nullptr;
    sub_000000014015BFC0(g_0000000141D25690);
    g_0000000141DEBE30 = GetTickCount();
    return true;
}
