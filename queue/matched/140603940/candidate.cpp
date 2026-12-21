extern "C" unsigned long long __cdecl strlen(const char* pString);
#pragma intrinsic(strlen)

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct TextPair_140603940
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
// iblis: differs returns the string pointer in rax; the verified declarations take void and have no return value
void* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs typed view of the process allocator; the verified definition returns IAllocator_415AEB00*

// 0x0000000140603940
String_140035890* sub_0000000140603940(String_140035890* pOut, TextPair_140603940* pText, const char* pSuffix)
{
    String_140035890 tLocal;
    sub_000000014005CDA0(&tLocal, pText->pText, pText->nLength);
    unsigned long long nLength = pSuffix[0] != 0 ? strlen(pSuffix) : 0;
    String_140035890* pTemp = sub_000000014005F130(&tLocal, pSuffix, nLength);
    sub_000000014005CDA0(pOut, pTemp->pData, pTemp->nSize);
    if ((tLocal.nCapacity & 0x8000000000000000ULL) == 0)
    {
        char* pData = tLocal.pData;
        void* pAllocator = sub_0000000140BB4BD0();
        void** pVtable = *(void***)pAllocator;
        ((void (*)(void*, char*))pVtable[4])(pAllocator, pData);
    }
    return pOut;
}
