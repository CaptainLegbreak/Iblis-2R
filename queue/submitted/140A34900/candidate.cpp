struct Buffer140A34900
{
    char pUnused00[0x10];
    char* pData;
};
struct Request140A34900
{
    char* pData;
    int pValues[2];
};
struct IDevice140A34900
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42();
    virtual void Submit(Request140A34900* pRequest);
};
struct D2Object140A34900Strc
{
    char pUnused00[0x30];
    IDevice140A34900* pDevice;
};

// Submits a request for a range of the buffer, with format 0x2A or 0x39 depending on the flag.
// 0x0000000140A34900
void sub_0000000140A34900(D2Object140A34900Strc* pObject, Buffer140A34900* pBuffer, unsigned int nOffset, int nCount, bool bFlag)
{
    Request140A34900 Request;
    Request.pData = pBuffer->pData + nOffset;
    Request.pValues[0] = nCount;
    Request.pValues[1] = !bFlag ? 0x39 : 0x2A;
    pObject->pDevice->Submit(&Request);
}
