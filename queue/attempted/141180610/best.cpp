unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs a field writer: it takes the field number, the value and the output position, and returns the new position

struct Unknown_141180610
{
    void* p00;
    unsigned long long nSize;   // 0x08
};

struct Metadata_141180610
{
    Unknown_141180610* pUnknown;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

inline unsigned char* WriteTagToArray_141180610(unsigned int nTag, unsigned char* pTarget)
{
    *pTarget = static_cast<unsigned char>(nTag);
    return pTarget + 1;
}

inline unsigned char* WriteBoolNoTagToArray_141180610(bool bValue, unsigned char* pTarget)
{
    *pTarget = bValue ? 1 : 0;
    return pTarget + 1;
}

inline unsigned char* WriteBoolToArray_141180610(bool bValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray_141180610(8, pTarget);
    return WriteBoolNoTagToArray_141180610(bValue, pTarget);
}

// A message with a repeated bool field 1 and a 64-bit field 2.
struct Message_141180610
{
    void* pVtbl;
    Metadata_141180610 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    unsigned char* pFlags;                  // 0x18
    int nFlags;                     // 0x20
    unsigned long long nValue;      // 0x28

    bool HasValue() const { return ((nHasBits >> 1) & 1) != 0; }
    unsigned char* Serialize(unsigned char* pTarget);
};

// Writes each flag of field 1 (tag and 0 or 1), field 2 when set, then any unknown fields.
// 0x0000000141180610
unsigned char* Message_141180610::Serialize(unsigned char* pTarget)
{
    for (int i = 0; i < nFlags; i++)
    {
        pTarget = WriteBoolToArray_141180610(pFlags[i] != 0, pTarget);
    }
    if (HasValue())
        pTarget = sub_0000000140713C40(2, nValue, pTarget);
    if (tMetadata.pUnknown && tMetadata.pUnknown->nSize != 0)
        return tMetadata.Get(pTarget);
    return pTarget;
}
