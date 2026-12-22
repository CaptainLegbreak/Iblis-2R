// Writes the message's one sub-message field when it is set, then any unknown fields it carries.
struct Node_00000001412513B0
{
    void* p0;
    void* p8;
};

struct Metadata_00000001412513B0
{
    Node_00000001412513B0* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Deletable_00000001412507B0
{
    void* pVtbl;
    Metadata_00000001412513B0 tMetadata;   // 0x08
    unsigned char nHasBits;   // 0x10
    Deletable_00000001412507B0* pField;   // 0x18

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Deletable_00000001412507B0* UnsubscribeRequest_default_instance_;   // 0x0000000141E10128

unsigned char* sub_0000000141252010(Deletable_00000001412507B0* pThis, Deletable_00000001412507B0* pField, unsigned char* pTarget);   // 0x0000000141252010

// 0x00000001412513B0
unsigned char* Deletable_00000001412507B0::Serialize(unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (nHasBits & 1)
    {
        Deletable_00000001412507B0* pMessage = pField ? pField : UnsubscribeRequest_default_instance_->pField;
        pOut = sub_0000000141252010(this, pMessage, pOut);
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
    {
        pOut = tMetadata.Get(pOut);
    }
    return pOut;
}
