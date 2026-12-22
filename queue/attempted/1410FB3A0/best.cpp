// Reads a string member of a JSON object into the output string; a missing or non-string member clears it.
#include <cstring>
struct JsonValue{unsigned long long data,flags;};struct JsonMember{JsonValue name,value;};struct JsonObject{unsigned count,capacity;unsigned long long members;};
struct MemberIterator_1410FB3A0
{
    JsonMember* p;
    MemberIterator_1410FB3A0(JsonMember* pMember) : p(pMember) {}
    MemberIterator_1410FB3A0(const MemberIterator_1410FB3A0& t) : p(t.p) {}
    bool operator!=(const MemberIterator_1410FB3A0& t) const { return p != t.p; }
    JsonMember* operator->() const { return p; }
};
struct Object_1410FB3A0 : JsonObject
{
    MemberIterator_1410FB3A0 sub_0000000140069470(const void* pName); // 0x0000000140069470
    // iblis: differs FindMember as a member returning the iterator by value (through the hidden result pointer)
};
inline MemberIterator_1410FB3A0 MemberEnd_1410FB3A0(const JsonObject* pObject)
{
    return { (JsonMember*)(pObject->members & 0xFFFFFFFFFFFFull) + pObject->count };
}

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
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
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// The member's value as RapidJSON lays it out: a short string inline, else its pointer in the low 48 bits at +8;
// the type flags in the top 16 bits.
struct StrValue_1410FB3A0
{
    unsigned long long nWord0;              // 0x00
    unsigned long long nPointer;            // 0x08
    bool IsString() const { return (Flags() >> 10) & 1; }
    unsigned short Flags() const { return *(const unsigned short*)((const char*)this + 0xE); }
    const char* GetString() const
    {
        return (Flags() & 0x1000) ? (const char*)this : (const char*)(nPointer & 0xFFFFFFFFFFFFull);
    }
};
inline unsigned long long Length_1410FB3A0(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}

// 0x00000001410FB3A0
bool sub_00000001410FB3A0(JsonObject* pObject, const char* szName, String_140088E90* pOut)
{
    JsonMember* const pMember = static_cast<Object_1410FB3A0*>(pObject)->sub_0000000140069470(szName).p;
    if (pMember != MemberEnd_1410FB3A0(pObject).p && ((const StrValue_1410FB3A0*)&pMember->value)->IsString())
    {
        const StrValue_1410FB3A0* pValue = (const StrValue_1410FB3A0*)&pMember->value;
        const char* szText = pValue->GetString();
        String_140088E90 tText;
        sub_000000014005CDA0((String_140035890*)&tText, szText, Length_1410FB3A0(szText));
        pOut->MoveFrom(tText);
        if (!tText.bLocal)
        {
            char* pData = tText.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
        return true;
    }
    sub_0000000140069E00(pOut, nullptr, 0);
    return false;
}
