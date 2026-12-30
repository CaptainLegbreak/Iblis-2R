// iblis: std:c++17
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
};
struct Connection_140B0E090;
void sub_0000000140AFC3A0(Connection_140B0E090* pHandle);   // 0x0000000140AFC3A0
int sub_0000000140B04400(void* pObject, int nValue, ...);   // 0x0000000140B04400
int sub_000000014144F570();   // 0x000000014144F570
struct Writer_141479AA0;
struct Writer_141479A10;
struct sub_0000000141479B30_Object;
unsigned long long sub_0000000141479AA0(const char* pData, unsigned long long nSize, unsigned long long nCount, Writer_141479AA0* pWriter);   // 0x0000000141479AA0
unsigned long long sub_0000000141479A10(const char* pData, unsigned long long nSize, unsigned long long nCount, Writer_141479A10* pWriter);   // 0x0000000141479A10
int sub_0000000141479B30(sub_0000000141479B30_Object* pObject);   // 0x0000000141479B30
int sub_0000000141479B70(unsigned long long nValue, unsigned long long hSocket);   // 0x0000000141479B70
__forceinline void Trace()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
// One transfer of the curl library.
struct Transfer_141479870
{
    void* pCurl;                                // 0x00
    char a08[0x180];
    char szError[0x100];                        // 0x188
    long long nTimeout;                         // 0x288: in nanoseconds
    bool bAnyCertificate;                       // 0x290
    bool bActive;                               // 0x291
    char a292[6];
    String_1400357E0 tCertificates;             // 0x298

    __forceinline void Check(int nError)
    {
        if (nError)
        {
            if (szError[0])
            {
                Trace();
                szError[0] = 0;
            }
            Trace();
        }
    }
    void sub_00000001414794A0();
};
// Sets the library's options for a new transfer. The numbers are the library's: 64 SSL_VERIFYPEER, 10065 CAINFO, 10010 ERRORBUFFER,
// 20011 and 10001 WRITEFUNCTION and WRITEDATA, 20079 and 10029 the same for headers, 52 FOLLOWLOCATION, 68 MAXREDIRS, 13 TIMEOUT,
// 43 NOPROGRESS, 20056 and 10057 PROGRESSFUNCTION and PROGRESSDATA, 20148 and 10149 SOCKOPTFUNCTION and SOCKOPTDATA.
// 0x00000001414794A0
void Transfer_141479870::sub_00000001414794A0()
{
    sub_0000000140AFC3A0(static_cast<Connection_140B0E090*>(pCurl));
    szError[0] = 0;
    Check(sub_0000000140B04400(pCurl, 64, !bAnyCertificate));
    Check(sub_0000000140B04400(pCurl, 10065, tCertificates.nSize != 0 ? tCertificates.pData : nullptr));
    Check(sub_0000000140B04400(pCurl, 10010, szError));
    Check(sub_0000000140B04400(pCurl, 20011, sub_0000000141479AA0));
    Check(sub_0000000140B04400(pCurl, 10001, this));
    Check(sub_0000000140B04400(pCurl, 20079, sub_0000000141479A10));
    Check(sub_0000000140B04400(pCurl, 10029, this));
    Check(sub_0000000140B04400(pCurl, 52, 1L));
    Check(sub_0000000140B04400(pCurl, 68, 10L));
    Check(sub_0000000140B04400(pCurl, 13, nTimeout / 1000000000));
    Check(sub_0000000140B04400(pCurl, 43, 0L));
    Check(sub_0000000140B04400(pCurl, 20056, sub_0000000141479B30));
    Check(sub_0000000140B04400(pCurl, 10057, this));
    Check(sub_0000000140B04400(pCurl, 20148, sub_0000000141479B70));
    Check(sub_0000000140B04400(pCurl, 10149, this));
}
