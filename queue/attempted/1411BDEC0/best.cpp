struct Metadata_1411BDEC0
{
    void* p00;
    void* pUnknownFields;                   // 0x08
};

struct SubMessage_1411BDEC0;

struct Message_1411BDEC0
{
    void* pVtbl;                            // 0x00
    Metadata_1411BDEC0* pMetadata;          // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    SubMessage_1411BDEC0* pSub;             // 0x18
};

extern Message_1411BDEC0* g_0000000141E0FB40;   // 0x0000000141E0FB40
int sub_000000014118E1C0(SubMessage_1411BDEC0* pSub);   // 0x000000014118E1C0
int sub_0000000140A6CFB0(Metadata_1411BDEC0** ppMetadata, void* pUnused, int nTotal);   // 0x0000000140A6CFB0

// ByteSize of a message with one optional sub-message field: tag byte plus the field's size when set, plus the
// unknown fields; caches the total.
// 0x00000001411BDEC0
int sub_00000001411BDEC0(Message_1411BDEC0* pMessage)
{
    int nTotal = 0;
    unsigned int nHasBits = pMessage->nHasBits;
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
        {
            SubMessage_1411BDEC0* pSub = pMessage->pSub;
            if (!pSub)
                pSub = g_0000000141E0FB40->pSub;
            nTotal = sub_000000014118E1C0(pSub) + 1;
        }
    }
    Metadata_1411BDEC0* pMetadata = pMessage->pMetadata;
    if (pMetadata && pMetadata->pUnknownFields)
        nTotal += sub_0000000140A6CFB0(&pMessage->pMetadata, 0, nTotal);
    pMessage->nCachedSize = nTotal;
    return nTotal;
}
