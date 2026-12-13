struct sub_0000000140FE0A70_Key
{
    void* pUnk00;                           // 0x00
    int nUnk08;                             // 0x08
    int nUnk0C;                             // 0x0C
};

struct sub_0000000140FE0A70_Request
{
    void* pUnk00;                           // 0x00
    int nUnk08;                             // 0x08
    int nUnk0C;                             // 0x0C
    int nType;                              // 0x10
};

// 0x0000000140FDEA10
void sub_0000000140FDEA10(void* pTarget, void* pUnused, sub_0000000140FE0A70_Request* pRequest, void* pArg, void* pExtra);

// 0x0000000140FE0A70
void sub_0000000140FE0A70(const sub_0000000140FE0A70_Key* pKey, void* pTarget, void* pArg, void* pExtra)
{
    sub_0000000140FE0A70_Request tRequest;
    tRequest.pUnk00 = pKey->pUnk00;
    tRequest.nUnk08 = pKey->nUnk08;
    tRequest.nType = 0x22;
    tRequest.nUnk0C = pKey->nUnk0C;
    sub_0000000140FDEA10(pTarget, nullptr, &tRequest, pArg, pExtra);
}
