struct Node_14119BC60
{
    void* p0;
    void* p8;
};

struct Unknown_1406DCD20;
int Size(Unknown_1406DCD20** ppUnknown);   // 0x00000001409F32A0

struct Metadata_14119BC60
{
    Node_14119BC60* pNode;
};

int MessageSize_141109CA0(void* pMessage);   // 0x0000000141109CA0
int sub_00000001411295A0(void* pMessage);   // 0x00000001411295A0
int sub_00000001411E1D70(void* pMessage);   // 0x00000001411E1D70

struct Deletable_00000001411DE4C0;
extern Deletable_00000001411DE4C0* ChannelStateChangedNotification_default_instance_;   // 0x0000000141D20FF0

struct Message_1411DF3A0
{
    void* pVtbl;
    Metadata_14119BC60 tMetadata;           // 0x08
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
// 0x00000001411DF3A0
int Message_1411DF3A0::ByteSize()
{
    int nTotal = 0;
    if (aHasBits[0] & 0xFF)
    {
        const Message_1411DF3A0* pDefault = reinterpret_cast<const Message_1411DF3A0*>(ChannelStateChangedNotification_default_instance_);
        if (has_a())
            nTotal += 1 + MessageSize_141109CA0(pA ? pA : pDefault->pA);
        unsigned int nHasBits = aHasBits[0];
        if (static_cast<unsigned char>(nHasBits >> 1) & 1)
        {
            nTotal += 1 + sub_00000001411295A0(pB ? pB : pDefault->pB);
            nHasBits = aHasBits[0];
            pDefault = reinterpret_cast<const Message_1411DF3A0*>(ChannelStateChangedNotification_default_instance_);
        }
        if (static_cast<unsigned char>(nHasBits >> 2) & 1)
            nTotal += 1 + sub_00000001411E1D70(pC ? pC : pDefault->pC);
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += Size(reinterpret_cast<Unknown_1406DCD20**>(&tMetadata.pNode));
    nCachedSize = nTotal;
    return nTotal;
}
