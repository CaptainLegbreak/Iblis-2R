#include <cstring>
#pragma intrinsic(memcpy, strlen)

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

struct String_140AAAEB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void Assign(const char* pText)
    {
        unsigned long long nLength = 0;
        if (*pText)
            nLength = strlen(pText);
        sub_00000001400648B0(this, pText, nLength);
    }

    void EraseFront(unsigned long long nCount)
    {
        nCount = nCount < nSize ? nCount : nSize;
        if (nCount)
        {
            char* p = pData;
            unsigned long long nRest = nSize - nCount;
            if (nRest)
            {
                memcpy(p, p + nCount, nRest);
                p = pData;
            }
            p[nRest] = 0;
            nSize = nRest;
        }
    }

    String_140AAAEB0* Clear()
    {
        pData[0] = 0;
        nSize = 0;
        return this;
    }
};

struct Reader_140AAAEB0
{
    char unk0x00[0x08];
    void* pSource;                          // 0x08
    char unk0x10[0x18 - 0x10];
    unsigned long long nSkip;               // 0x18
    char unk0x20[0x38 - 0x20];
    bool bFailed;                           // 0x38
    char unk0x39[0x40 - 0x39];
    const char* pText;                      // 0x40
    char unk0x48[0x90 - 0x48];
    String_140AAAEB0 sText;                 // 0x90
};

// The reader's text with its first nSkip characters dropped; empty when there is no source or reading failed.
// 0x0000000140AAAEB0
String_140AAAEB0* sub_0000000140AAAEB0(Reader_140AAAEB0* pReader)
{
    if (!pReader->pSource || pReader->bFailed)
    {
        return pReader->sText.Clear();
    }
    String_140AAAEB0* pText = &pReader->sText;
    pText->Assign(pReader->pText);
    pText->EraseFront(pReader->nSkip);
    return pText;
}
