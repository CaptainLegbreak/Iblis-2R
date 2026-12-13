unsigned char* sub_000000014071CC80(int nField, bool bValue, unsigned char* pTarget);   // 0x000000014071CC80

struct UnknownFields_1411A8780
{
    void* p00;                      // 0x00
    long long nCount;               // 0x08
};

struct Metadata_1411A8780
{
    UnknownFields_1411A8780* pUnknownFields;
};

unsigned char* sub_0000000140A6CCA0(Metadata_1411A8780* pMetadata, unsigned char* pTarget);   // 0x0000000140A6CCA0

struct Message_1411A8780
{
    void* pVtbl;                    // 0x00
    Metadata_1411A8780 tMetadata;   // 0x08
    unsigned aHasBits[1];           // 0x10
    int nCachedSize;                // 0x14
    bool bField1;                   // 0x18
    bool bField2;                   // 0x19
};

// 0x00000001411A8780
// Writes field 1 (bool) and field 2 (bool) when set, then any unknown fields; returns the new end.
unsigned char* sub_00000001411A8780(Message_1411A8780* pMessage, unsigned char* pTarget)
{
    if (pMessage->aHasBits[0] & 1u)
        pTarget = sub_000000014071CC80(1, pMessage->bField1, pTarget);
    if (pMessage->aHasBits[0] & 2u)
        pTarget = sub_000000014071CC80(2, pMessage->bField2, pTarget);
    if (pMessage->tMetadata.pUnknownFields && pMessage->tMetadata.pUnknownFields->nCount)
        return sub_0000000140A6CCA0(&pMessage->tMetadata, pTarget);
    return pTarget;
}
