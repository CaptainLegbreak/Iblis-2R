extern "C" __declspec(dllimport) unsigned long __stdcall GetEnvironmentVariableA(const char* szName, char* pBuffer, unsigned long nSize);

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
typedef void* (*ReallocFunc)(void* pMemory, unsigned long long nSize);
extern ReallocFunc gpfn_00000001419975F8;   // 0x00000001419975F8

// libcurl's GetEnv (Windows): reads an environment variable into a growing buffer.
// 0x140BA2020
char* sub_0000000140BA2020(const char* szVariable)
{
    char* pBuffer = nullptr;
    char* pTemp;
    unsigned long nBufferSize;
    unsigned long nResult = 1;
    const unsigned long nMax = 32768;

    for (;;)
    {
        pTemp = (char*)gpfn_00000001419975F8(pBuffer, nResult);
        if (!pTemp)
        {
            gpfn_0000000141997548(pBuffer);
            return nullptr;
        }

        pBuffer = pTemp;
        nBufferSize = nResult;

        nResult = GetEnvironmentVariableA(szVariable, pBuffer, nBufferSize);
        if (!nResult || nResult == nBufferSize || nResult > nMax)
        {
            gpfn_0000000141997548(pBuffer);
            return nullptr;
        }

        if (nResult < nBufferSize)
        {
            return pBuffer;
        }
    }
}
