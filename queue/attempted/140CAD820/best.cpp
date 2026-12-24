// Moves the value at +0x1C0 by a delta (a decrease never goes below 1) after a refresh through 0x140CAEEE0 with an
// empty request record.
struct Request_140CAD820
{
    void* pData = nullptr;
    short nKind = 0;   // 0x08
    char unk0x0A[6];
    bool bFlag = false;   // 0x10
};
struct Object_140CAD820
{
    char unk0x00[0x1C0];
    int nValue;   // 0x1C0
};
void sub_0000000140CAEEE0(Object_140CAD820* pThis, Request_140CAD820* pRequest);   // 0x0000000140CAEEE0
void sub_0000000140CAD8A0(Object_140CAD820* pThis, int nValue);   // 0x0000000140CAD8A0

// 0x0000000140CAD820
void sub_0000000140CAD820(Object_140CAD820* pThis, int nDelta)
{
    Request_140CAD820 request;
    sub_0000000140CAEEE0(pThis, &request);
    int nValue = pThis->nValue + nDelta;
    if (nDelta < 0)
    {
        nValue = nValue <= 1 ? 1 : nValue;
    }
    sub_0000000140CAD8A0(pThis, nValue);
}
