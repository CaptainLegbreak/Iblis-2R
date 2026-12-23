// Writes the message's optional sub-message field 1, then any unknown fields it carries.
struct Deletable_00000001412507B0;

struct Node_14122D520
{
    void* p0;
    void* p8;
};

struct Metadata_14122D520
{
    Node_14122D520* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

// non-original: LTCG dropped the callee's unused field number; passing this leaves rcx unset as the original does.
unsigned char* sub_000000014122E820(Deletable_00000001412507B0* pThis, Deletable_00000001412507B0* pField, unsigned char* pTarget);   // 0x000000014122E820
// iblis: differs the real callee takes (field number, message, target); this call site leaves the first unset

struct Message_14122D520;
extern Message_14122D520* GetStateResponse_default_instance_;   // 0x0000000141E10010
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_14122D520
{
    void* pVtbl;                        // 0x00
    Metadata_14122D520 tMetadata;      // 0x08
    unsigned int nHasBits;              // 0x10
    Deletable_00000001412507B0* pSub;   // 0x18

    Deletable_00000001412507B0* sub() const
    {
        return pSub ? pSub : GetStateResponse_default_instance_->pSub;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x000000014122D520
unsigned char* Message_14122D520::Serialize(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = sub_000000014122E820(reinterpret_cast<Deletable_00000001412507B0*>(this), sub(), pTarget);
    if (tMetadata.HasFields())
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
