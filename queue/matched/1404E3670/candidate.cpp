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
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08
};
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140069470
// iblis: differs the same object, seen through the types this unit names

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

__forceinline It Find(JsonObject* pObject, It& tOut, const char* szName)
{
    FindMember(pObject, &tOut.p, szName);
    return tOut;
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

// A string with a buffer of its own for 15 characters; the capacity's top bit marks that buffer.
struct Text_1404E3DE0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline ~Text_1404E3DE0()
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
// iblis: differs the length as a plain number
struct Reader_1404E3670
{
    Text_1404E3DE0 GetText(const JsonValue& tValue);   // 0x00000001404E3DE0
    // iblis: differs a member that returns the text by value: the result's address is the second argument
};

struct Link_1404E3670 : String_140088E90
{
    char pad028[0x418 - 0x28];
    bool bIsUrl;                            // 0x418
    bool bAttachBNetId;                     // 0x419
};
struct JsonRef
{
    JsonObject* pObject;                    // 0x00
};
__forceinline void GetBool(JsonObject* pObject, It& tOut, const char* szName, bool& bValue)
{
    It tMember = Find(pObject, tOut, szName);
    if (tMember != MemberEnd(pObject))
        bValue = tMember->value.GetBool();
    else
        bValue = false;
}
__forceinline void ReadText(Reader_1404E3670* pReader, JsonObject* pObject, It& tOut, const char* szName, String_140088E90* pResult)
{
    It tUri = Find(pObject, tOut, szName);
    if (tUri != MemberEnd(pObject) && tUri->value.IsString())
        pResult->MoveFrom(reinterpret_cast<String_140088E90&>(static_cast<Text_1404E3DE0&&>(pReader->GetText(tUri->value))));
    else
        sub_0000000140069E00(reinterpret_cast<String_140035890*>(pResult), nullptr, 0);
}

// Reads a link's address and its two switches from an object's member; leaves it as it is when there is no such member.
// 0x00000001404E3670
void sub_00000001404E3670(void* pUnused, JsonObject* pObject, const char* szName, Link_1404E3670* pResult)
{
    It tOut;
    It tMember = Find(pObject, tOut, szName);
    if (tMember != MemberEnd(pObject))
    {
        JsonRef tLink;
        tLink.pObject = reinterpret_cast<JsonObject*>(&tMember->value);
        ReadText(static_cast<Reader_1404E3670*>(nullptr), tLink.pObject, tOut, "uri", pResult);
        GetBool(tLink.pObject, tOut, "isUrl", pResult->bIsUrl);
        GetBool(tLink.pObject, tOut, "attachBNetId", pResult->bAttachBNetId);
    }
}
