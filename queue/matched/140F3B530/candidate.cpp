struct Request_140F3B530
{
    void* pData;      // 0x00
    int nSize;        // 0x08
    int nType;        // 0x0C
};

struct Owner_140F3B530
{
    char pad0[0x28];
    int nId;          // 0x28
};

void sub_0000000140794420(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140794420

// 0x0000000140F3B530
bool sub_0000000140F3B530(Owner_140F3B530* pThis, Request_140F3B530* pRequest)
{
    if (!pRequest->pData || !pRequest->nSize || pRequest->nType != 4)
        return false;
    sub_0000000140794420((unsigned int*)pRequest->pData, pThis->nId, pRequest->nSize);
    return true;
}
