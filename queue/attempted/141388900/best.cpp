struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern const char g_0000000141801040[];   // 0x0000000141801040

// 0x0000000141388900
String_140035890* sub_0000000141388900(void* pThis, String_140035890* pResult)
{
    sub_000000014005CDA0(pResult, g_0000000141801040, 0);
    return pResult;
}
