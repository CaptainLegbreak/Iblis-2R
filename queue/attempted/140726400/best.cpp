unsigned char* sub_0000000140711FE0(int nField, long long nValue, unsigned char* pTarget);   // 0x0000000140711FE0
unsigned char* sub_000000014071CC80(int nField, bool bValue, unsigned char* pTarget);   // 0x000000014071CC80

struct UnknownFields_140726400
{
    void* p00;                      // 0x00
    long long nCount;               // 0x08
};

struct Metadata_140726400
{
    UnknownFields_140726400* pUnknownFields;
};

unsigned char* sub_0000000140A6CCA0(Metadata_140726400* pMetadata, unsigned char* pTarget);   // 0x0000000140A6CCA0

struct Message_140726400
{
    void* pVtbl;                    // 0x00
    Metadata_140726400 tMetadata;   // 0x08
    unsigned aHasBits[1];           // 0x10
    int nCachedSize;                // 0x14
    long long nField1;              // 0x18
    bool bField2;                   // 0x20
};

// 0x0000000140726400
// Writes field 1 (varint) and field 2 (bool) when set, then any unknown fields; returns the new end.
unsigned char* sub_0000000140726400(Message_140726400* pMessage, unsigned char* pTarget)
{
    if (pMessage->aHasBits[0] & 1u)
        pTarget = sub_0000000140711FE0(1, pMessage->nField1, pTarget);
    if (pMessage->aHasBits[0] & 2u)
        pTarget = sub_000000014071CC80(2, pMessage->bField2, pTarget);
    if (pMessage->tMetadata.pUnknownFields && pMessage->tMetadata.pUnknownFields->nCount)
        return sub_0000000140A6CCA0(&pMessage->tMetadata, pTarget);
    return pTarget;
}
