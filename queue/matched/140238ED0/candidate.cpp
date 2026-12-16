extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)

struct Entry_140238ED0
{
    char aUnk00[0x30];
    const char* szName;                     // 0x30
};

struct Owner_140238ED0
{
    char aUnk00[0x98];
    char tTable[8];                         // 0x98
};

Entry_140238ED0* sub_00000001402395A0(void* pTable, void* pKey);   // 0x00000001402395A0

// Looks up pKey in the owner's table and copies the entry's name into pBuffer, truncated to fit and terminated.
// Returns 1 when the entry exists.
// 0x0000000140238ED0
int sub_0000000140238ED0(Owner_140238ED0* pOwner, void* pKey, char* pBuffer, unsigned long long nBufferSize)
{
    Entry_140238ED0* pEntry = sub_00000001402395A0(pOwner->tTable, pKey);
    if (pEntry)
    {
        unsigned long long nLength = strlen(pEntry->szName);
        if (nBufferSize)
        {
            unsigned long long nCopy = nBufferSize - 1;
            if (nLength < nCopy)
                nCopy = nLength;
            memcpy(pBuffer, pEntry->szName, nCopy);
            pBuffer[nCopy] = '\0';
        }
        return 1;
    }
    return 0;
}
