
#include <cstring>

struct String_14006BE20
{
    union
    {
        struct
        {
            unsigned int nLength;           // 0x00
            unsigned int nPad;              // 0x04
            unsigned long long nPointer;    // 0x08 (low 48 bits)
        };
        struct
        {
            char aInline[0x0D];             // 0x00
            signed char nInlineSpare;       // 0x0D
            unsigned short wFlags;          // 0x0E
        };
    };

    void SetPointer(const char* p) { nPointer = (nPointer & 0xFFFF000000000000ull) | (unsigned long long)p; }
    void SetLength(unsigned long long n) { nLength = (unsigned int)n; }
    unsigned short IsInline() const { return wFlags & 0x1000; }
    unsigned int GetLength() const { return IsInline() ? 13 - nInlineSpare : nLength; }
    const char* GetData() const { return IsInline() ? aInline : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
};

// The verified body of 0x000000014006BE20, here because the caller was compiled knowing it (LTCG).
// Compares two small-buffer strings for equality: lengths first, then the same buffer, then the bytes.
// 0x000000014006BE20
static __declspec(noinline) bool sub_000000014006BE20(const String_14006BE20* pLeft, const String_14006BE20* pRight)
{
    unsigned int nLength = pLeft->GetLength();
    if (nLength != pRight->GetLength())
        return false;
    const char* pLeftData = pLeft->GetData();
    const char* pRightData = pRight->GetData();
    if (pLeftData == pRightData)
        return true;
    return memcmp(pLeftData, pRightData, nLength) == 0;
}

#pragma intrinsic(strlen)


// One name/value pair of an object value.
struct Member_140069470
{
    String_14006BE20 tName;     // 0x00
    String_14006BE20 tValue;    // 0x10
};

class ConstMemberIterator_140069470;
class MemberIterator_140069470
{
public:
    MemberIterator_140069470() : pMember(0) {}
    explicit MemberIterator_140069470(Member_140069470* p) : pMember(p) {}
    MemberIterator_140069470(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    MemberIterator_140069470& operator++() { ++pMember; return *this; }
    bool operator!=(ConstMemberIterator_140069470 tOther) const;
    Member_140069470* operator->() const { return pMember; }

    Member_140069470* pMember;
};
class ConstMemberIterator_140069470
{
public:
    ConstMemberIterator_140069470(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    const Member_140069470* pMember;
};
inline bool MemberIterator_140069470::operator!=(ConstMemberIterator_140069470 tOther) const { return pMember != tOther.pMember; }

// An object value: its member count and capacity, and a 48-bit pointer to its members.
struct Object_140069470
{
    unsigned int nCount;            // 0x00
    unsigned int nCapacity;         // 0x04
    unsigned long long nMembers;    // 0x08 (low 48 bits)

    Member_140069470* GetMembers() const { return (Member_140069470*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140069470 MemberBegin() const { return MemberIterator_140069470(GetMembers()); }
    MemberIterator_140069470 MemberEnd() const { return MemberIterator_140069470(GetMembers() + nCount); }

    MemberIterator_140069470 FindMemberByName(const String_14006BE20& tName)
    {
        MemberIterator_140069470 tMember = MemberBegin();
        for (; tMember != MemberEnd(); ++tMember)
            if (sub_000000014006BE20(&tName, &tMember->tName))
                break;
        return tMember;
    }

    MemberIterator_140069470 FindMember(const char* pName);
};

// GenericValue::FindMember(const Ch*): finds the member with the given name, or returns the end of the members.
// 0x0000000140069470
MemberIterator_140069470 Object_140069470::FindMember(const char* pName)
{
    String_14006BE20 tName = {};
    tName.wFlags = 0x405;
    tName.nPointer = (tName.nPointer & 0xFFFF000000000000ull) | (unsigned long long)pName;
    tName.nLength = (unsigned int)strlen(pName);
    return FindMemberByName(tName);
}
