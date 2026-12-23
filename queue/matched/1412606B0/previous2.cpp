// Writes the message's one sub-message field when it is set, then any unknown fields it carries.
struct Node_00000001412606B0
{
    void* p0;
    void* p8;
};

struct Metadata_00000001412606B0
{
    Node_00000001412606B0* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Deletable_000000014125F150;
extern Deletable_000000014125F150* GetStateResponse_default_instance_;   // 0x0000000141E101C8

struct Deletable_000000014125F150
{
    void* pVtbl;
    Metadata_00000001412606B0 tMetadata;   // 0x08
    unsigned char nHasBits;   // 0x10
    Deletable_000000014125F150* pField;   // 0x18

    unsigned char* Serialize(unsigned char* pTarget);
    const Deletable_000000014125F150& Field() const { return pField ? *pField : *GetStateResponse_default_instance_->pField; }
};


unsigned char* sub_00000001412619B0(Deletable_000000014125F150* pThis, const Deletable_000000014125F150& tField, unsigned char* pTarget);   // 0x00000001412619B0

// 0x00000001412606B0
unsigned char* Deletable_000000014125F150::Serialize(unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (nHasBits & 1)
    {
        const Deletable_000000014125F150& tField = Field();
        pOut = sub_00000001412619B0(this, tField, pOut);
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
    {
        pOut = tMetadata.Get(pOut);
    }
    return pOut;
}
