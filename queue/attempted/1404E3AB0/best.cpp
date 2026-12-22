struct JsonMember;
// A RapidJSON value: 16 bytes, the top 16 bits of its second word are flags.
struct JsonValue
{
    union
    {
        int nInt;
        unsigned int nUint;
        char aShort[14];
        struct
        {
            unsigned long long nLength;
            unsigned long long nPointer;    // 0x08: the text in the low 48 bits
        };
        struct
        {
            unsigned short aPad[7];
            unsigned short nFlags;          // 0x0E
        };
    };

    bool IsInt() const { return (nFlags >> 5) & 1; }
    bool IsUint() const { return (nFlags >> 6) & 1; }
    bool IsString() const { return (nFlags >> 10) & 1; }
    bool GetBool() const { return nFlags == 10; }
    const char* GetString() const { return (nFlags & 0x1000) ? aShort : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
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

// A string with a buffer of its own for 31 characters; the capacity's top bit marks that buffer.
struct LongString
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[32];                      // 0x18

    LongString(const char* szText);   // 0x00000001401716A0
    // iblis: differs the string's constructor, written as one
    __forceinline ~LongString()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// A string with a buffer of its own for 15 characters; the capacity's top bit marks that buffer.
struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_000000014005D060(String_000000014005D060&& tOther);   // 0x000000014005D060
    __forceinline ~String_000000014005D060()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct String_140088E90
{
    char aData[0x28];

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct String_140035890;
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// Reads the "license" text of an object's member into a string, empty when there is none; leaves it as it is when there is no such member.
// 0x00000001404E3AB0
void sub_00000001404E3AB0(void* pUnused, Object_140069470* pObject, const char* szName, String_140088E90* pResult)
{
    MemberIterator_140069470 tMember = pObject->FindMember(szName);
    if (tMember != pObject->MemberEnd())
    {
        Object_140069470* pMember = reinterpret_cast<Object_140069470*>(&tMember->value);
        MemberIterator_140069470 tLicense = pMember->FindMember("license");
        if (tLicense != pMember->MemberEnd() && tLicense->value.IsString())
        {
            String_000000014005D060 tText(reinterpret_cast<String_000000014005D060&&>(static_cast<LongString&&>(LongString(tLicense->value.GetString()))));
            pResult->MoveFrom(reinterpret_cast<String_140088E90&>(tText));
        }
        else
            sub_0000000140069E00(reinterpret_cast<String_140035890*>(pResult), nullptr, 0);
    }
}
