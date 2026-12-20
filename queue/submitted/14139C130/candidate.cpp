// basic_filebuf::seekpos: sets the file position to pos (flushing any pending shift sequence first), takes its
// conversion state, puts the get area back from the one-character putback buffer, and returns the new position;
// -1 on failure.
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

    void setg(char* pFirst, char* pNext, char* pLast)
    {
        *ppGetFirst = pFirst;
        *ppGetNext = pNext;
        *pGetCount = (int)(pLast - pNext);
    }

    void ResetBack()
    {
        if (*ppGetFirst == &chMine)
            setg(pSetEback, pSetEback, pSetEgptr);
    }

    struct Fpos_14139C130 seekpos(struct Fpos_14139C130 tPos);
};
// iblis: differs the verified layout names only the members from 0x68 on; the get-area pointers are added here

bool sub_000000014139CF80(FileBuffer_14139CF80* pBuffer);   // 0x000000014139CF80

// std::fpos<_Mbstatet>
struct Fpos_14139C130
{
    long long nOff;                             // 0x00
    long long nFpos;                            // 0x08
    MbState_14139CF80 tState;                   // 0x10

    Fpos_14139C130(long long nOffset) : nOff(nOffset), nFpos(0), tState() {}
    Fpos_14139C130(MbState_14139CF80 tNewState, long long nFilePos) : nOff(nFilePos), nFpos(0), tState(tNewState) {}
};

// 0x000000014139C130
Fpos_14139C130 FileBuffer_14139CF80::seekpos(Fpos_14139C130 tPos)
{
    FileBuffer_14139CF80* pThis = this;
    fpos_t nFilePos = tPos.nOff + tPos.nFpos;
    if (pThis->pFile && sub_000000014139CF80(pThis) && fsetpos(pThis->pFile, &nFilePos) == 0)
    {
        pThis->tState = tPos.tState;
        pThis->ResetBack();
        return Fpos_14139C130(pThis->tState, nFilePos);
    }
    return Fpos_14139C130(-1);
}
