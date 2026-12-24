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
    if (tMember != pSettings->MemberEnd() && tMember->value.IsUint())
    {
        nValue = tMember->value.nUint;
        return true;
    }
    return false;
}
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Manager_14009A6F0
{
    char unk0x000[0xDA];
    bool bRefresh;                          // 0x0DA
};
// The handler's owner, passed by value and handed on; nothing reads it.
struct Handle
{
    void* p;

    Handle(const Handle& tOther) : p(tOther.p) {}
    ~Handle() {}
};

// Has the panels made again when the setting changes.
static __forceinline void Changed(Handle tOwner, int nNew)
{
    int nOld = 0;
    TryGet("Controller Swap Thumbsticks", reinterpret_cast<unsigned int&>(nOld));
    if (nNew != nOld)
    {
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_14009A6F0*>(g_0000000141E076A8)->bRefresh = true;
    }
}
// 0x000000014009A6F0
void sub_000000014009A6F0(Handle tOwner, const int* pNew)
{
    Changed(tOwner, *pNew);
}
