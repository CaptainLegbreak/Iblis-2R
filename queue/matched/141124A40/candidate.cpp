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

int sub_00000001411295A0(void* pMessage);   // 0x00000001411295A0
int MessageSize_141109CA0(void* pMessage);   // 0x0000000141109CA0
int MessageSize_141129B20(void* pMessage);   // 0x0000000141129B20

struct Message_141124460;
extern Message_141124460* SendInvitationOptions_default_instance_;   // 0x0000000141D207D0

struct Message_141124A40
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
// 0x0000000141124A40
int Message_141124A40::ByteSize()
{
    int nTotal = 0;
    if (aHasBits[0] & 0xFF)
    {
        if (has_a())
            nTotal += 1 + sub_00000001411295A0(pA ? pA : reinterpret_cast<const Message_141124A40*>(SendInvitationOptions_default_instance_)->pA);
        unsigned int nHasBits = aHasBits[0];
        const Message_141124A40* pDefault = reinterpret_cast<const Message_141124A40*>(SendInvitationOptions_default_instance_);
        if (static_cast<unsigned char>(nHasBits >> 1) & 1)
        {
            nTotal += 1 + MessageSize_141109CA0(pB ? pB : pDefault->pB);
            nHasBits = aHasBits[0];
        }
        if (static_cast<unsigned char>(nHasBits >> 2) & 1)
            nTotal += 1 + MessageSize_141129B20(pC ? pC : pDefault->pC);
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += Size(reinterpret_cast<Unknown_1406DCD20**>(&tMetadata.pNode));
    nCachedSize = nTotal;
    return nTotal;
}
