unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40
unsigned char* sub_000000014071CC80(int nField, bool bValue, unsigned char* pTarget);   // 0x000000014071CC80

struct Unknown_14081ABE0
{
    void* p00;
    unsigned long long nSize;   // 0x08
};

struct Metadata_14081ABE0
{
    Unknown_14081ABE0* pUnknown;
    unsigned char* WriteTo(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

// A message with a 64-bit field 1 and a bool field 2.
struct Message_14081ABE0
{
    void* pVtbl;
    Metadata_14081ABE0 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    unsigned long long nValue;      // 0x18
    bool bFlag;                     // 0x20

    bool HasValue() const { return (nHasBits & 1) != 0; }
    bool HasFlag() const { return ((nHasBits >> 1) & 1) != 0; }
    unsigned char* Serialize(unsigned char* pTarget) const;
};

// Writes the fields that are set, then any unknown fields.
// 0x000000014081ABE0
unsigned char* Message_14081ABE0::Serialize(unsigned char* pTarget) const
{
    if (nHasBits & 1)
        pTarget = sub_0000000140713C40(1, nValue, pTarget);
    if (HasFlag())
        pTarget = sub_000000014071CC80(2, bFlag, pTarget);
    if (!tMetadata.pUnknown || tMetadata.pUnknown->nSize == 0)
        return pTarget;
    return tMetadata.WriteTo(pTarget);
}
