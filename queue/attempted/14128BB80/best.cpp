// Writes the message's int field and its one sub-message field when each is set, then any unknown fields it carries.
struct Node_000000014128BB80
{
    void* p0;
    void* p8;
};

struct Metadata_000000014128BB80
{
    Node_000000014128BB80* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_000000014128BB80;

struct Default_000000014128BB80
{
    char aUnk00[0x18];
    Message_000000014128BB80* pField;   // 0x18
};

struct Message_000000014128BB80
{
    void* pVtbl;
    Metadata_000000014128BB80 tMetadata;   // 0x08
    unsigned int nHasBits;   // 0x10
    Message_000000014128BB80* pField;   // 0x18
    int nValue;   // 0x20

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Default_000000014128BB80* g_0000000141E10380;   // 0x0000000141E10380
// iblis: differs read here as the default message instance; the other unit only deletes it

unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);   // 0x0000000140719C70
unsigned char* sub_000000014128D030(void* pUnused, Message_000000014128BB80* pField, unsigned char* pTarget);   // 0x000000014128D030

// 0x000000014128BB80
unsigned char* Message_000000014128BB80::Serialize(unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (nHasBits & 1)
    {
        pOut = sub_0000000140719C70(1, nValue, pOut);
    }
    if ((nHasBits >> 1) & 1)
    {
        Message_000000014128BB80* pMessage = pField ? pField : g_0000000141E10380->pField;
        pOut = sub_000000014128D030(this, pMessage, pOut);
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
    {
        pOut = tMetadata.Get(pOut);
    }
    return pOut;
}
