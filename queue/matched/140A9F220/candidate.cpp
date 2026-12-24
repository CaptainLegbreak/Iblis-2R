struct sub_0000000140A9F220_ExceptionData
{
    const char* szWhat;
    bool bDoFree;
};

struct sub_0000000140A9F220_Error
{
    void** pVtbl;
    sub_0000000140A9F220_ExceptionData data;
};

extern void* g_0000000141557A80[];   // 0x0000000141557A80
extern void* g_0000000141557B40[];   // 0x0000000141557B40

void __std_exception_copy(const sub_0000000140A9F220_ExceptionData* pFrom, sub_0000000140A9F220_ExceptionData* pTo);   // 0x00000001414E2884

// 0x0000000140A9F220
sub_0000000140A9F220_Error* sub_0000000140A9F220(sub_0000000140A9F220_Error* pError, const char* szMessage)
{
    pError->pVtbl = g_0000000141557A80;
    pError->data = sub_0000000140A9F220_ExceptionData();
    sub_0000000140A9F220_ExceptionData init = { szMessage, true };
    __std_exception_copy(&init, &pError->data);
    pError->pVtbl = g_0000000141557B40;
    return pError;
}
