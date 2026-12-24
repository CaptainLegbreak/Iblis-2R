// Runs one request through a stack object: construct, run, close it if it opened, destroy.
struct Request_140083750
{
    char _unk0x00[0x18];
    bool bOpen;                     // +0x18
    char _unk0x19[0x7];

    Request_140083750();            // 0x0000000140082910
    ~Request_140083750();           // 0x0000000140085030
    bool Run(void* pArg);           // 0x0000000140082A00
    void Close();                   // 0x0000000140080350
};

// 0x0000000140083750
bool sub_0000000140083750(void* pArg)
{
    Request_140083750 request;
    bool bResult = request.Run(pArg);
    if (request.bOpen)
        request.Close();
    return bResult;
}
