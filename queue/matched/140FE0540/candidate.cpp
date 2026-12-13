// Builds a request from a key (pointer plus two ints) with kind 0x1F and passes it on.
struct sub_0000000140FE0540_Key
{
    void* pName;     // +0x00
    int nIndex;      // +0x08
    int nSub;        // +0x0C
};

struct sub_0000000140FE0540_Request
{
    void* pName;     // +0x00
    int nIndex;      // +0x08
    int nSub;        // +0x0C
    int nKind;       // +0x10
};

void sub_0000000140FDC780(void* pTarget, void* pUnused, sub_0000000140FE0540_Request* pRequest, void* pArg);   // 0x0000000140FDC780

// 0x0000000140FE0540
void sub_0000000140FE0540(const sub_0000000140FE0540_Key* pKey, void* pTarget, void* pArg)
{
    sub_0000000140FE0540_Request tRequest;
    tRequest.pName = pKey->pName;
    tRequest.nIndex = pKey->nIndex;
    tRequest.nKind = 0x1F;
    tRequest.nSub = pKey->nSub;
    sub_0000000140FDC780(pTarget, nullptr, &tRequest, pArg);
}
