struct Source_140FE0680
{
    void* pData;                            // 0x00
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
};

struct Request_140FE0680
{
    void* pData;                            // 0x00
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    int nKind;                              // 0x10
};

void sub_0000000140FDCDC0(void* pA, void* pC, Request_140FE0680* pRequest, void* pB);   // 0x0000000140FDCDC0

// 0x0000000140FE0680
void sub_0000000140FE0680(const Source_140FE0680* pSource, void* pA, void* pB, void* pC)
{
    Request_140FE0680 request;
    request.pData = pSource->pData;
    request.nFirst = pSource->nFirst;
    request.nKind = 0x20;
    request.nSecond = pSource->nSecond;
    sub_0000000140FDCDC0(pA, pC, &request, pB);
}
