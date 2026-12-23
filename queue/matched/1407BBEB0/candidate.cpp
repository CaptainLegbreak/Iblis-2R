struct Queue_1407BBEB0;
struct Node_1407BBEB0;

struct Map_1407BBE10;
unsigned long long sub_00000001407BBE10(Map_1407BBE10* pMap,const unsigned int& rKey);   // 0x00000001407BBE10
void sub_000000014064F130(Node_1407BBEB0** ppHead, Node_1407BBEB0* pNode);   // 0x000000014064F130

struct Object_1407BBEB0
{
    char unk0x00[0x10];
    char tList[0x10];                       // 0x10
    char* pCursor;                          // 0x20
    char unk0x28[0x8];
    Node_1407BBEB0* pHead;                  // 0x30
    char unk0x38[0x10];
    char* pLimit;                           // 0x48
    unsigned long long nSpan;               // 0x50
};

// 0x00000001407BBEB0
unsigned long long sub_00000001407BBEB0(Object_1407BBEB0* pThis)
{
    if (!pThis->pLimit || pThis->pCursor < pThis->pLimit + pThis->nSpan)
        return 0;

    unsigned long long nCount = 0;
    while (pThis->pCursor > pThis->pLimit)
    {
        sub_00000001407BBE10((Map_1407BBE10*)pThis->tList, *(const unsigned int*)(reinterpret_cast<char*>(pThis->pHead) + 0x10));
        sub_000000014064F130(&pThis->pHead, pThis->pHead);
        ++nCount;
    }
    return nCount;
}
