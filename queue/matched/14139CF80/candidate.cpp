#include <stdio.h>

struct MbState_14139CF80
{
    unsigned long nWchar;                       // 0x00
    unsigned short nByte;                       // 0x04
    unsigned short nState;                      // 0x06
};

// The character converter: slot 8 is the unshift that ends a shift sequence.
class Codecvt_14139CF80
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual int Unshift(MbState_14139CF80& tState, char* pFirst, char* pLast, char*& pNext) const;   // 0x40
};

// A file stream buffer: slot 3 is overflow.
class FileBuffer_14139CF80
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual int Overflow(int nChar);            // 0x18

    unsigned char aBuffer08[0x60];              // 0x08
    const Codecvt_14139CF80* pCodecvt;          // 0x68
    char chMine;                                // 0x70
    bool bWroteSome;                            // 0x71
    MbState_14139CF80 tState;                   // 0x74
    bool bCloseFile;                            // 0x7C
    FILE* pFile;                                // 0x80
};

// Writes whatever returns a converting file stream to its initial shift state; false when a write fails.
// 0x000000014139CF80
bool sub_000000014139CF80(FileBuffer_14139CF80* pBuffer)
{
    if (!pBuffer->pCodecvt || !pBuffer->bWroteSome)
        return true;
    if (pBuffer->Overflow(-1) == -1)
        return false;
    char aStr[32];
    char* pDest;
    switch (pBuffer->pCodecvt->Unshift(pBuffer->tState, aStr, aStr + 32, pDest))
    {
    case 0:
        pBuffer->bWroteSome = false;
        // fall through
    case 1:
    {
        const size_t nCount = (size_t)(pDest - aStr);
        if (0 < nCount && nCount != fwrite(aStr, 1, nCount, pBuffer->pFile))
            return false;
        return !pBuffer->bWroteSome;
    }
    case 3:
        pBuffer->bWroteSome = false;
        return true;
    default:
        return false;
    }
}
