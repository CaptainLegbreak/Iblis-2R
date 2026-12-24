
#include <cstring>

struct Entry_1401F4220
{
    char aUnk00[0x30];
    const char* szName;                     // 0x30
};

struct Owner_1401F4220
{
    char aUnk00[0x98];
    char tTable[8];                         // 0x98
};

Entry_1401F4220* sub_00000001401F48F0(void* pTable, void* pKey);   // 0x00000001401F48F0

// Looks up pKey in the owner's table and copies the entry's name into pBuffer, truncated to fit and terminated.
// Returns 1 when the entry exists.
// 0x00000001401F4220
int sub_00000001401F4220(Owner_1401F4220* pOwner, void* pKey, char* pBuffer, unsigned long long nBufferSize)
{
    Entry_1401F4220* pEntry = sub_00000001401F48F0(pOwner->tTable, pKey);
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
