// Copies the string into a new zeroed buffer from the given allocator, turning anything outside printable ASCII into '?'.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct IAllocator_1409E5C00
{
    void* pContext;
    void* (*pfnAllocate)(IAllocator_1409E5C00* pAllocator, unsigned int nSize);
};

struct String_1409E5C00
{
    char unk0x00[8];
    unsigned short nLength;                 // 0x08
    char unk0x0A[6];
    const unsigned char* pText;             // 0x10
};

// 0x00000001409E5C00
char* sub_00000001409E5C00(String_1409E5C00* pString, IAllocator_1409E5C00* pAllocator)
{
    unsigned int nLength = pString->nLength;
    const unsigned char* pText = pString->pText;
    char* pBuffer = static_cast<char*>(pAllocator->pfnAllocate(pAllocator, nLength + 1));
    if (!pBuffer)
        return 0;
    memset(pBuffer, 0, nLength + 1);
    unsigned int i;
    for (i = 0; i < nLength; ++i)
    {
        unsigned int c = *pText++;
        if (!c)
            break;
        if (c - 0x20 > 0x5F)
            c = '?';
        pBuffer[i] = (char)c;
    }
    pBuffer[i] = 0;
    return pBuffer;
}
