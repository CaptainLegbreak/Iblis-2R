#include <string.h>
#pragma intrinsic(strlen)
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
#include <new>
struct Arena_140085570;
// RapidJSON's value: 16 bytes, the top 16 bits of its second word are flags.
void sub_0000000140063C80(void* pValue);   // 0x0000000140063C80
// iblis: differs a value's destructor: it leaves its value alone, and the calls still pass it
struct StringRef_14075C200
{
    __forceinline StringRef_14075C200(const char* szText) : s(szText), nLength((unsigned int)strlen(szText)) {}
    const char* s;
    unsigned int nLength;
};
struct Value_140084F50
{
    union
    {
        struct { unsigned int nCount; unsigned int nCapacity; unsigned long long nMembers; } o;
        struct { unsigned int nLength; unsigned int nHash; unsigned long long nPointer; } s;
        struct { unsigned int nUint; unsigned int nPad; unsigned int aPad[2]; } n;
        struct { unsigned long long nUint64; unsigned long long nPad; } n64;
        struct { char aPad[14]; unsigned short nFlags; } f;
    };

    __forceinline Value_140084F50() {}
    __forceinline explicit Value_140084F50(unsigned long long u) : n64()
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
    __forceinline Value_140084F50& SetUint64(unsigned long long u)
    {
        sub_0000000140063C80(this);
        new (this) Value_140084F50(u);
        return *this;
    }
    __forceinline Value_140084F50& Move() { return *this; }
    __forceinline bool IsUint64() const { return (f.nFlags & 0x100) != 0; }
};
struct JsonMember
{
    Value_140084F50 name;                   // 0x00
    Value_140084F50 value;                  // 0x10
};
struct MemberIterator_140066420
{
    JsonMember* pMember;

    MemberIterator_140066420() {}
    MemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    explicit MemberIterator_140066420(JsonMember* p) : pMember(p) {}
    bool operator!=(MemberIterator_140066420 tOther) const { return pMember != tOther.pMember; }
    bool operator==(MemberIterator_140066420 tOther) const { return pMember == tOther.pMember; }
    JsonMember* operator->() const { return pMember; }
};
struct Object_140066420 : Value_140084F50
{
    JsonMember* GetMembers() const { return (JsonMember*)(o.nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140066420 MemberEnd() { return MemberIterator_140066420(GetMembers() + o.nCount); }
    MemberIterator_140066420 FindMember(const char* pName);   // 0x0000000140066420
};

// AddMember for a name that stays where it is and an unsigned 64-bit value.
Value_140084F50* sub_0000000140756A60(Value_140084F50* pThis, const StringRef_14075C200& tName, unsigned long long nValue, Arena_140085570* pAllocator);   // 0x0000000140756A60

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
__forceinline Arena_140085570& TheAllocator() { return **reinterpret_cast<Arena_140085570**>(reinterpret_cast<char*>(TheSettings()) + 0x10); }
extern bool g_0000000141E07BCF;   // 0x0000000141E07BCF
struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141D3AED0;   // 0x0000000141D3AED0
struct SettingsLock
{
    SettingsLock() { AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141D3AED0)); }
    ~SettingsLock() { ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141D3AED0)); }
};
const char* sub_000000014075B850(const char* szText);   // 0x000000014075B850

// Stores the time the user was last online, adding the setting when there is none; false when the settings are not loaded.
// Every caller passes the same name, so link-time code generation put it into the body and the first argument is unused.
// 0x000000014075C200
bool sub_000000014075C200(const char* szName, unsigned long long nValue)
{
    if (!g_0000000141E07BCF)
        return false;
    const char* szKey = sub_000000014075B850("User Last Online");
    SettingsLock tLock;
    MemberIterator_140066420 tMember = TheSettings()->FindMember(szKey);
    if (tMember == TheSettings()->MemberEnd())
    {
        Object_140066420* pSettings = TheSettings();
        Object_140066420* pSame = TheSettings();
        sub_0000000140756A60(pSettings, StringRef_14075C200(szKey), nValue, *reinterpret_cast<Arena_140085570**>(reinterpret_cast<char*>(pSame) + 0x10));
    }
    else if (!tMember->value.IsUint64() || tMember->value.n64.nUint64 != nValue)
        tMember->value.SetUint64(nValue);
    return true;
}
