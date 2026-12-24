#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Param2_1400648B0
{
    unsigned long long value;
};
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
unsigned long long sub_000000014005FAB0(const char*, unsigned long long);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*, const void*, unsigned long long);   // 0x00000001405E7EA0
struct Panel_140C72830;
void sub_0000000140C72830(Panel_140C72830* pPanel, bool bForce);   // 0x0000000140C72830
void sub_0000000140C73670(Panel_140C72830* pPanel);   // 0x0000000140C73670
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern float g_0000000141DEF328;   // 0x0000000141DEF328

struct Message
{
    unsigned long long target, action;
    void* data;
    bool flag;
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message* pMessage);
    char unk0x08[0xB9 - 0x08];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct PendingName_140C73670
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
extern PendingName_140C73670 g_0000000141C33C00;   // 0x0000000141C33C00

struct String_140C73770
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set while the text is not owned
    char aBuffer[0x10];                     // 0x18

    String_140C73770(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
    ~String_140C73770()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

inline bool Enabled()
{
    UI* pUI = g_0000000141E076A8;
    if (pUI)
        return pUI->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}
inline unsigned long long TextLength(const char* pText) { return *pText ? strlen(pText) : 0; }
inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}
inline bool operator==(const String_140C73770& tLeft, const char* pRight)
{
    return CompareText(tLeft.pData, tLeft.nSize, pRight, TextLength(pRight)) == 0;
}
inline void Send(Message* pMessage)
{
    UI* pUI = g_0000000141E076A8;
    if (pUI)
        pUI->Send(pMessage);
    if (pMessage->data)
        reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(pMessage->data);
}

// Shows the named panel in place of the pending one: closes that one (unless the text display is on and it is the same
// panel), and when the name is new keeps it, opens the panel and refreshes this one.
// 0x0000000140C73770
void sub_0000000140C73770(Panel_140C72830* pPanel, const char* szName)
{
    String_140C73770 tPending(g_0000000141C33C00.pData, g_0000000141C33C00.nSize);
    if (!Enabled() || !(tPending == szName))
        sub_0000000140C73670(pPanel);
    if (!(tPending == szName))
    {
        (reinterpret_cast<String_1400357E0*>(&g_0000000141C33C00))->assign(szName, { TextLength(szName) });
        unsigned long long nAction = sub_000000014005FAB0("penPanel", 0xaf64024c86022d1eull);
        unsigned long long nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        Message tMessage;
        tMessage.data = nullptr;
        tMessage.flag = true;
        tMessage.target = nTarget;
        tMessage.action = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessage), szName, strlen(szName) + 1);
        tMessage.flag = true;
        Send(&tMessage);
        sub_0000000140C72830(pPanel, false);
    }
}
