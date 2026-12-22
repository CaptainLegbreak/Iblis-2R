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

// The integer called szName in a JSON object, or 0.
// 0x00000001402C2AC0
int sub_00000001402C2AC0(const Object_140069470* pObject, const char* szName)
{
    ConstMemberIterator tMember = pObject->FindMember(szName);
    if (tMember != pObject->MemberEnd() && tMember->value.IsInt())
        return tMember->value.nInt;
    return 0;
}
