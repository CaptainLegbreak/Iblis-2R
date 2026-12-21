extern "C" char* __cdecl strstr(const char* pString, const char* pFind);
extern "C" unsigned long long __cdecl strlen(const char* pString);
#pragma intrinsic(strlen)
char* sub_000000014156F468(char* pString, int nCharacter);   // 0x000000014156F468

// 0x0000000140BA2160
char* sub_0000000140BA2160(char* pString)
{
    char* pFound = strstr(pString, "//");
    char* pStart = pFound;
    if (pStart == nullptr)
        pStart = pString;
    else
        pStart += 2;
    char* pQuestion = sub_000000014156F468(pStart, '?');
    char* pSlash = sub_000000014156F468(pStart, '/');
    if (pSlash == nullptr)
        pSlash = pString + strlen(pString);
    if (pQuestion == nullptr)
        pQuestion = pString + strlen(pString);
    return pSlash < pQuestion ? pSlash : pQuestion;
}