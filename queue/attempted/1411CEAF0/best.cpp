struct Metadata_1411CEAF0
{
    void* p00;
    void* pUnknownFields;                   // 0x08
};

struct SubMessage_1411CEAF0;

struct Message_1411CEAF0
{
    void* pVtbl;                            // 0x00
    Metadata_1411CEAF0* pMetadata;          // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    SubMessage_1411CEAF0* pSub;             // 0x18
};

extern Message_1411CEAF0* g_0000000141E0FBC8;   // 0x0000000141E0FBC8
int sub_00000001411CF670(SubMessage_1411CEAF0* pSub);   // 0x00000001411CF670
int sub_0000000140A6CFB0(Metadata_1411CEAF0** ppMetadata, void* pUnused, int nTotal);   // 0x0000000140A6CFB0

// ByteSize of a message with one optional sub-message field: tag byte plus the field's size when set, plus the
// unknown fields; caches the total.
// 0x00000001411CEAF0
int sub_00000001411CEAF0(Message_1411CEAF0* pMessage)
{
    int nTotal = 0;
    unsigned int nHasBits = pMessage->nHasBits;
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
        {
            SubMessage_1411CEAF0* pSub = pMessage->pSub;
            if (!pSub)
                pSub = g_0000000141E0FBC8->pSub;
            nTotal = sub_00000001411CF670(pSub) + 1;
        }
    }
    Metadata_1411CEAF0* pMetadata = pMessage->pMetadata;
    if (pMetadata && pMetadata->pUnknownFields)
        nTotal += sub_0000000140A6CFB0(&pMessage->pMetadata, 0, nTotal);
    pMessage->nCachedSize = nTotal;
    return nTotal;
}
