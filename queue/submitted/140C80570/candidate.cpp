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
        return (nFlags & 0x1000) ? reinterpret_cast<const char*>(&nData) : (const char*)(*(const unsigned long long*)an08 & 0xFFFFFFFFFFFFull);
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
// The iterator made from the one that FindMember returns.
struct JsonIterator
{
    const JsonMember* pMember;

    JsonIterator(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    bool operator!=(const JsonIterator& tOther) const { return pMember != tOther.pMember; }
    const JsonMember* operator->() const { return pMember; }
};
struct Object_140069470
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    JsonMember* GetMembers() const { return (JsonMember*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140069470 MemberEnd() { return MemberIterator_140069470(GetMembers() + nCount); }
    ConstMemberIterator MemberEnd() const { return ConstMemberIterator(GetMembers() + nCount); }
    MemberIterator_140069470 FindMember(const char* pName);   // 0x0000000140069470
    ConstMemberIterator FindMember(const char* pName) const { return const_cast<Object_140069470&>(*this).FindMember(pName); }
};


struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The head of every string; the capacity's top bit marks a string in its own buffer, which follows.
struct StringHead
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline ~StringHead()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
// A string with a buffer for 255 characters.
struct LongString : StringHead
{
    char aBuffer[256];                      // 0x18

    LongString(const char* szText);   // 0x000000014008D920
    // iblis: differs the string's constructor, written as one
};
// A string with a buffer for 15 characters.
struct String_000000014005D060 : StringHead
{
    char aBuffer[16];                       // 0x18

    String_000000014005D060(StringHead&& tOther);   // 0x000000014005D060
    // iblis: differs it also takes over strings with longer buffers
};
struct String_140088E90
{
    char aData[0x28];

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// Reads the text called szName into a string; empties the string and gives false when there is none.
// 0x0000000140C80570
bool sub_0000000140C80570(Object_140069470* pObject, const char* szName, String_140088E90* pResult)
{
    ParamHold<const char*> tName(szName);
    const JsonIterator tMember = pObject->FindMember(tName.v);
    if (tMember.pMember != pObject->MemberEnd().pMember && tMember->value.IsString())
    {
        String_000000014005D060 tText(static_cast<StringHead&&>(LongString(tMember->value.GetString())));
        pResult->MoveFrom(reinterpret_cast<String_140088E90&>(tText));
        return true;
    }
    reinterpret_cast<String_140035890*>(pResult)->assign(nullptr, 0);
    return false;
}
