unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs a field writer: it takes the field number, the value and the output position, and returns the new position
unsigned char* sub_0000000140711FE0(int nField, long long nValue, unsigned char* pTarget);   // 0x0000000140711FE0
// iblis: differs a field writer: it takes the field number, the value and the output position, and returns the new position

struct Unknown_1411BD720
{
    void* p00;
    unsigned long long nSize;   // 0x08
};

struct Metadata_1411BD720
{
    Unknown_1411BD720* pUnknown;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

// A message with a 64-bit field 1 and a 64-bit field 2.
struct Message_1411BD720
{
    void* pVtbl;
    Metadata_1411BD720 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    unsigned long long nValue;      // 0x18
    long long nOther;               // 0x20

    bool HasValue() const { return (nHasBits & 1) != 0; }
    bool HasOther() const { return ((nHasBits >> 1) & 1) != 0; }
    unsigned char* Serialize(unsigned char* pTarget);
};

// Writes the fields that are set, then any unknown fields.
// 0x00000001411BD720
unsigned char* Message_1411BD720::Serialize(unsigned char* pTarget)
{
    if (HasValue())
        pTarget = sub_0000000140713C40(1, nValue, pTarget);
    if (HasOther())
        pTarget = sub_0000000140711FE0(2, nOther, pTarget);
    if (tMetadata.pUnknown && tMetadata.pUnknown->nSize != 0)
        return tMetadata.Get(pTarget);
    return pTarget;
}
