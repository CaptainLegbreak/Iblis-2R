// Loads a "bounds" object (its "min" and "max" vectors) from the JSON object and, when present, sets the entity's
// bounds component: both the current and the original box get the same min and max.
struct JsonValue{unsigned long long data,flags;};struct JsonMember{JsonValue name,value;};struct JsonObject{unsigned count,capacity;unsigned long long members;};
JsonMember** sub_0000000140069470(JsonObject*,JsonMember**,const void*); // 0x0000000140069470

struct alignas(16) Vector4_14082AFE0
{
    float x, y, z, w;
};
void sub_0000000140834580(JsonValue** ppValue, const char* szName, Vector4_14082AFE0* pOut);   // 0x0000000140834580

#pragma pack(push, 4)
struct Box_14082AFE0
{
    Vector4_14082AFE0 vMin;                // 0x00
    Vector4_14082AFE0 vMax;                // 0x10
};
struct Bounds_14082AFE0
{
    Box_14082AFE0 tCurrent;                 // 0x00
    Box_14082AFE0 tOriginal;                // 0x20
};
#pragma pack(pop)
struct Table_140556B90;
Table_140556B90* sub_000000014058DDA0(void* pSource);   // 0x000000014058DDA0
// iblis: differs the registry's sub_000000014058DDA0 as a free function; it returns the pool's address either way
Bounds_14082AFE0* sub_0000000140556C20(Table_140556B90* pTable, void* pSource, unsigned int nHandle);   // 0x0000000140556C20
// iblis: differs this unit's component type for the pool's record

inline JsonMember* FindMember_14082AFE0(JsonObject** ppObject, const char* szName)
{
    JsonMember* pOutput;
    return *sub_0000000140069470(*ppObject, &pOutput, szName);
}

// 0x000000014082AFE0
void sub_000000014082AFE0(void* pRegistry, unsigned int nEntity, void* pUnused, JsonObject** ppJson)
{
    JsonMember* pAt = FindMember_14082AFE0(ppJson, "bounds");
    if (pAt != (JsonMember*)((*ppJson)->members & 0xffffffffffffULL) + (*ppJson)->count && (unsigned short)(pAt->value.flags >> 48) == 3)
    {
        JsonValue* pValue = &pAt->value;
        Vector4_14082AFE0 vMin;
        {
            JsonValue* pReader = pValue;
            sub_0000000140834580(&pReader, "min", &vMin);
        }
        Vector4_14082AFE0 vMax;
        {
            JsonValue* pReader = pValue;
            sub_0000000140834580(&pReader, "max", &vMax);
        }
        Bounds_14082AFE0* pBounds = sub_0000000140556C20(sub_000000014058DDA0(pRegistry), pRegistry, nEntity);
        pBounds->tCurrent.vMin = vMin;
        pBounds->tCurrent.vMax = vMax;
        pBounds->tOriginal.vMin = vMin;
        pBounds->tOriginal.vMax = vMax;
    }
}
