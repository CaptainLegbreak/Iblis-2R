#include <string.h>
#pragma intrinsic(strlen)
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
#include <new>
struct Arena_14006B2D0;
// RapidJSON's value: 16 bytes, the top 16 bits of its second word are flags.
void sub_000000014005F410(void* pValue);   // 0x000000014005F410
// iblis: differs a value's destructor: it leaves its value alone, and the calls still pass it
struct Value_14006A040
{
    union
    {
        struct { unsigned int nCount; unsigned int nCapacity; unsigned long long nMembers; } o;
        struct { unsigned int nLength; unsigned int nHash; unsigned long long nPointer; } s;
        struct { unsigned int nUint; unsigned int nPad; unsigned int aPad[2]; } n;
        struct { unsigned long long nUint64; unsigned long long nPad; } n64;
        struct { char aPad[14]; unsigned short nFlags; } f;
    };

    __forceinline Value_14006A040() {}
    __forceinline explicit Value_14006A040(unsigned int u) : n64()
    {
        n64.nUint64 = u;
        f.nFlags = (u & 0x80000000) ? 0x1D6 : (0x1D6 | 0x20);
    }
    __forceinline explicit Value_14006A040(const char* szText) : n64()
    {
        f.nFlags = 0x405;
        s.nPointer = (s.nPointer & 0xFFFF000000000000ull) | (unsigned long long)szText;
        s.nLength = (unsigned int)strlen(szText);
    }
    __forceinline Value_14006A040& SetUint(unsigned int u)
    {
        sub_000000014005F410(this);
        new (this) Value_14006A040(u);
        return *this;
    }
    __forceinline Value_14006A040& Move() { return *this; }
    __forceinline bool IsUint() const { return (f.nFlags >> 6) & 1; }
    Value_14006A040& AddMember(Value_14006A040& name, Value_14006A040& value, Arena_14006B2D0& allocator);   // 0x000000014006A040
};
struct JsonMember
{
    Value_14006A040 name;                   // 0x00
    Value_14006A040 value;                  // 0x10
};
struct MemberIterator_140069470
{
    JsonMember* pMember;

    MemberIterator_140069470() {}
    MemberIterator_140069470(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    explicit MemberIterator_140069470(JsonMember* p) : pMember(p) {}
    bool operator!=(MemberIterator_140069470 tOther) const { return pMember != tOther.pMember; }
    bool operator==(MemberIterator_140069470 tOther) const { return pMember == tOther.pMember; }
    JsonMember* operator->() const { return pMember; }
};
struct Object_140069470 : Value_14006A040
{
    JsonMember* GetMembers() const { return (JsonMember*)(o.nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140069470 MemberEnd() { return MemberIterator_140069470(GetMembers() + o.nCount); }
    MemberIterator_140069470 FindMember(const char* pName);   // 0x0000000140069470
};

struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x38];
};
// The settings: a JSON document, built on first use.
struct Object_00000001407C68F0
{
    Object_00000001407C68F0();   // 0x0000000140069180
    ~Object_00000001407C68F0() { Clear(); }
    void Clear();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_000000014006A120 tMember;        // 0x20
};
__forceinline Object_140069470* TheSettings()
{
    static Object_00000001407C68F0 s_tObject;
    return reinterpret_cast<Object_140069470*>(&s_tObject);
}
__forceinline Arena_14006B2D0& TheAllocator() { return **reinterpret_cast<Arena_14006B2D0**>(reinterpret_cast<char*>(TheSettings()) + 0x10); }
extern bool g_0000000141EF7037;   // 0x0000000141EF7037
struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141E2A180;   // 0x0000000141E2A180
struct SettingsLock
{
    SettingsLock() { AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141E2A180)); }
    ~SettingsLock() { ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141E2A180)); }
};
const char* sub_00000001407CC770(const char* szText);   // 0x00000001407CC770

// Sets the setting called szName, adding it when there is none; false when the settings are not loaded.
// 0x00000001407CCEB0
bool sub_00000001407CCEB0(const char* szName, unsigned int nValue)
{
    if (!szName || !g_0000000141EF7037)
        return false;
    const char* szKey = sub_00000001407CC770(szName);
    SettingsLock tLock;
    MemberIterator_140069470 tMember = TheSettings()->FindMember(szKey);
    if (tMember == TheSettings()->MemberEnd())
    {
        Object_140069470* pSettings = TheSettings();
        Object_140069470* pSame = TheSettings();
        Value_14006A040 tName(szKey);
        Value_14006A040 tValue(nValue);
        pSettings->AddMember(tName, tValue, **reinterpret_cast<Arena_14006B2D0**>(reinterpret_cast<char*>(pSame) + 0x10));
    }
    else if (!tMember->value.IsUint() || tMember->value.n.nUint != nValue)
        tMember->value.SetUint(nValue);
    return true;
}
