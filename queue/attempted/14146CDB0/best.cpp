// iblis: std:c++17
#include <optional>

unsigned long long sub_000000014005F960(const char* pData, unsigned long long nSize);   // 0x000000014005F960

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};

// A node of the ordered string-to-string map: parent, left and right links, then the pair.
struct MapNode_14146CDB0
{
    MapNode_14146CDB0* pParent;             // 0x00
    MapNode_14146CDB0* pLeft;               // 0x08
    MapNode_14146CDB0* pRight;              // 0x10
    char _unk18[8];
    String_1400357E0 tKey;                  // 0x20
    String_1400357E0 tValue;                // 0x48
};

struct Description_14146CDB0
{
    String_1400357E0 tName;                         // 0x00
    MapNode_14146CDB0* pHead;                       // 0x28
    unsigned long long nCount;                      // 0x30
    int nType;                                      // 0x38
    char _unk3C[0x34];
    std::optional<unsigned long long> oHash;        // 0x70
};

static inline unsigned long long HashCombine(unsigned long long nSeed, unsigned long long nHash)
{
    return nSeed ^ (nHash + 0x517CC1B727220A95ull + (nSeed << 6) + (nSeed >> 2));
}

static inline unsigned long long HashString(const String_1400357E0& tString)
{
    return sub_000000014005F960(tString.pData, tString.nSize);
}

static inline unsigned long long HashInt(long long nValue)
{
    unsigned long long k = nValue;
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

static inline MapNode_14146CDB0* NextNode(MapNode_14146CDB0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        MapNode_14146CDB0* pParent = pNode->pParent;
        while (pNode == pParent->pRight)
        {
            pNode = pParent;
            pParent = pParent->pParent;
        }
        if (pNode->pRight != pParent)
            pNode = pParent;
    }
    return pNode;
}

// Returns the description's hash (its name, every key and value of its map, and its type), computing it once.
// 0x000000014146CDB0
unsigned long long sub_000000014146CDB0(Description_14146CDB0* pThis)
{
    if (!pThis->oHash)
    {
        unsigned long long nSeed = 0;
        nSeed = HashCombine(nSeed, HashString(pThis->tName));
        MapNode_14146CDB0* pHead = pThis->pHead;
        for (MapNode_14146CDB0* pNode = pHead->pLeft; pNode != pHead; pNode = NextNode(pNode))
        {
            nSeed = HashCombine(nSeed, HashString(pNode->tKey));
            nSeed = HashCombine(nSeed, HashString(pNode->tValue));
        }
        nSeed = HashCombine(nSeed, HashInt(pThis->nType));
        pThis->oHash = nSeed;
    }
    return *pThis->oHash;
}
