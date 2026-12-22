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

    bool IsString() const { return (flags >> 10) & 1; }
    const char* GetString() const { return (flags & 0x1000) ? (const char*)this : (const char*)(*(const unsigned long long*)pad08 & 0xFFFFFFFFFFFFull); }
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

JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140069470

struct It
{
    JsonMember* p;
    It() {}
    explicit It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    JsonMember* operator->() const { return p; }
};
__forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }

static inline unsigned char Lower(unsigned char c) { return (unsigned char)(c - 'A') <= 25 ? c + 32 : c; }
static inline unsigned int HashText(const char* szText, unsigned int nHash)
{
    return *szText ? sub_00000001400DD590(szText + 1, (nHash ^ Lower(*szText)) * 0x1000193) : nHash;
}

struct Hash
{
    unsigned int nValue;
    Hash() : nValue(0x811C9DC5) {}
    explicit Hash(const char* szText) : nValue(0x811C9DC5) { nValue = HashText(szText, nValue); }
    Hash(const Hash& o) : nValue(o.nValue) {}
};
__forceinline It Find(JsonObject* pObject, const void* szName)
{
    JsonMember* pSlot;
    return It(*FindMember(pObject, &pSlot, szName));
}
// 0x0000000140603470
bool sub_0000000140603470(JsonObject** ppObject, const void* pName, unsigned int* pHash)
{
    It tFound = Find(*ppObject, pName);
    if (!(tFound == MemberEnd(*ppObject)) && tFound->value.IsString())
    {
        *pHash = Hash(tFound->value.GetString()).nValue;
        return true;
    }
    return false;
}
