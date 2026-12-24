struct Source_140F5C3B0
{
    void* pData;                            // 0x00
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
};

struct Request_140F5C3B0
{
    void* pData;                            // 0x00
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    int nKind;                              // 0x10
};

void sub_0000000140F58AF0(void* pA, void* pC, Request_140F5C3B0* pRequest, void* pB);   // 0x0000000140F58AF0

// 0x0000000140F5C3B0
void sub_0000000140F5C3B0(const Source_140F5C3B0* pSource, void* pA, void* pB, void* pC)
{
    Request_140F5C3B0 request;
    request.pData = pSource->pData;
    request.nFirst = pSource->nFirst;
    request.nKind = 0x20;
    request.nSecond = pSource->nSecond;
    sub_0000000140F58AF0(pA, pC, &request, pB);
}
