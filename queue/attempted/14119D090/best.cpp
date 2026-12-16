// Writes the message's optional fields 2 (a sub-message), 3 and 4, then any unknown fields it carries.
struct Node_14119D090
{
    void* p0;
    void* p8;
};

struct Metadata_14119D090
{
    Node_14119D090* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct Sub_14119D090;

unsigned char* sub_00000001411AC7D0(int nField, Sub_14119D090* pMessage, unsigned char* pTarget);   // 0x00000001411AC7D0
unsigned char* sub_0000000140A6C720(int nField, unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6C720
unsigned char* sub_0000000140719C70(int nFieldNumber, int nValue, unsigned char* pTarget);   // 0x0000000140719C70

struct Message_14119D090
{
    void* pVtbl;                            // 0x00
    Metadata_14119D090 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Sub_14119D090* pFirst;                  // 0x18
    unsigned int nSecond;                   // 0x20
    int nThird;                             // 0x24

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Message_14119D090* g_0000000141E0F9B8;   // 0x0000000141E0F9B8
// iblis: differs this is the message's default instance; the field reads need its type

// 0x000000014119D090
unsigned char* Message_14119D090::Serialize(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = sub_00000001411AC7D0(2, pFirst ? pFirst : g_0000000141E0F9B8->pFirst, pTarget);
    if (nHasBits & 2)
        pTarget = sub_0000000140A6C720(3, nSecond, pTarget);
    if (nHasBits & 4)
        pTarget = sub_0000000140719C70(4, nThird, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
