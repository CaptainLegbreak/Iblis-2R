#include <cstring>
struct JsonMember;
// A RapidJSON value: 16 bytes, the top 16 bits of its second word are flags.
struct JsonValue
{
    union { int nInt; unsigned int nUint; unsigned long long nData; };   // 0x00
    union
    {
        unsigned long long nSecond;         // 0x08
        struct
        {
            unsigned short an08[3];         // 0x08
            unsigned short nFlags;          // 0x0E
        };
    };

    bool IsBool() const { return (nFlags >> 3) & 1; }
    bool IsTrue() const { return nFlags == 10; }
    bool IsNumber() const { return (nFlags >> 4) & 1; }
    bool IsInt() const { return (nFlags >> 5) & 1; }
    bool IsUint() const { return (nFlags >> 6) & 1; }
    bool IsString() const { return (nFlags >> 10) & 1; }
    const char* GetString() const
    {
        return (nFlags & 0x1000) ? reinterpret_cast<const char*>(&nData) : (const char*)(nSecond & 0xFFFFFFFFFFFFull);
    }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct MemberIterator_140069470
{
    JsonMember* pMember;

    MemberIterator_140069470() {}
    MemberIterator_140069470(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    explicit MemberIterator_140069470(JsonMember* p) : pMember(p) {}
    bool operator!=(MemberIterator_140069470 tOther) const { return pMember != tOther.pMember; }
    JsonMember* operator->() const { return pMember; }
};
// The iterator over a constant object, made from the other one.
struct ConstMemberIterator
{
    const JsonMember* pMember;

    ConstMemberIterator() {}
    explicit ConstMemberIterator(const JsonMember* p) : pMember(p) {}
    ConstMemberIterator(const ConstMemberIterator& o) : pMember(o.pMember) {}
    ConstMemberIterator(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    bool operator!=(ConstMemberIterator tOther) const { return pMember != tOther.pMember; }
    const JsonMember* operator->() const { return pMember; }
};
struct JsonIt
{
    JsonMember* pMember;
    JsonIt(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    JsonIt(JsonMember* p) : pMember(p) {}
    bool operator!=(const JsonIt& tOther) const { return pMember != tOther.pMember; }
    JsonMember* operator->() const { return pMember; }
};
struct Object_140069470
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    JsonMember* GetMembers() const { return (JsonMember*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140069470 MemberEnd() { return MemberIterator_140069470(&GetMembers()[nCount]); }
    ConstMemberIterator MemberEnd() const { return ConstMemberIterator(&GetMembers()[nCount]); }
    MemberIterator_140069470 FindMember(const char* pName);   // 0x0000000140069470
    ConstMemberIterator FindMember(const char* pName) const { return const_cast<Object_140069470&>(*this).FindMember(pName); }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  the top bit: the text is in the buffer
    char aBuffer[16];                       // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
__forceinline unsigned long long Length(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}

// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

struct Text_1402C2B80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_1402C2B80(const Object_140069470* pObject, const char* szName);
};
// 0x00000001402C2B80
Text_1402C2B80::Text_1402C2B80(const Object_140069470* pObject, const char* szName)
{
    ParamHold<const char*> tName(szName);
    pData = aBuffer;
    nSize = 0;
    nCapacity = 0x800000000000000Full;
    aBuffer[0] = 0;
    const auto tMember = pObject->FindMember(tName.v);
    if (!(tMember.pMember == pObject->MemberEnd().pMember) && tMember->value.IsString())
    {
        const char* const szText = tMember->value.GetString();
        String_140035890 tText(szText, Length(szText));
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(tText));
        
    }
    else
        reinterpret_cast<String_140035890*>(this)->assign(nullptr, 0);
}
