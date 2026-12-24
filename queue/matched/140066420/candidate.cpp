
#include <cstring>

struct String_140066B50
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

// The verified body of 0x0000000140066B50, here because the caller was compiled knowing it (LTCG).
// Compares two small-buffer strings for equality: lengths first, then the same buffer, then the bytes.
// 0x0000000140066B50
static __declspec(noinline) bool sub_0000000140066B50(const String_140066B50* pLeft, const String_140066B50* pRight)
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
struct Member_140066420
{
    String_140066B50 tName;     // 0x00
    String_140066B50 tValue;    // 0x10
};

class ConstMemberIterator_140066420;
class MemberIterator_140066420
{
public:
    MemberIterator_140066420() : pMember(0) {}
    explicit MemberIterator_140066420(Member_140066420* p) : pMember(p) {}
    MemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    MemberIterator_140066420& operator++() { ++pMember; return *this; }
    bool operator!=(ConstMemberIterator_140066420 tOther) const;
    Member_140066420* operator->() const { return pMember; }

    Member_140066420* pMember;
};
class ConstMemberIterator_140066420
{
public:
    ConstMemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    const Member_140066420* pMember;
};
inline bool MemberIterator_140066420::operator!=(ConstMemberIterator_140066420 tOther) const { return pMember != tOther.pMember; }

// An object value: its member count and capacity, and a 48-bit pointer to its members.
struct Object_140066420
{
    unsigned int nCount;            // 0x00
    unsigned int nCapacity;         // 0x04
    unsigned long long nMembers;    // 0x08 (low 48 bits)

    Member_140066420* GetMembers() const { return (Member_140066420*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140066420 MemberBegin() const { return MemberIterator_140066420(GetMembers()); }
    MemberIterator_140066420 MemberEnd() const { return MemberIterator_140066420(GetMembers() + nCount); }

    MemberIterator_140066420 FindMemberByName(const String_140066B50& tName)
    {
        MemberIterator_140066420 tMember = MemberBegin();
        for (; tMember != MemberEnd(); ++tMember)
            if (sub_0000000140066B50(&tName, &tMember->tName))
                break;
        return tMember;
    }

    MemberIterator_140066420 FindMember(const char* pName);
};

// GenericValue::FindMember(const Ch*): finds the member with the given name, or returns the end of the members.
// 0x0000000140066420
MemberIterator_140066420 Object_140066420::FindMember(const char* pName)
{
    String_140066B50 tName = {};
    tName.wFlags = 0x405;
    tName.nPointer = (tName.nPointer & 0xFFFF000000000000ull) | (unsigned long long)pName;
    tName.nLength = (unsigned int)strlen(pName);
    return FindMemberByName(tName);
}
