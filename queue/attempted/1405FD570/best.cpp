// RapidJSON (MIT) value types.
struct TypeBits_1405FD570
{
    unsigned char nLow : 6;
    unsigned char bUint : 1;
    unsigned char bHigh : 1;
};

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
    bool IsUint() const { return reinterpret_cast<const TypeBits_1405FD570*>(&flags)->bUint; }
    unsigned int GetUint() const { return n.u; }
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

struct Layers_1405FD570
{
    unsigned int nHide;         // 0x00
    unsigned int nShow;         // 0x04
};

struct OutIterator_1405FD570
{
    JsonMember* pMember;
    OutIterator_1405FD570() {}
    JsonMember** Address() { return &pMember; }
};

__forceinline JsonMember* End_1405FD570(JsonObject* pObject)
{
    return (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize;
}

// Reads the "layersToHide" and "layersToShow" masks from a JSON object, keeping the old value for any member that is
// missing or not an unsigned number.
// 0x00000001405FD570
void sub_00000001405FD570(Layers_1405FD570* pLayers, JsonObject** ppObject)
{
    JsonMember* pFound = *sub_0000000140069470(*ppObject, OutIterator_1405FD570().Address(), "layersToHide");
    if (pFound != End_1405FD570(*ppObject) && pFound->value.IsUint())
        pLayers->nHide = pFound->value.GetUint();
    pFound = *sub_0000000140069470(*ppObject, OutIterator_1405FD570().Address(), "layersToShow");
    if (pFound != End_1405FD570(*ppObject) && pFound->value.IsUint())
        pLayers->nShow = pFound->value.GetUint();
}
