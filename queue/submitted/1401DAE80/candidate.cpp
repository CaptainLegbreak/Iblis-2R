// The node's scale times all its ancestors' scales.
struct sub_0000000140189160_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140189160_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
};

static __declspec(noinline) float sub_0000000140189160(sub_0000000140189160_Node* pNode);

// 0x0000000140189160
float sub_0000000140189160(sub_0000000140189160_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
}

// Looks up a fixed key in the global registry and returns whether its object's flag at +8 is set.
struct Flag_14021BED0
{
    void* pVtbl;                            // 0x00
    bool bEnabled;                          // 0x08
};

struct Holder_14021BED0
{
    Flag_14021BED0* pFlag;                  // 0x00
};

struct Value_14021BED0
{
    char unk0x00[0x10];
    Holder_14021BED0* pHolder;              // 0x10
};

struct Node_14021BED0
{
    Node_14021BED0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_14021BED0* pValue;                // 0x10
};

struct Registry_14021BED0
{
    unsigned long long nBuckets;            // 0x00
    Node_14021BED0** ppBuckets;             // 0x08
};

extern void* g_0000000141EF6918;   // 0x0000000141EF6918

inline Node_14021BED0** FindLink_14021BED0(Registry_14021BED0* pRegistry, unsigned long long nHash, unsigned long long nKey)
{
    Node_14021BED0** ppLink = &pRegistry->ppBuckets[(pRegistry->nBuckets - 1) & nHash];
    for (Node_14021BED0* pNode = *ppLink; pNode && pNode->nKey != nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    return ppLink;
}

static __declspec(noinline) bool sub_000000014021BED0();

// 0x000000014021BED0
bool sub_000000014021BED0()
{
    Registry_14021BED0* pRegistry = static_cast<Registry_14021BED0*>(g_0000000141EF6918);
    if (!pRegistry->ppBuckets)
        return false;
    Node_14021BED0* pNode = *FindLink_14021BED0(pRegistry, 0xF171426DC91F2D97ULL, 0x825996A80BE4B12EULL);
    if (!pNode)
        return false;
    Flag_14021BED0* pFlag = pNode->pValue->pHolder->pFlag;
    return pFlag && pFlag->bEnabled;
}

struct sub_00000001401F2EB0_Object
{
    char pad[0x30];
    sub_0000000140189160_Node* pParent;     // 0x30
    char pad38[0x80 - 0x38];
    float fScale;                           // 0x80
    char pad84[0x5BC - 0x84];
    int n5BC;                               // 0x5BC
    char pad5C0[0x63C - 0x5C0];
    int n63C;                               // 0x63C
    char pad640[0x6A0 - 0x640];
    bool bEnabled;                          // 0x6A0
    char pad6A1[3];
    int nLevel;                             // 0x6A4
};

extern "C" float __cdecl floorf(float fValue);   // 0x00000001415A8098
#pragma function(floorf)

// 0x00000001401DAE80
int sub_00000001401DAE80(sub_00000001401F2EB0_Object* pObj)
{
    int nCount;
    if (pObj->bEnabled && pObj->nLevel > 4 && !sub_000000014021BED0())
    {
        int n = (pObj->nLevel + 3) / 4;
        nCount = n <= 1 ? 1 : n;
    }
    else
    {
        nCount = 1;
    }
    float fSum = (float)(pObj->n63C + pObj->n5BC);
    float fParent = pObj->pParent ? sub_0000000140189160(pObj->pParent) : 1.0f;
    return (int)floorf(fParent * pObj->fScale * fSum) * (nCount - 1);
}
