typedef char* va_list_BD3D70;
extern "C" void __cdecl __va_start(va_list_BD3D70*, ...);
#pragma intrinsic(__va_start)

struct Text_BD3D70
{
    char szText[0x400];
    int nLength;
};

typedef char* sub_0000000140BD2030_Args;
long long sub_0000000140BD2030(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140BD2030_Args args);   // 0x0000000140BD2030

// 0x0000000140BD3D70
Text_BD3D70* sub_0000000140BD3D70(Text_BD3D70* pText, const char* szFormat, ...)
{
    va_list_BD3D70 pArgs;
    __va_start(&pArgs, szFormat);
    pText->nLength = sub_0000000140BD2030(pText->szText, 0x400, szFormat, pArgs);
    return pText;
}
