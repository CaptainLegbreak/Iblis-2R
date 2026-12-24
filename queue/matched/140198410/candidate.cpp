// The node's scale times all its ancestors' scales.
struct sub_0000000140154A50_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140154A50_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
};

static __declspec(noinline) float sub_0000000140154A50(sub_0000000140154A50_Node* pNode);

// 0x0000000140154A50
float sub_0000000140154A50(sub_0000000140154A50_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}

// Looks up a fixed key in the global registry and returns whether its object's flag at +8 is set.
struct Flag_1401D87B0
{
    void* pVtbl;                            // 0x00
    bool bEnabled;                          // 0x08
};

struct Holder_1401D87B0
{
    Flag_1401D87B0* pFlag;                  // 0x00
};

struct Value_1401D87B0
{
    char unk0x00[0x10];
    Holder_1401D87B0* pHolder;              // 0x10
};

struct Node_1401D87B0
{
    Node_1401D87B0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_1401D87B0* pValue;                // 0x10
};

struct Registry_1401D87B0
{
    unsigned long long nBuckets;            // 0x00
    Node_1401D87B0** ppBuckets;             // 0x08
};

extern void* g_0000000141E076B0;   // 0x0000000141E076B0

inline Node_1401D87B0** FindLink_1401D87B0(Registry_1401D87B0* pRegistry, unsigned long long nHash, unsigned long long nKey)
{
    Node_1401D87B0** ppLink = &pRegistry->ppBuckets[(pRegistry->nBuckets - 1) & nHash];
    for (Node_1401D87B0* pNode = *ppLink; pNode && pNode->nKey != nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    return ppLink;
}

static __declspec(noinline) bool sub_00000001401D87B0();

// 0x00000001401D87B0
bool sub_00000001401D87B0()
{
    Registry_1401D87B0* pRegistry = static_cast<Registry_1401D87B0*>(g_0000000141E076B0);
    if (!pRegistry->ppBuckets)
        return false;
    Node_1401D87B0* pNode = *FindLink_1401D87B0(pRegistry, 0xF171426DC91F2D97ULL, 0x825996A80BE4B12EULL);
    if (!pNode)
        return false;
    Flag_1401D87B0* pFlag = pNode->pValue->pHolder->pFlag;
    return pFlag && pFlag->bEnabled;
}

struct sub_00000001401B0790_Object
{
    char pad[0x30];
    sub_0000000140154A50_Node* pParent;     // 0x30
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

extern "C" float __cdecl floorf(float fValue);   // 0x00000001415199D8
#pragma function(floorf)

// 0x0000000140198410
int sub_0000000140198410(sub_00000001401B0790_Object* pObj)
{
    int nCount;
    if (pObj->bEnabled && pObj->nLevel > 4 && !sub_00000001401D87B0())
    {
        int n = (pObj->nLevel + 3) / 4;
        nCount = n <= 1 ? 1 : n;
    }
    else
    {
        nCount = 1;
    }
    float fSum = (float)(pObj->n63C + pObj->n5BC);
    float fParent = pObj->pParent ? sub_0000000140154A50(pObj->pParent) : 1.0f;
    return (int)floorf(fParent * pObj->fScale * fSum) * (nCount - 1);
}
