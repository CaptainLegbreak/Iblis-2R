extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
struct String_1413BB390
{
    union { char aBuffer[16]; char* pData; };
    unsigned long long nSize;
    unsigned long long nCapacity;
    const char* Data() const { return nCapacity >= 0x10 ? pData : aBuffer; }
};
// 0x00000001413BB390
bool sub_00000001413BB390(const String_1413BB390* pString, const char* szText)
{
    unsigned long long nLength = strlen(szText);
    unsigned long long nSize = pString->nSize;
    const char* pData = pString->Data();
    return nSize == nLength && memcmp(pData, szText, nSize) == 0;
}
