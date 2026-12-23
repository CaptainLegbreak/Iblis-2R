struct sub_000000014122C650Res;

struct UnknownFields_1412A5D60
{
    char pad00[0x08];
    void* pFields;                          // 0x08
};

struct uint8;
struct string;
uint8* sub_0000000140713C40(int field_number, const string& value, uint8* target);   // 0x0000000140713C40
sub_000000014122C650Res* sub_0000000140711FE0(int nField, void* pValue, sub_000000014122C650Res* pTarget);   // 0x0000000140711FE0
sub_000000014122C650Res* Serialize(void* pExtensions, int nStart, int nEnd, sub_000000014122C650Res* pTarget);   // 0x0000000140AB2E30
sub_000000014122C650Res* Get(UnknownFields_1412A5D60** ppMetadata, sub_000000014122C650Res* pTarget);   // 0x0000000140A6CCA0

struct Message_1412A5D60
{
    char pad00[0x08];
    char tExtensions[0x28];                 // 0x08
    UnknownFields_1412A5D60* pMetadata;     // 0x30
    unsigned int nHasBits;                  // 0x38
    void* pFirst;                           // 0x40
    void* pSecond;                          // 0x48

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes the two optional fields, the extensions in [100, 10000) and any unknown fields.
// 0x00000001412A5D60
sub_000000014122C650Res* sub_00000001412A5D60(Message_1412A5D60* pThis, sub_000000014122C650Res* pTarget)
{
    if (pThis->HasBit(0))
    {
        pTarget = ((sub_000000014122C650Res*)sub_0000000140713C40(1, *(const string*)pThis->pFirst, (uint8*)pTarget));
    }
    if (pThis->HasBit(1))
    {
        pTarget = sub_0000000140711FE0(2, pThis->pSecond, pTarget);
    }
    pTarget = Serialize(pThis->tExtensions, 100, 10000, pTarget);
    UnknownFields_1412A5D60* pFields = pThis->pMetadata;
    if (pFields && pFields->pFields)
    {
        return Get(&pThis->pMetadata, pTarget);
    }
    return pTarget;
}
