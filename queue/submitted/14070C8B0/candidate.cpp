extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
void sub_000000014070C900(void* pString);   // 0x000000014070C900

// 0x000000014070C8B0
void sub_000000014070C8B0(void* pString, const char* szText)
{
    sub_0000000140069E00(pString, szText, *szText ? strlen(szText) : 0);
    sub_000000014070C900(pString);
}
