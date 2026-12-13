extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
struct String_1414499D0
{
    union { char aBuffer[16]; char* pData; };
    unsigned long long nSize;
    unsigned long long nCapacity;
    const char* Data() const { return nCapacity >= 0x10 ? pData : aBuffer; }
};
// 0x00000001414499D0
bool sub_00000001414499D0(const String_1414499D0* pString, const char* szText)
{
    unsigned long long nLength = strlen(szText);
    unsigned long long nSize = pString->nSize;
    const char* pData = pString->Data();
    return nSize == nLength && memcmp(pData, szText, nSize) == 0;
}
