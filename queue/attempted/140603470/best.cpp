// RapidJSON (MIT): the case-insensitive FNV-1a hash of a string member; false when the object has no such member or
// it is not a string.
unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590

struct JsonValue
{
    union
    {
        int i;
        unsigned int u;
        __int64 i64;
        unsigned __int64 u64;
        double d;
    } n;                        // +0x00
    char pad08[6];
    unsigned short flags;       // +0x0E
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

static inline unsigned int HashText(const char* szText, unsigned int nHash)
{
    return *szText
        ? sub_00000001400DD590(szText + 1, (nHash ^ (unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText)) * 0x1000193)
        : nHash;
}

// The value's type flags as RapidJSON tests them.
struct JsonFlags_140603470
{
    unsigned short nLow : 10;
    unsigned short bString : 1;
    unsigned short nHigh : 5;
};

// 0x0000000140603470
bool sub_0000000140603470(JsonObject** ppObject, const void* pName, unsigned int* pHash)
{
    JsonMember* pIt;
    JsonMember** ppFound = sub_0000000140069470(*ppObject, &pIt, pName);
    JsonObject* pObject = *ppObject;
    JsonMember* pFound = *ppFound;
    JsonMember* pEnd = (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize;
    if (pFound == pEnd)
        return false;
    unsigned short nFlags = pFound->value.flags;
    if (!((unsigned char)(nFlags >> 10) & 1))
        return false;
    const char* szText = (nFlags & 0x1000)
        ? (const char*)&pFound->value
        : (const char*)(*(const unsigned long long*)pFound->value.pad08 & 0xFFFFFFFFFFFFull);
    *pHash = HashText(szText, 0x811C9DC5);
    return true;
}
