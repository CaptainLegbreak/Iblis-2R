// basic_filebuf<char>::xsputn: copies what fits into the put area, then writes the rest straight to the file; with a
// conversion facet it falls back to streambuf::xsputn, a character at a time through overflow once the area is full.
#include <stdio.h>
#include <string.h>

class Codecvt_14139CF80;

// A file stream buffer (MSVC basic_filebuf<char>).
class FileBuffer_14139C300
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual int Overflow(int nChar);            // 0x18

    unsigned char aBuffer08[0x38];              // 0x08
    char** ppPutNext;                           // 0x40
    unsigned char aBuffer48[0x10];              // 0x48
    int* pPutCount;                             // 0x58
    unsigned char aBuffer60[0x08];              // 0x60
    const Codecvt_14139CF80* pCodecvt;          // 0x68
    unsigned char aBuffer70[0x10];              // 0x70
    FILE* pFile;                                // 0x80

    long long Pnavail() const { return *ppPutNext ? *pPutCount : 0; }
    void pbump(int nOff)
    {
        *pPutCount -= nOff;
        *ppPutNext += nOff;
    }

    long long xsputn(const char* pPtr, long long nCount);
};

struct Obj_141358340;
long long sub_0000000141358340(Obj_141358340* p);   // 0x0000000141358340

// 0x000000014139C300
long long FileBuffer_14139C300::xsputn(const char* pPtr, long long nCount)
{
    if (pCodecvt)
    {
        const long long nStartCount = nCount;
        while (0 < nCount)
        {
            long long nSize = sub_0000000141358340((Obj_141358340*)this);
            if (0 < nSize)
            {
                if (nCount < nSize)
                    nSize = nCount;
                memcpy(*ppPutNext, pPtr, (size_t)nSize);
                pPtr += nSize;
                nCount -= nSize;
                pbump((int)nSize);
            }
            else if (Overflow((unsigned char)*pPtr) == EOF)
                break;
            else
            {
                ++pPtr;
                --nCount;
            }
        }
        return nStartCount - nCount;
    }

    const long long nStartCount = nCount;
    long long nSize = Pnavail();
    if (0 < nCount && 0 < nSize)
    {
        if (nCount < nSize)
            nSize = nCount;
        memcpy(*ppPutNext, pPtr, (size_t)nSize);
        pPtr += nSize;
        nCount -= nSize;
        pbump((int)nSize);
    }
    if (0 < nCount && pFile)
        nCount -= fwrite(pPtr, 1, (size_t)nCount, pFile);
    return nStartCount - nCount;
}
