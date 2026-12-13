// Writes the message's two sub-message fields when set, then any unknown fields it carries.
struct Node_000000014123FEE0
{
    void* p0;
    void* p8;
};

struct Metadata_000000014123FEE0
{
    Node_000000014123FEE0* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_000000014123FEE0;

struct Owner_000000014123FEE0
{
    void* pVtbl;                                    // 0x00
    Metadata_000000014123FEE0 tMetadata;            // 0x08
    unsigned int nHasBits;                          // 0x10
    Message_000000014123FEE0* pFirst;               // 0x18
    Message_000000014123FEE0* pSecond;              // 0x20

    unsigned char* Serialize(unsigned char* pTarget);
};

unsigned char* sub_0000000140711FE0(int nField, Message_000000014123FEE0* pMessage, unsigned char* pTarget);   // 0x0000000140711FE0

// 0x000000014123FEE0
unsigned char* Owner_000000014123FEE0::Serialize(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = sub_0000000140711FE0(1, pFirst, pTarget);
    unsigned int nBits = *reinterpret_cast<volatile unsigned int*>(&nHasBits) >> 1;
    if (nBits & 1)
        pTarget = sub_0000000140711FE0(2, pSecond, pTarget);
    if (tMetadata.pNode && tMetadata.pNode->p8)
        return tMetadata.Get(pTarget);
    return pTarget;
}
