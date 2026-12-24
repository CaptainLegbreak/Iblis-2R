struct Source_140F5C170
{
    void* pData;                            // 0x00
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
};

struct Request_140F5C170
{
    void* pData;                            // 0x00
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    int nKind;                              // 0x10
};

void sub_0000000140F584B0(void* pA, void* pC, Request_140F5C170* pRequest, void* pB);   // 0x0000000140F584B0

// 0x0000000140F5C170
void sub_0000000140F5C170(const Source_140F5C170* pSource, void* pA, void* pB, void* pC)
{
    Request_140F5C170 request;
    request.pData = pSource->pData;
    request.nFirst = pSource->nFirst;
    request.nKind = 0x1F;
    request.nSecond = pSource->nSecond;
    sub_0000000140F584B0(pA, pC, &request, pB);
}
