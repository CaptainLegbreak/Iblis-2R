struct Bucket_1406F1BC0
{
    char aData[0x28];
};

struct Handle_1406F1BC0
{
    union
    {
        int nRaw;
        struct
        {
            unsigned int nBucket : 2;
            int nIndex : 30;
        };
    };
};

struct Node_1406F1BC0
{
    char aPad00[0x3C];
    int nNext;                      // 0x3C
    char aPad40[0x30];
    float f70;                      // 0x70
    char aPad74[0x18];
    Handle_1406F1BC0 hHandle;       // 0x8C
    char aPad90[0x10];
};

struct Sub_1406F1BC0
{
    char aPad00[0x30];
    Bucket_1406F1BC0 aBuckets[4];   // 0x30
};

bool sub_000000014071E840(Bucket_1406F1BC0* pBucket, int nIndex, Node_1406F1BC0* pNode, float fValue);   // 0x000000014071E840
void sub_00000001406F2F60(Sub_1406F1BC0* pSub, const Handle_1406F1BC0* pHandle);                         // 0x00000001406F2F60

struct ObjA_1406F1BC0
{
    char aPad00[0x158];
    int nHead;                      // 0x158
};

struct ObjB_1406F1BC0
{
    char aPad00[0x520];
    Sub_1406F1BC0 tSub;             // 0x520
    char aPad5F0[0x38];
    Node_1406F1BC0* pNodes;         // 0x628
};

// 0x00000001406F1BC0
void sub_00000001406F1BC0(ObjA_1406F1BC0* pA, ObjB_1406F1BC0* pB)
{
    int nIdx = pA->nHead;
    if (nIdx != -1)
    {
        Sub_1406F1BC0* pSub = &pB->tSub;
        do
        {
            Node_1406F1BC0* pNode = &pB->pNodes[nIdx];
            Handle_1406F1BC0 h = pNode->hHandle;
            if (h.nRaw != -1)
            {
                Handle_1406F1BC0 h2 = pNode->hHandle;
                if (sub_000000014071E840(&pSub->aBuckets[pNode->hHandle.nBucket], pNode->hHandle.nIndex, pNode, pNode->f70))
                    sub_00000001406F2F60(pSub, &h2);
            }
            nIdx = pNode->nNext;
        }
        while (nIdx != -1);
    }
}
