struct JsonMember;
// A RapidJSON value: 16 bytes, the top 16 bits of its second word are flags.
struct JsonValue
{
    union { unsigned int nUint; char aShort[14]; };   // 0x00
    unsigned short nFlags;                  // 0x0E

    bool IsString() const { return (nFlags >> 10) & 1; }
    const char* GetString() const { return (nFlags & 0x1000) ? aShort : (const char*)(*reinterpret_cast<const unsigned long long*>(aShort + 8) & 0xFFFFFFFFFFFFull); }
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
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140069470

struct It
{
    JsonMember* p;
    It() {}
    explicit It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator!=(It o) const { return p != o.p; }
    bool operator==(const It& o) const { return p == o.p; }
    JsonMember* operator->() const { return p; }
};

__forceinline It Find(JsonObject* const& pObject, const char* szName)
{
    It tOut;
    return It(*(It*)FindMember(pObject, &tOut.p, szName));
}
__forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }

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
// A string with a buffer for 154 characters.
struct LongString : StringHead
{
    char aBuffer[155];                      // 0x18

    LongString(const char* szText);   // 0x0000000140069D50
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
struct String_140035890;
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// Reads the text called szName into a string and gives true. When there is none it gives false, and empties the string unless it is to be kept.
// 0x00000001405ED770
bool sub_00000001405ED770(JsonObject** ppObject, const char* szName, String_140088E90* pResult, int bKeep)
{
    It tMember = Find(*ppObject, szName);
    if (tMember != MemberEnd(*ppObject) && tMember->value.IsString())
    {
        String_000000014005D060 tText(static_cast<StringHead&&>(LongString(tMember->value.GetString())));
        pResult->MoveFrom(reinterpret_cast<String_140088E90&>(tText));
        return true;
    }
    if (!bKeep)
        sub_0000000140069E00(reinterpret_cast<String_140035890*>(pResult), nullptr, 0);
    return false;
}
