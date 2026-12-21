#include <cstring>
#include <algorithm>

struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

struct Word_1407D8270
{
    const char* szText;                     // 0x00
    unsigned long long nLength;             // 0x08
    char aUnk10[0x18];
};

// The word list, passed by value; its destructor frees the entries.
struct WordList_1407D8270
{
    Word_1407D8270* pWords;                 // 0x00
    unsigned long long nCount;              // 0x08
    char aUnk10[0x10];
    __forceinline ~WordList_1407D8270() { sub_000000014005CC30((Array_14005CC30*)this); }
};

// Joins the words from nFirst on into szBuffer, separated by spaces, as far as they fit; reports the bytes used and
// the number of words written.
// 0x00000001407D8270
void sub_00000001407D8270(WordList_1407D8270 tWords, unsigned long long nFirst, char* szBuffer,
                          unsigned long long nBufferSize, unsigned long long* pUsed, unsigned long long* pWritten)
{
    *pUsed = 0;
    *pWritten = 0;
    if (szBuffer)
    {
        char* szStart = szBuffer;
        for (; nFirst < tWords.nCount; ++nFirst)
        {
            if (!nBufferSize)
                break;
            unsigned long long nLength = tWords.pWords[nFirst].nLength;
            if (nBufferSize >= nLength)
            {
                const char* szText = tWords.pWords[nFirst].szText;
                unsigned long long nCopy = std::min(strlen(szText), nBufferSize - 1);
                memcpy(szBuffer, szText, nCopy);
                ++*pWritten;
                szBuffer[nCopy] = 0;
                szBuffer += nLength;
                nBufferSize -= nLength;
                if (nBufferSize)
                {
                    *szBuffer++ = ' ';
                    --nBufferSize;
                }
            }
        }
        *pUsed = szBuffer - szStart;
    }
}
