extern "C" void __va_start(char**, ...);
typedef char* va_list;

struct sub_140DB41B0_Decoder
{
    unsigned char pad0[0x3D8];
    int nWidth;
    int nHeight;
};

struct sub_140DB41B0_WorkerData
{
    sub_140DB41B0_Decoder* pDecoder;
};

struct sub_140DB41B0_Worker
{
    unsigned char pad0[0x18];
    sub_140DB41B0_WorkerData* pData;
};

struct sub_140DB41B0_Context
{
    const char* szErrorDetail;
    unsigned char pad8[0x1B0];
    int bFrameParallel;
    unsigned char pad1BC[4];
    sub_140DB41B0_Worker* pWorkers;
};

// 0x0000000140DB41B0
int sub_0000000140DB41B0(sub_140DB41B0_Context* pContext, va_list pArgs)
{
    int* pSize = *(int**)pArgs;
    if (pContext->bFrameParallel)
    {
        pContext->szErrorDetail = "Not supported in frame parallel decode";
        return 4;
    }
    if (pSize)
    {
        if (pContext->pWorkers)
        {
            sub_140DB41B0_Decoder* pDecoder = pContext->pWorkers->pData->pDecoder;
            pSize[0] = pDecoder->nWidth;
            pSize[1] = pDecoder->nHeight;
            return 0;
        }
        return 1;
    }
    return 8;
}
