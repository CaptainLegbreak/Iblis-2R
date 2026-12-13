struct Session_140DEADF0
{
    unsigned char pad000[0x28];             // 0x000
    void* pHandle;                          // 0x028
    unsigned char pad030[0x1B0];            // 0x030
    void* p1E0;                             // 0x1E0
    unsigned char pad1E8[0x10];             // 0x1E8
    void* p1F8;                             // 0x1F8
    unsigned char pad200[0x1C];             // 0x200
    int n21C;                               // 0x21C
    unsigned char pad220[0x0C];             // 0x220
    int n22C;                               // 0x22C
};

int sub_0000000140D9E8B0(Session_140DEADF0* pSession, void* pArgument, bool bFlag, void* pFourth, void* pFifth);   // 0x0000000140D9E8B0

// 0x0000000140DEADF0
int sub_0000000140DEADF0(Session_140DEADF0* pSession, void* pArgument)
{
    if (!pSession->pHandle)
    {
        return 0x4F;
    }
    int nResult = sub_0000000140D9E8B0(pSession, pArgument, true, 0, 0);
    if (nResult == 0)
    {
        pSession->n21C = 0;
        pSession->n22C = 2;
        pSession->p1E0 = 0;
        pSession->p1F8 = 0;
    }
    return nResult;
}
