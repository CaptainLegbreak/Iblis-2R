// Sets the client's panels up for a new game: loads the skill panels, clears what the last game left, reads the running setting
// and shows the item that the player holds.
#include <string.h>
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Message_1400910A0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18

    Message_1400910A0(unsigned long long nNewTarget, unsigned long long nNewEvent) : pData(nullptr), bOwned(true)
    {
        nTarget = nNewTarget;
        nEvent = nNewEvent;
    }
    void Free()
    {
        if (pData)
            (&g_0000000141998D18)->Free(pData);
    }
    void SetText(const char* szText)
    {
        if (szText)
        {
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(this), szText, strlen(szText) + 1);
            bOwned = true;
        }
    }
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message_1400910A0* pMessage);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    bool bText;                             // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
bool sub_000000014007D670();   // 0x000000014007D670
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct JsonMember;
// A RapidJSON value: 16 bytes, the top 16 bits of its second word are flags.
struct JsonValue
{
    union { int nInt; unsigned int nUint; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    bool IsBool() const { return (nFlags >> 3) & 1; }
    bool IsTrue() const { return nFlags == 10; }
    bool IsNumber() const { return (nFlags >> 4) & 1; }
    bool IsInt() const { return (nFlags >> 5) & 1; }
    bool IsUint() const { return (nFlags >> 6) & 1; }
    bool IsString() const { return (nFlags >> 10) & 1; }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct MemberIterator_140066420
{
    JsonMember* pMember;

    MemberIterator_140066420() {}
    MemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    explicit MemberIterator_140066420(JsonMember* p) : pMember(p) {}
    bool operator!=(MemberIterator_140066420 tOther) const { return pMember != tOther.pMember; }
    JsonMember* operator->() const { return pMember; }
};
// The iterator over a constant object, made from the other one.
struct ConstMemberIterator
{
    const JsonMember* pMember;

    ConstMemberIterator() {}
    explicit ConstMemberIterator(const JsonMember* p) : pMember(p) {}
    ConstMemberIterator(const ConstMemberIterator& o) : pMember(o.pMember) {}
    ConstMemberIterator(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    bool operator!=(ConstMemberIterator tOther) const { return pMember != tOther.pMember; }
    const JsonMember* operator->() const { return pMember; }
};
struct Object_140066420
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    JsonMember* GetMembers() const { return (JsonMember*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140066420 MemberEnd() { return MemberIterator_140066420(GetMembers() + nCount); }
    ConstMemberIterator MemberEnd() const { return ConstMemberIterator(GetMembers() + nCount); }
    MemberIterator_140066420 FindMember(const char* pName);   // 0x0000000140066420
    ConstMemberIterator FindMember(const char* pName) const { return const_cast<Object_140066420&>(*this).FindMember(pName); }
};

struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x38];
};
// The settings: a JSON document, built on first use.
struct Object_0000000140755B80
{
    Object_0000000140755B80();   // 0x0000000140063E90
    ~Object_0000000140755B80() { Clear(); }
    void Clear();   // 0x0000000140064970

    char aHead[0x20];                       // 0x00
    Member_0000000140064AF0 tMember;        // 0x20
};
__forceinline Object_140066420* TheSettings()
{
    static Object_0000000140755B80 s_tObject;
    return reinterpret_cast<Object_140066420*>(&s_tObject);
}
extern bool g_0000000141E07BCF;   // 0x0000000141E07BCF
struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141D3AED0;   // 0x0000000141D3AED0

struct SettingsLock
{
    SettingsLock() { AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141D3AED0)); }
    ~SettingsLock() { ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141D3AED0)); }
};

// Gives the setting called szName; false when the settings are not loaded, have no such name, or hold another type.
__forceinline bool TryGet(const char* szName, unsigned int& nValue)
{
    if (!g_0000000141E07BCF)
        return false;
    SettingsLock tLock;
    Object_140066420* pSettings = TheSettings();
    MemberIterator_140066420 tMember = pSettings->FindMember(szName);
    if (tMember != pSettings->MemberEnd())
    {
        nValue = tMember->value.nUint;
        return true;
    }
    return false;
}

void sub_0000000140124860();   // 0x0000000140124860
void sub_0000000140123B70(int nPlayer);   // 0x0000000140123B70
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DEBE38;   // 0x0000000141DEBE38
void sub_000000014015A320();   // 0x000000014015A320
extern int g_00000001418FC700[5];   // 0x00000001418FC700
void sub_0000000140166740();   // 0x0000000140166740
struct Pair_141DDF158
{
    float fX;
    float fY;
};
extern Pair_141DDF158 g_0000000141DDF158;   // 0x0000000141DDF158
extern int g_0000000141DD2398;   // 0x0000000141DD2398
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
void sub_0000000140133D30(void* pNew);   // 0x0000000140133D30

struct Id { int n; Id() : n(-1) {} void Clear() { n = -1; } };
struct Idc { int n; };
inline void ClearOne(unsigned int i) { g_00000001418FC700[i] = -1; }
inline unsigned int _countof5() { return sizeof(g_00000001418FC700) / sizeof(int); }
inline void ClearIds() { for (unsigned int i = 0; i < 5; i++) g_00000001418FC700[i] = -1; }
__forceinline unsigned int GetSettingUint(const char* szName, unsigned int nDefault)
{
    if (g_0000000141E07BCF)
    {
        SettingsLock tLock;
        Object_140066420* pSettings = TheSettings();
        MemberIterator_140066420 tMember = pSettings->FindMember(szName);
        if (tMember != pSettings->MemberEnd())
            return tMember->value.nUint;
    }
    return nDefault;
}
__forceinline unsigned int GetSettingUint2(const char* szName, unsigned int nDefault)
{
    unsigned int nValue = nDefault;
    TryGet(szName, nValue);
    return nValue;
}
__forceinline unsigned int GetSettingUint3(const char* szName)
{
    unsigned int nValue;
    return TryGet(szName, nValue) ? nValue : 0;
}
struct Inventory_1400910A0
{
    unsigned int nSignature;                // 0x00
    char pad04[0x3C];
    void* pCursorItem;                      // 0x40
};
inline void* GetCursorItem(Unit* pUnit)
{
    if (!pUnit)
        return nullptr;
    Inventory_1400910A0* pInventory = static_cast<Inventory_1400910A0*>(sub_0000000140236970(reinterpret_cast<Unit_140236970*>(pUnit)));
    if (!pInventory |\
| pInventory->nSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}
inline const char* GetPanelName_1400910A0(const char* szName)
{
    if (!g_0000000141D22448)
        sub_000000014007D670();
    return szName;
}
// 0x00000001400910A0
void sub_00000001400910A0()
{
{    const unsigned long long nEvent = HashName("LoadPanel");
    Message_1400910A0 tMessage(HashName("PanelManager"), nEvent);
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessage), GetPanelName_1400910A0("SkillSelect"), 12);
    tMessage.bOwned = true;
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(&tMessage);
    tMessage.Free();
    const unsigned long long nEventNext = HashName("LoadPanel");
    Message_1400910A0 tMessageNext(HashName("PanelManager"), nEventNext);
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessageNext), GetPanelName_1400910A0("SkillsTreePanel"), 16);
    tMessageNext.bOwned = true;
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(&tMessageNext);
    tMessageNext.Free();
}
    sub_0000000140124860();
    sub_0000000140123B70(g_PlayerIndex);
    g_0000000141DEBE38 = 0;
    sub_000000014015A320();
    { unsigned int i = 0; do { g_00000001418FC700[i] = -1; } while (++i < 5); }
    sub_0000000140166740();
    g_0000000141DDF158 = { 0, 0 };
    unsigned int nRun = 0;
    TryGet("Always Run", nRun);
    g_0000000141DD2398 = nRun;
    g_0000000141DCF2EF = false;
    sub_0000000140133D30(GetCursorItem(sub_000000014006B290(g_PlayerIndex)));
}
