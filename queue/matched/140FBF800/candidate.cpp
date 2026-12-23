struct Request_140FBF800
{
    void* pData;      // 0x00
    int nSize;        // 0x08
    int nType;        // 0x0C
};

struct Owner_140FBF800
{
    char pad0[0x28];
    int nId;          // 0x28
};

void sub_0000000140805540(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140805540

// 0x0000000140FBF800
bool sub_0000000140FBF800(Owner_140FBF800* pThis, Request_140FBF800* pRequest)
{
    if (!pRequest->pData || !pRequest->nSize || pRequest->nType != 4)
        return false;
    sub_0000000140805540((unsigned int*)pRequest->pData, pThis->nId, pRequest->nSize);
    return true;
}
