extern "C" void __va_start(char**, ...);
typedef char* va_list;

struct Common_140E383D0
{
    unsigned char aUnknown0000[0x4814];
    int nValue;
};
struct WorkerData_140E383D0
{
    Common_140E383D0* pCommon;
};
struct Worker_140E383D0
{
    unsigned char aUnknown00[0x18];
    WorkerData_140E383D0* pData;
};
struct Context_140E383D0
{
    const char* pErrorDetail;
    unsigned char aUnknown008[0x1B0];
    int nFrameParallelDecode;
    unsigned char aUnknown1BC[4];
    Worker_140E383D0* pFrameWorkers;
};

// 0x0000000140E383D0
int sub_0000000140E383D0(Context_140E383D0* pContext, va_list pArgs)
{
    int* pArg = *(int**)pArgs;
    if (pContext->nFrameParallelDecode)
    {
        pContext->pErrorDetail = "Not supported in frame parallel decode";
        return 4;
    }
    if (pArg)
    {
        if (pContext->pFrameWorkers)
        {
            *pArg = pContext->pFrameWorkers->pData->pCommon->nValue;
            return 0;
        }
        return 1;
    }
    return 8;
}
