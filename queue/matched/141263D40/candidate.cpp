struct Node_1412204D0
{
    void* p0;
    void* p8;
};

struct Unknown_14074CA20;
int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

struct Metadata_1412204D0
{
    Node_1412204D0* pNode;
};

int MessageSize_14118E1C0(void* pMessage);   // 0x000000014118E1C0
int sub_00000001411ADC60(void* pMessage);   // 0x00000001411ADC60
int sub_0000000141266710(void* pMessage);   // 0x0000000141266710

struct Deletable_0000000141262E60;
extern Deletable_0000000141262E60* ChannelStateChangedNotification_default_instance_;   // 0x0000000141E10208

struct Message_141263D40
{
    void* pVtbl;
    Metadata_1412204D0 tMetadata;           // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pA;
    void* pB;
    void* pC;

    bool has_a() const { return aHasBits[0] & 1; }
    int ByteSize();
};

// Lite message size: one tag byte plus the framed size of each of the three sub-messages present, then any unknown
// fields; caches the total.
// 0x0000000141263D40
int Message_141263D40::ByteSize()
{
    int nTotal = 0;
    if (aHasBits[0] & 0xFF)
    {
        const Message_141263D40* pDefault = reinterpret_cast<const Message_141263D40*>(ChannelStateChangedNotification_default_instance_);
        if (has_a())
            nTotal += 1 + MessageSize_14118E1C0(pA ? pA : pDefault->pA);
        unsigned int nHasBits = aHasBits[0];
        if (static_cast<unsigned char>(nHasBits >> 1) & 1)
        {
            nTotal += 1 + sub_00000001411ADC60(pB ? pB : pDefault->pB);
            nHasBits = aHasBits[0];
            pDefault = reinterpret_cast<const Message_141263D40*>(ChannelStateChangedNotification_default_instance_);
        }
        if (static_cast<unsigned char>(nHasBits >> 2) & 1)
            nTotal += 1 + sub_0000000141266710(pC ? pC : pDefault->pC);
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += Size(reinterpret_cast<Unknown_14074CA20**>(&tMetadata.pNode));
    nCachedSize = nTotal;
    return nTotal;
}
