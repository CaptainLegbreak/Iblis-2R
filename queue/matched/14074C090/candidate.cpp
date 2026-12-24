struct Queue_14074C090;
struct Node_14074C090;

struct Map_14074BFF0;
unsigned long long sub_000000014074BFF0(Map_14074BFF0* pMap,const unsigned int& rKey);   // 0x000000014074BFF0
void sub_00000001405DF810(Node_14074C090** ppHead, Node_14074C090* pNode);   // 0x00000001405DF810

struct Object_14074C090
{
    char unk0x00[0x10];
    char tList[0x10];                       // 0x10
    char* pCursor;                          // 0x20
    char unk0x28[0x8];
    Node_14074C090* pHead;                  // 0x30
    char unk0x38[0x10];
    char* pLimit;                           // 0x48
    unsigned long long nSpan;               // 0x50
};

// 0x000000014074C090
unsigned long long sub_000000014074C090(Object_14074C090* pThis)
{
    if (!pThis->pLimit || pThis->pCursor < pThis->pLimit + pThis->nSpan)
        return 0;

    unsigned long long nCount = 0;
    while (pThis->pCursor > pThis->pLimit)
    {
        sub_000000014074BFF0((Map_14074BFF0*)pThis->tList, *(const unsigned int*)(reinterpret_cast<char*>(pThis->pHead) + 0x10));
        sub_00000001405DF810(&pThis->pHead, pThis->pHead);
        ++nCount;
    }
    return nCount;
}
