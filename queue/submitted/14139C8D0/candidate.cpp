// basic_filebuf::pbackfail: puts a character back into the stream. It backs up the get pointer when the
// character before it is the one given (or no character is given); otherwise, with a file open and no conversion
// facet, it hands the character back to the C stream, or else keeps it in the one-character putback buffer.
#include <stdio.h>

struct MbState_14139CF80
{
    unsigned long nWchar;                       // 0x00
    unsigned short nByte;                       // 0x04
    unsigned short nState;                      // 0x06
};

class Codecvt_14139CF80;

// A file stream buffer (MSVC basic_filebuf<char>).
class FileBuffer_14139CF80
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual int Overflow(int nChar);            // 0x18

    unsigned char aBuffer08[0x10];              // 0x08
    char** ppGetFirst;                          // 0x18
    unsigned char aBuffer20[0x18];              // 0x20
    char** ppGetNext;                           // 0x38
    unsigned char aBuffer40[0x10];              // 0x40
    int* pGetCount;                             // 0x50
    unsigned char aBuffer58[0x10];              // 0x58
    const Codecvt_14139CF80* pCodecvt;          // 0x68
    char chMine;                                // 0x70
    bool bWroteSome;                            // 0x71
    MbState_14139CF80 tState;                   // 0x74
    bool bCloseFile;                            // 0x7C
    FILE* pFile;                                // 0x80
    char* pSetEback;                            // 0x88
    char* pSetEgptr;                            // 0x90

    char* eback() const { return *ppGetFirst; }
    char* gptr() const { return *ppGetNext; }
    char* egptr() const { return *ppGetNext + *pGetCount; }

    void setg(char* pFirst, char* pNext, char* pLast)
    {
        *ppGetFirst = pFirst;
        *ppGetNext = pNext;
        *pGetCount = (int)(pLast - pNext);
    }

    void Gndec()
    {
        ++*pGetCount;
        --*ppGetNext;
    }

    void SetBack()
    {
        if (eback() != &chMine)
        {
            pSetEback = eback();
            pSetEgptr = egptr();
        }
        setg(&chMine, &chMine, &chMine + 1);
    }

    static bool Ungetc(const char& ch, FILE* pStream) { return ungetc((unsigned char)ch, pStream) != EOF; }

    static int not_eof(const int& nMeta) { return nMeta != EOF ? nMeta : !EOF; }

    int pbackfail(int nMeta);
};
// iblis: differs the verified layout names only the members from 0x68 on; the get-area pointers are added here

// 0x000000014139C8D0
int FileBuffer_14139CF80::pbackfail(int nMeta)
{
    if (gptr() && eback() < gptr() && (nMeta == EOF || (unsigned char)gptr()[-1] == nMeta))
    {
        Gndec();
        return not_eof(nMeta);
    }
    else if (!pFile || nMeta == EOF)
    {
        return EOF;
    }
    else if (!pCodecvt && Ungetc((char)nMeta, pFile))
    {
        return nMeta;
    }
    else if (gptr() != &chMine)
    {
        chMine = (char)nMeta;
        SetBack();
        return nMeta;
    }
    else
    {
        return EOF;
    }
}
