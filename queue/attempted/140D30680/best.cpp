// Moves the value at +0x1C0 by a delta (a decrease never goes below 1) after a refresh through 0x140D31D40 with an
// empty request record.
struct Request_140D30680
{
    void* pData = nullptr;
    short nKind = 0;   // 0x08
    char unk0x0A[6];
    bool bFlag = false;   // 0x10
};
struct Object_140D30680
{
    char unk0x00[0x1C0];
    int nValue;   // 0x1C0
};
void sub_0000000140D31D40(Object_140D30680* pThis, Request_140D30680* pRequest);   // 0x0000000140D31D40
void sub_0000000140D30700(Object_140D30680* pThis, int nValue);   // 0x0000000140D30700

// 0x0000000140D30680
void sub_0000000140D30680(Object_140D30680* pThis, int nDelta)
{
    Request_140D30680 request;
    sub_0000000140D31D40(pThis, &request);
    int nValue = pThis->nValue + nDelta;
    if (nDelta < 0)
    {
        nValue = nValue <= 1 ? 1 : nValue;
    }
    sub_0000000140D30700(pThis, nValue);
}
