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
struct StringRef_1407CD140
{
    __forceinline StringRef_1407CD140(const char* szText) : s(szText), nLength((unsigned int)strlen(szText)) {}
    const char* s;
    unsigned int nLength;
};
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
    __forceinline explicit Value_14006A040(unsigned long long u) : n64()
    {
        n64.nUint64 = u;
        f.nFlags = 0x116;
        if (!(u & 0x8000000000000000ull))
            f.nFlags |= 0x80;
        if (!(u & 0xFFFFFFFF00000000ull))
            f.nFlags |= 0x40;
        if (!(u & 0xFFFFFFFF80000000ull))
            f.nFlags |= 0x20;
    }
    __forceinline Value_14006A040& SetUint64(unsigned long long u)
    {
        sub_000000014005F410(this);
        new (this) Value_14006A040(u);
        return *this;
    }
    __forceinline Value_14006A040& Move() { return *this; }
    __forceinline bool IsUint64() const { return (f.nFlags & 0x100) != 0; }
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

// AddMember for a name that stays where it is and an unsigned 64-bit value.
Value_14006A040* sub_00000001407C75D0(Value_14006A040* pThis, const StringRef_1407CD140& tName, unsigned long long nValue, Arena_14006B2D0* pAllocator);   // 0x00000001407C75D0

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

// Stores the time the user was last online, adding the setting when there is none; false when the settings are not loaded.
// Every caller passes the same name, so link-time code generation put it into the body and the first argument is unused.
// 0x00000001407CD140
bool sub_00000001407CD140(const char* szName, unsigned long long nValue)
{
    if (!g_0000000141EF7037)
        return false;
    const char* szKey = sub_00000001407CC770("User Last Online");
    SettingsLock tLock;
    MemberIterator_140069470 tMember = TheSettings()->FindMember(szKey);
    if (tMember == TheSettings()->MemberEnd())
    {
        Object_140069470* pSettings = TheSettings();
        Object_140069470* pSame = TheSettings();
        sub_00000001407C75D0(pSettings, StringRef_1407CD140(szKey), nValue, *reinterpret_cast<Arena_14006B2D0**>(reinterpret_cast<char*>(pSame) + 0x10));
    }
    else if (!tMember->value.IsUint64() || tMember->value.n64.nUint64 != nValue)
        tMember->value.SetUint64(nValue);
    return true;
}
