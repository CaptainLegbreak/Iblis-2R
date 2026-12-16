// Writes the message's optional sub-message field 1, then any unknown fields it carries.
struct IMessage;

struct Node_1411FA210
{
    void* p0;
    void* p8;
};

struct Metadata_1411FA210
{
    Node_1411FA210* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0

struct Message_1411FA210;
extern Message_1411FA210* g_0000000141E0FDE0;   // 0x0000000141E0FDE0
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_1411FA210
{
    void* pVtbl;                        // 0x00
    Metadata_1411FA210 tMetadata;      // 0x08
    unsigned int nHasBits;              // 0x10
    IMessage* pSub;                     // 0x18

    IMessage* sub() const
    {
        return pSub ? pSub : g_0000000141E0FDE0->pSub;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411FA210
unsigned char* Message_1411FA210::Serialize(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = sub_000000014118E0E0(1, sub(), pTarget);
    if (tMetadata.HasFields())
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
