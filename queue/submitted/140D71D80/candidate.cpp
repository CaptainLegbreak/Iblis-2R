// Writes the message's optional sub-message field 1, then any unknown fields it carries.
struct IMessage;

struct Node_140D71D80
{
    void* p0;
    void* p8;
};

struct Metadata_140D71D80
{
    Node_140D71D80* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

unsigned char* sub_000000014075AB50(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014075AB50

struct Message_140D71D80;
extern Message_140D71D80* g_0000000141DEB8C8;   // 0x0000000141DEB8C8
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_140D71D80
{
    void* pVtbl;                        // 0x00
    Metadata_140D71D80 tMetadata;      // 0x08
    unsigned int nHasBits;              // 0x10
    IMessage* pSub;                     // 0x18

    IMessage* sub() const
    {
        return pSub ? pSub : g_0000000141DEB8C8->pSub;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000140D71D80
unsigned char* Message_140D71D80::Serialize(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = sub_000000014075AB50(1, sub(), pTarget);
    if (tMetadata.HasFields())
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
