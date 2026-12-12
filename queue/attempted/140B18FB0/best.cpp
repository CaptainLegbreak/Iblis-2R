struct sub_0000000140B18FB0_ExceptionData
{
    const char* szWhat;
    bool bDoFree;
};

struct sub_0000000140B18FB0_Error
{
    void** volatile pVtbl;
    sub_0000000140B18FB0_ExceptionData data;
};

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern void* g_00000001415E5B40[];   // 0x00000001415E5B40

void sub_0000000141570EC4(const sub_0000000140B18FB0_ExceptionData* pFrom, sub_0000000140B18FB0_ExceptionData* pTo);   // 0x0000000141570EC4

// 0x0000000140B18FB0
sub_0000000140B18FB0_Error* sub_0000000140B18FB0(sub_0000000140B18FB0_Error* pError, const char* szMessage)
{
    pError->pVtbl = g_00000001415E5A80;
    pError->data = sub_0000000140B18FB0_ExceptionData();
    sub_0000000140B18FB0_ExceptionData init = { szMessage, true };
    sub_0000000141570EC4(&init, &pError->data);
    pError->pVtbl = g_00000001415E5B40;
    return pError;
}
