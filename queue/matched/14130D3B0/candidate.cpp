// basic_filebuf::seekoff: moves the file position by nOff from nWay (flushing any pending shift sequence first),
// stepping back over a character held in the putback buffer, puts the get area back from that buffer and returns
// the new position with the conversion state; -1 on failure.
#include <stdio.h>

struct MbState_14130E120
{
    unsigned long nWchar;                       // 0x00
    unsigned short nByte;                       // 0x04
    unsigned short nState;                      // 0x06
};

class Codecvt_14130E120;

// A file stream buffer (MSVC basic_filebuf<char>).
class FileBuffer_14130E120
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
    const Codecvt_14130E120* pCodecvt;          // 0x68
    char chMine;                                // 0x70
    bool bWroteSome;                            // 0x71
    MbState_14130E120 tState;                   // 0x74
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

    struct Fpos_14130D2D0 seekoff(long long nOff, int nWay, int nMode);
};
// iblis: differs the verified layout names only the members from 0x68 on; the get-area pointers are added here

bool sub_000000014130E120(FileBuffer_14130E120* pBuffer);   // 0x000000014130E120

// std::fpos<_Mbstatet>
struct Fpos_14130D2D0
{
    long long nOff;                             // 0x00
    long long nFpos;                            // 0x08
    MbState_14130E120 tState;                   // 0x10

    Fpos_14130D2D0(long long nOffset) : nOff(nOffset), nFpos(0), tState() {}
    Fpos_14130D2D0(MbState_14130E120 tNewState, long long nFilePos) : nOff(nFilePos), nFpos(0), tState(tNewState) {}
};

int sub_00000001414F44CC(FILE* pStream, long long nOffset, int nOrigin);   // 0x00000001414F44CC
// iblis: differs _fseeki64: the tree knows it only as a jump to common_fseek

// 0x000000014130D3B0
Fpos_14130D2D0 FileBuffer_14130E120::seekoff(long long nOff, int nWay, int nMode)
{
    fpos_t nFilePos;
    if (*ppGetNext == &chMine && nWay == SEEK_CUR && !pCodecvt)
        nOff -= (long long)sizeof(char);
    if (!pFile || !sub_000000014130E120(this)
        || ((nOff != 0 || nWay != SEEK_CUR) && sub_00000001414F44CC(pFile, nOff, nWay) != 0)
        || fgetpos(pFile, &nFilePos) != 0)
    {
        return Fpos_14130D2D0(-1);
    }
    ResetBack();
    return Fpos_14130D2D0(tState, nFilePos);
}
