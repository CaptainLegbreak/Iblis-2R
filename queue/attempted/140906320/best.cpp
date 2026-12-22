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

    double GetDouble() const;   // 0x00000001400DC530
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

// A JSON value handed around by reference.
struct JsonRef_140906320
{
    JsonObject* pObject;

    JsonRef_140906320(JsonObject* p) : pObject(p) {}
    JsonRef_140906320(const JsonRef_140906320& other) : pObject(other.pObject) {}
};

struct Settings_140906320;
Settings_140906320* sub_00000001409080D0(void* pFirst, void* pSecond, void* pThird, JsonRef_140906320 tJson);   // 0x00000001409080D0
void sub_0000000140906400(Settings_140906320* pSettings, JsonRef_140906320 tJson);   // 0x0000000140906400
struct Outline_140906A50;
void sub_0000000140906A50(Outline_140906A50* pOutline, JsonRef_140906320 tJson);   // 0x0000000140906A50

// Loads the base settings, then the "fresnelEffectSettings" and "outlineEffectSettings" members when present.
// 0x0000000140906320
void sub_0000000140906320(void* pFirst, void* pSecond, void* pThird, JsonRef_140906320 tJson)
{
    Settings_140906320* pSettings = sub_00000001409080D0(pFirst, pSecond, pThird, tJson);
    JsonMember* pIt;
    JsonMember* pFound = *sub_0000000140069470(tJson.pObject, &pIt, "fresnelEffectSettings");
    if (pFound != (JsonMember*)(tJson.pObject->nMembers & 0xFFFFFFFFFFFFull) + tJson.pObject->nSize)
        sub_0000000140906400(pSettings, JsonRef_140906320((JsonObject*)&pFound->value));
    pFound = *sub_0000000140069470(tJson.pObject, &pIt, "outlineEffectSettings");
    if (pFound != (JsonMember*)(tJson.pObject->nMembers & 0xFFFFFFFFFFFFull) + tJson.pObject->nSize)
        sub_0000000140906A50((Outline_140906A50*)((char*)pSettings + 0x54), JsonRef_140906320((JsonObject*)&pFound->value));
}
