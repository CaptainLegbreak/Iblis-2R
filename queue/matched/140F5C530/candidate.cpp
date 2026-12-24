struct sub_0000000140F5C530_Key
{
    void* pUnk00;                           // 0x00
    int nUnk08;                             // 0x08
    int nUnk0C;                             // 0x0C
};

struct sub_0000000140F5C530_Request
{
    void* pUnk00;                           // 0x00
    int nUnk08;                             // 0x08
    int nUnk0C;                             // 0x0C
    int nType;                              // 0x10
};

// 0x0000000140F58AF0
void sub_0000000140F58AF0(void* pTarget, void* pUnused, sub_0000000140F5C530_Request* pRequest, void* pArg);

// 0x0000000140F5C530
void sub_0000000140F5C530(const sub_0000000140F5C530_Key* pKey, void* pTarget, void* pArg)
{
    sub_0000000140F5C530_Request tRequest;
    tRequest.pUnk00 = pKey->pUnk00;
    tRequest.nUnk08 = pKey->nUnk08;
    tRequest.nType = 0x22;
    tRequest.nUnk0C = pKey->nUnk0C;
    sub_0000000140F58AF0(pTarget, nullptr, &tRequest, pArg);
}
