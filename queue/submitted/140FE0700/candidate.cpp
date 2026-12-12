struct sub_0000000140FE0700_Key
{
    void* pUnk00;                           // 0x00
    int nUnk08;                             // 0x08
    int nUnk0C;                             // 0x0C
};

struct sub_0000000140FE0700_Request
{
    void* pUnk00;                           // 0x00
    int nUnk08;                             // 0x08
    int nUnk0C;                             // 0x0C
    int nType;                              // 0x10
};

// 0x0000000140FDCDC0
void sub_0000000140FDCDC0(void* pTarget, void* pUnused, sub_0000000140FE0700_Request* pRequest, void* pArg);

// 0x0000000140FE0700
void sub_0000000140FE0700(const sub_0000000140FE0700_Key* pKey, void* pTarget, void* pArg, void* pOther)
{
    sub_0000000140FE0700_Request tRequest;
    tRequest.pUnk00 = pKey->pUnk00;
    tRequest.nUnk08 = pKey->nUnk08;
    tRequest.nType = 0x22;
    tRequest.nUnk0C = pKey->nUnk0C;
    sub_0000000140FDCDC0(pTarget, pOther, &tRequest, pArg);
}
