// iblis: std:c++17
#include <cstring>
#include <new>
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline bool IsString() const { return (nFlags & 0x400) != 0; }
    // A short text stands in the value itself, a long one behind the pointer.
    __forceinline const char* GetString() const { return nFlags & 0x1000 ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08
};
struct It
{
    JsonMember* p;

    It() {}
    It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(It o) const { return p != o.p; }
    JsonMember* operator->() const { return p; }
};
static __forceinline It MemberEnd(JsonObject* pObject) { return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }
#pragma intrinsic(strlen)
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

    unsigned short IsInline() const { return wFlags & 0x1000; }
    unsigned int GetLength() const { return IsInline() ? 13 - nInlineSpare : nLength; }
    const char* GetData() const { return IsInline() ? aInline : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
};
// The verified bodies of 0x0000000140066B50 and 0x0000000140066420, here because the caller was compiled knowing them (LTCG).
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
class ConstMemberIterator_140066420;
class MemberIterator_140066420
{
public:
    explicit MemberIterator_140066420(JsonMember* p) : pMember(p) {}
    MemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    MemberIterator_140066420& operator++() { ++pMember; return *this; }
    bool operator!=(ConstMemberIterator_140066420 tOther) const;
    JsonMember* operator->() const { return pMember; }

    JsonMember* pMember;
};
class ConstMemberIterator_140066420
{
public:
    ConstMemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    const JsonMember* pMember;
};
inline bool MemberIterator_140066420::operator!=(ConstMemberIterator_140066420 tOther) const { return pMember != tOther.pMember; }
static __forceinline JsonMember* GetMembers(JsonObject* pObject) { return (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull); }
static __forceinline void FindMemberByName(JsonObject* pObject, void* pOut, const String_140066B50& tName)
{
    MemberIterator_140066420& tMember = *new (pOut) MemberIterator_140066420(GetMembers(pObject));
    for (; tMember != MemberIterator_140066420(GetMembers(pObject) + pObject->nSize); ++tMember)
        if (sub_0000000140066B50(&tName, reinterpret_cast<const String_140066B50*>(&tMember->name)))
            break;
}
// Finds the member with the given name, or returns the end of the members.
// 0x0000000140066420
static __declspec(noinline) JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName)
// iblis: differs the member function with the address of its result written out
{
    String_140066B50 tName = {};
    tName.wFlags = 0x405;
    tName.nPointer = (tName.nPointer & 0xFFFF000000000000ull) | (unsigned long long)szName;
    tName.nLength = (unsigned int)strlen(static_cast<const char*>(szName));
    FindMemberByName(pObject, ppOut, tName);
    return ppOut;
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
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
// A text with room for 2047 characters of its own; the capacity's top bit marks that room.
struct Text_140478840
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x800];                    // 0x18

    __forceinline Text_140478840(const char* pText)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
        unsigned long long nLength;
        if (*pText)
        {
            nLength = strlen(pText);
            nCapacity = 0x7FF;
            reinterpret_cast<String_1400357E0*>(this)->reserve(nLength);
            if (nLength)
                memcpy(pData, pText, nLength);
        }
        else
        {
            nLength = 0;
            nCapacity = 0x7FF;
            reinterpret_cast<String_1400357E0*>(this)->reserve(0);
        }
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline ~Text_140478840()
    {
        if (!bNotOwned)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
// The same with a buffer of 16 characters.
struct ShortText_140478840
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline ShortText_140478840(Text_140478840&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.nSize = 0;
            other.pData = other.aBuffer;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
        {
            sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), other.pData, other.nSize);
        }
    }
    __forceinline ~ShortText_140478840()
    {
        if (!bNotOwned)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
__forceinline ShortText_140478840 GetText(const JsonValue* pValue)
{
    return ShortText_140478840(Text_140478840(pValue->GetString()));
}
__forceinline void Assign(void* pOut, ShortText_140478840&& tText)
{
    static_cast<String_14007A040*>(pOut)->MoveFrom(reinterpret_cast<String_14007A040&>(tText));
}
// Reads a text member; without one the text is empty and the answer is false.
// 0x0000000140478840
bool sub_0000000140478840(JsonObject* pObject, const char* szName, String_1400357E0* pOut)
{
    It tOut;
    const It it = *reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName));
    if (it == MemberEnd(pObject) || !it->value.IsString())
    {
        pOut->assign(0, 0);
        return false;
    }
    Assign(pOut, GetText(&it->value));
    return true;
}
