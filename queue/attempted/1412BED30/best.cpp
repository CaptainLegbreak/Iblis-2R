unsigned char* sub_000000014071CC80(int nField, bool bValue, unsigned char* pTarget);   // 0x000000014071CC80
unsigned char* sub_0000000140A6CCA0(void* pMetadata, unsigned char* pTarget);   // 0x0000000140A6CCA0

struct Metadata_00000001412BED30
{
    void* p00;
    void* pUnknown;                          // 0x08
};

struct Msg_00000001412BED30
{
    const void* pVtbl;                       // 0x00
    Metadata_00000001412BED30* pMetadata;    // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    bool bField1;                            // 0x18
    bool bField2;                            // 0x19
    bool bField3;                            // 0x1A
};

// Serializes three optional bool fields, then any unknown fields.
// 0x00000001412BED30
unsigned char* sub_00000001412BED30(Msg_00000001412BED30* pThis, unsigned char* pTarget)
{
    if (pThis->nHasBits & 1)
        pTarget = sub_000000014071CC80(1, pThis->bField1, pTarget);
    if (pThis->nHasBits & 2)
        pTarget = sub_000000014071CC80(2, pThis->bField2, pTarget);
    if (pThis->nHasBits & 4)
        pTarget = sub_000000014071CC80(3, pThis->bField3, pTarget);
    if (pThis->pMetadata && pThis->pMetadata->pUnknown)
        return sub_0000000140A6CCA0(&pThis->pMetadata, pTarget);
    return pTarget;
}
