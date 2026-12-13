// Runs one request through a stack object: construct, run, close it if it opened, destroy.
struct Request_140094350
{
    char _unk0x00[0x18];
    bool bOpen;                     // +0x18
    char _unk0x19[0x7];

    Request_140094350();            // 0x0000000140093560
    ~Request_140094350();           // 0x0000000140095950
    bool Run(void* pArg);           // 0x0000000140093650
    void Close();                   // 0x0000000140090FE0
};

// 0x0000000140094350
bool sub_0000000140094350(void* pArg)
{
    Request_140094350 request;
    bool bResult = request.Run(pArg);
    if (request.bOpen)
        request.Close();
    return bResult;
}
