// Reports that the content encoding is not one of the supported ones, naming those that are.
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

char* sub_0000000140B9FCF0();   // 0x0000000140B9FCF0
void sub_0000000140B80AC0(void* pData, const char* szFormat, ...);   // 0x0000000140B80AC0

// 0x0000000140B9FF50
int sub_0000000140B9FF50(void* pData)
{
    char* szNames = sub_0000000140B9FCF0();
    if (!szNames)
    {
        return 27;
    }
    sub_0000000140B80AC0(pData, "Unrecognized content encoding type. libcurl understands %s content encodings.", szNames);
    gpfn_0000000141997548(szNames);
    return 61;
}
