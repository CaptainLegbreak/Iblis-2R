// Writes the message's one sub-message field when it is set, then any unknown fields it carries.
struct Node_000000014125FE10
{
    void* p0;
    void* p8;
};

struct Metadata_000000014125FE10
{
    Node_000000014125FE10* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Deletable_000000014125F150
{
    void* pVtbl;
    Metadata_000000014125FE10 tMetadata;   // 0x08
    unsigned char nHasBits;   // 0x10
    Deletable_000000014125F150* pField;   // 0x18

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Deletable_000000014125F150* SubscribeResponse_default_instance_;   // 0x0000000141E101C0

unsigned char* sub_00000001412619B0(Deletable_000000014125F150* pThis, Deletable_000000014125F150* pField, unsigned char* pTarget);   // 0x00000001412619B0

// 0x000000014125FE10
unsigned char* Deletable_000000014125F150::Serialize(unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (nHasBits & 1)
    {
        Deletable_000000014125F150* pMessage = pField ? pField : SubscribeResponse_default_instance_->pField;
        pOut = sub_00000001412619B0(this, pMessage, pOut);
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
    {
        pOut = tMetadata.Get(pOut);
    }
    return pOut;
}
