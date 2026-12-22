// Writes the message: optional sub-message field 1, optional bool field 2, then whichever of the oneof's message
// fields 3 to 8 is set, then any unknown fields.
struct Node_141291B10
{
    void* p0;
    void* p8;
};

struct Metadata_141291B10
{
    Node_141291B10* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct Message_141295EE0;
struct Message_141295380;
struct Message_1412954F0;
struct Message_141293530;
struct Message_141295680;
struct Sub_141295780;

unsigned char* sub_0000000141295EE0(void* pUnused, const Message_141295EE0& tValue, unsigned char* pTarget);   // 0x0000000141295EE0
// iblis: differs LTCG dropped the field number (build/ltcg_dropped_args.json); rcx is whatever the caller has there
unsigned char* sub_000000014071CC80(int nField, bool bValue, unsigned char* pTarget);   // 0x000000014071CC80
unsigned char* sub_0000000141295380(int nField, const Message_141295380& tValue, unsigned char* pTarget);   // 0x0000000141295380
unsigned char* sub_00000001412954F0(int nField, const Message_1412954F0& tValue, unsigned char* pTarget);   // 0x00000001412954F0
unsigned char* sub_0000000141295600(int nField, const Message_141293530& tValue, unsigned char* pTarget);   // 0x0000000141295600
unsigned char* sub_0000000141295680(int nField, const Message_141295680& tValue, unsigned char* pTarget);   // 0x0000000141295680
unsigned char* sub_0000000141295780(int nField, const Sub_141295780& tValue, unsigned char* pTarget);   // 0x0000000141295780

struct Message_141291B10;
extern Message_141291B10* g_0000000141E103A0;   // 0x0000000141E103A0
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_141291B10
{
    void* pVtbl;
    Metadata_141291B10 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Message_141295EE0* pSub;                // 0x18
    bool bFlag;                             // 0x20
    union
    {
        Message_141295380* pCase3;
        Message_1412954F0* pCase4;
        Message_141293530* pCase5;
        Message_141295680* pCase6;
        Sub_141295780* pCase7;
        Message_141295680* pCase8;
    };                                      // 0x28
    int nCase;                              // 0x30

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141291B10
unsigned char* Message_141291B10::Serialize(unsigned char* pTarget)
{
    if (*(unsigned char*)&nHasBits & 1)
        pTarget = sub_0000000141295EE0(this, pSub ? *pSub : *g_0000000141E103A0->pSub, pTarget);
    if ((unsigned char)(nHasBits >> 1) & 1)
        pTarget = sub_000000014071CC80(2, bFlag, pTarget);
    if (nCase == 3)
        pTarget = sub_0000000141295380(3, *pCase3, pTarget);
    if (nCase == 4)
        pTarget = sub_00000001412954F0(4, *pCase4, pTarget);
    if (nCase == 5)
        pTarget = sub_0000000141295600(5, *pCase5, pTarget);
    if (nCase == 6)
        pTarget = sub_0000000141295680(6, *pCase6, pTarget);
    if (nCase == 7)
        pTarget = sub_0000000141295780(7, *pCase7, pTarget);
    if (nCase == 8)
        pTarget = sub_0000000141295680(8, *pCase8, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
