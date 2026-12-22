// RapidJSON (MIT) value access.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct JsonValue
{
    union
    {
        struct
        {
            char aInline[14];
            unsigned short flags;       // +0x0E
        };
        struct
        {
            unsigned int nLength;
            unsigned int nHash;
            unsigned long long pText;   // low 48 bits
        } s;
    };

    bool IsString() const { return (flags >> 10) & 1; }
    const char* GetString() const
    {
        return (flags & 0x1000) ? aInline : (const char*)(s.pText & 0xFFFFFFFFFFFFull);
    }
};

struct JsonMember
{
    JsonValue name;             // +0x00
    JsonValue value;            // +0x10
};

struct JsonObject
{
    unsigned int nSize;                 // +0x00
    unsigned int nCapacity;             // +0x04
    unsigned long long nMembers;        // +0x08: member array in the low 48 bits, flags above
};

JsonMember** sub_0000000140069470(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140069470

__forceinline JsonValue* FindValue(JsonObject* object, const char* name)
{
    JsonMember* output;
    auto at = *sub_0000000140069470(object, &output, name);
    auto end = (JsonMember*)(object->nMembers & 0xffffffffffffULL) + object->nSize;
    return at != end ? &at->value : nullptr;
}

// A string with a 0x9A-character buffer of its own.
struct String_140069D50
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];             // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    ~String_140069D50()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// Reads a string member into pOut; when it is missing or not a string, clears pOut unless bKeep is set.
// 0x0000000140603340
bool sub_0000000140603340(JsonObject* pObject, const char* pName, String_140088E90* pOut, int bKeep)
{
    JsonValue* pValue = FindValue(pObject, pName);
    if (pValue && pValue->IsString())
    {
        String_000000014005D060 tValue((String_000000014005D060&&)String_140069D50(pValue->GetString()));
        pOut->MoveFrom((String_140088E90&)tValue);
        return true;
    }
    if (!bKeep)
        sub_0000000140069E00(pOut, nullptr, 0);
    return false;
}
