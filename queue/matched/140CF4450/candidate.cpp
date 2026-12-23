#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Param2_140069E00
{
    unsigned long long value;
};
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
unsigned long long sub_00000001400649B0(const char*, unsigned long long);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*, const void*, unsigned long long);   // 0x00000001406577E0
struct Panel_140CF3200;
void sub_0000000140CF3200(Panel_140CF3200* pPanel, bool bForce);   // 0x0000000140CF3200
void sub_0000000140CF4350(Panel_140CF3200* pPanel);   // 0x0000000140CF4350
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern float g_0000000141EDE590;   // 0x0000000141EDE590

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
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct PendingName_140CF4350
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
extern void* g_0000000141D22E20;   // 0x0000000141D22E20
// iblis: differs it is a string object (text pointer, then its length at +8), read here through both fields

struct String_140CF4450
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set while the text is not owned
    char aBuffer[0x10];                     // 0x18

    String_140CF4450(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    ~String_140CF4450()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

inline bool Enabled()
{
    UI* pUI = g_0000000141EF6910;
    if (pUI)
        return pUI->bEnabled;
    return g_0000000141EDE590 > 0.0f;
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
inline bool operator==(const String_140CF4450& tLeft, const char* pRight)
{
    return CompareText(tLeft.pData, tLeft.nSize, pRight, TextLength(pRight)) == 0;
}
inline void Send(Message* pMessage)
{
    UI* pUI = g_0000000141EF6910;
    if (pUI)
        pUI->Send(pMessage);
    if (pMessage->data)
        reinterpret_cast<IAllocator_415AEB00*>(g_0000000141A87F18)->Free(pMessage->data);
}

// Shows the named panel in place of the pending one: closes that one (unless the text display is on and it is the same
// panel), and when the name is new keeps it, opens the panel and refreshes this one.
// 0x0000000140CF4450
void sub_0000000140CF4450(Panel_140CF3200* pPanel, const char* szName)
{
    String_140CF4450 tPending((*(PendingName_140CF4350*)&g_0000000141D22E20).pData, (*(PendingName_140CF4350*)&g_0000000141D22E20).nSize);
    if (!Enabled() || !(tPending == szName))
        sub_0000000140CF4350(pPanel);
    if (!(tPending == szName))
    {
        sub_0000000140069E00(reinterpret_cast<String_140035890*>((PendingName_140CF4350*)&g_0000000141D22E20), szName, { TextLength(szName) });
        unsigned long long nAction = sub_00000001400649B0("penPanel", 0xaf64024c86022d1eull);
        unsigned long long nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Message tMessage;
        tMessage.data = nullptr;
        tMessage.flag = true;
        tMessage.target = nTarget;
        tMessage.action = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tMessage), szName, strlen(szName) + 1);
        tMessage.flag = true;
        Send(&tMessage);
        sub_0000000140CF3200(pPanel, false);
    }
}
