struct Metadata_1411BDE60
{
    void* p00;
    void* pUnknownFields;                   // 0x08
};

struct SubMessage_1411BDE60;

struct Message_1411BDE60
{
    void* pVtbl;                            // 0x00
    Metadata_1411BDE60* pMetadata;                 // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    SubMessage_1411BDE60* pSub;                    // 0x18
};

extern Message_1411BDE60* g_0000000141E0FB40;   // 0x0000000141E0FB40
unsigned char* sub_000000014118E0E0(int nField, SubMessage_1411BDE60* pSub, unsigned char* pTarget, void* pStream);   // 0x000000014118E0E0
unsigned char* sub_0000000140A6CCA0(Metadata_1411BDE60** ppMetadata, unsigned char* pTarget, void* pStream);   // 0x0000000140A6CCA0

// Serializes a message with one optional sub-message field (field 1) to the buffer, then its unknown fields;
// returns the new end of the buffer.
// 0x00000001411BDE60
unsigned char* sub_00000001411BDE60(Message_1411BDE60* pMessage, unsigned char* pTarget, void* pStream)
{
    if (pMessage->nHasBits & 1)
    {
        SubMessage_1411BDE60* pSub = pMessage->pSub;
        if (!pSub)
            pSub = g_0000000141E0FB40->pSub;
        unsigned char* pNext = sub_000000014118E0E0(1, pSub, pTarget, pStream);
        pTarget = pNext;
    }
    Metadata_1411BDE60* pMetadata = pMessage->pMetadata;
    if (pMetadata && pMetadata->pUnknownFields)
        return sub_0000000140A6CCA0(&pMessage->pMetadata, pTarget, pStream);
    return pTarget;
}
