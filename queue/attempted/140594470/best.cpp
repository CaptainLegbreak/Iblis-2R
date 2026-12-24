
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
    bool IsString() const { return (wFlags >> 10) & 1; }
    unsigned short IsInline() const { return wFlags & 0x1000; }
    unsigned int GetLength() const { return IsInline() ? 13 - nInlineSpare : nLength; }
    const char* GetData() const { return IsInline() ? aInline : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
};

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
    explicit ConstMemberIterator_140066420(const Member_140066420* p) : pMember(p) {}
    bool operator!=(ConstMemberIterator_140066420 tOther) const { return pMember != tOther.pMember; }
    const Member_140066420* operator->() const { return pMember; }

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
    ConstMemberIterator_140066420 ConstEnd() const;
    ConstMemberIterator_140066420 ConstFind(const char* pName) const;
    MemberIterator_140066420 MemberEnd() const { return MemberIterator_140066420(GetMembers() + nCount); }

    MemberIterator_140066420 FindMemberByName(const String_140066B50& tName)
    {
        MemberIterator_140066420 tMember = MemberBegin();
        for (; tMember != MemberEnd(); ++tMember)
            if (sub_0000000140066B50(&tName, &tMember->tName))
                break;
        return tMember;
    }

    __declspec(noinline) MemberIterator_140066420 FindMember(const char* pName);
};

// Finds the member with the given name, or returns the end of the members.
// 0x0000000140066420
MemberIterator_140066420 Object_140066420::FindMember(const char* pName)
{
    String_140066B50 tName = {};
    tName.wFlags = 0x405;
    tName.nPointer = (tName.nPointer & 0xFFFF000000000000ull) | (unsigned long long)pName;
    tName.nLength = (unsigned int)strlen(pName);
    return FindMemberByName(tName);
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 0x9A-character buffer of its own.
struct String_140064800
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];             // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    ~String_140064800()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

inline ConstMemberIterator_140066420 Object_140066420::ConstEnd() const { return ConstMemberIterator_140066420(GetMembers() + nCount); }
inline ConstMemberIterator_140066420 Object_140066420::ConstFind(const char* pName) const { return const_cast<Object_140066420&>(*this).FindMember(pName); }

// Reads a string member into pOut; when it is missing or not a string, clears pOut unless bKeep is set.
// 0x0000000140594470
bool sub_0000000140594470(Object_140066420* pObject, const char* pName, String_14007A040* pOut, int bKeep)
{
    ConstMemberIterator_140066420 tFound = pObject->ConstFind(pName);
    if (tFound != pObject->ConstEnd() && tFound->tValue.IsString())
    {
        String_000000014005D040 tValue((String_000000014005D040&&)String_140064800(tFound->tValue.GetData()));
        pOut->MoveFrom((String_14007A040&)tValue);
        return true;
    }
    if (!bKeep)
        sub_00000001400648B0(pOut, nullptr, 0);
    return false;
}
