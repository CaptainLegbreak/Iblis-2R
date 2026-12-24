#include <cstring>
#include <algorithm>

struct Array_14005CC40;
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

struct Word_140767150
{
    const char* szText;                     // 0x00
    unsigned long long nLength;             // 0x08
    char aUnk10[0x18];
};

// The word list, passed by value; its destructor frees the entries.
struct WordList_140767150
{
    Word_140767150* pWords;                 // 0x00
    unsigned long long nCount;              // 0x08
    char aUnk10[0x10];
    __forceinline ~WordList_140767150() { sub_000000014005CC40((Array_14005CC40*)this); }
};

// Joins the words from nFirst on into szBuffer, separated by spaces, as far as they fit; reports the bytes used and
// the number of words written.
// 0x0000000140767150
void sub_0000000140767150(WordList_140767150 tWords, unsigned long long nFirst, char* szBuffer,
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
