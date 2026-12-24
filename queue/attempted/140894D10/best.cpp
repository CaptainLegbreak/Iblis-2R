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

    double GetDouble() const;   // 0x00000001400C4D20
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

JsonMember** sub_0000000140066420(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140066420

// A JSON value handed around by reference.
struct JsonRef_140894D10
{
    JsonObject* pObject;

    JsonRef_140894D10(JsonObject* p) : pObject(p) {}
    JsonRef_140894D10(const JsonRef_140894D10& other) : pObject(other.pObject) {}
};

struct Settings_140894D10;
Settings_140894D10* sub_0000000140896AB0(void* pFirst, void* pSecond, void* pThird, JsonRef_140894D10 tJson);   // 0x0000000140896AB0
void sub_0000000140894DF0(Settings_140894D10* pSettings, JsonRef_140894D10 tJson);   // 0x0000000140894DF0
struct Outline_140895440;
void sub_0000000140895440(Outline_140895440* pOutline, JsonRef_140894D10 tJson);   // 0x0000000140895440

// Loads the base settings, then the "fresnelEffectSettings" and "outlineEffectSettings" members when present.
// 0x0000000140894D10
void sub_0000000140894D10(void* pFirst, void* pSecond, void* pThird, JsonRef_140894D10 tJson)
{
    Settings_140894D10* pSettings = sub_0000000140896AB0(pFirst, pSecond, pThird, tJson);
    JsonMember* pIt;
    JsonMember* pFound = *sub_0000000140066420(tJson.pObject, &pIt, "fresnelEffectSettings");
    if (pFound != (JsonMember*)(tJson.pObject->nMembers & 0xFFFFFFFFFFFFull) + tJson.pObject->nSize)
        sub_0000000140894DF0(pSettings, JsonRef_140894D10((JsonObject*)&pFound->value));
    pFound = *sub_0000000140066420(tJson.pObject, &pIt, "outlineEffectSettings");
    if (pFound != (JsonMember*)(tJson.pObject->nMembers & 0xFFFFFFFFFFFFull) + tJson.pObject->nSize)
        sub_0000000140895440((Outline_140895440*)((char*)pSettings + 0x54), JsonRef_140894D10((JsonObject*)&pFound->value));
}
