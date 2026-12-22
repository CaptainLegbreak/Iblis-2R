#include <atomic>
#include <intrin.h>
#include <intrin.h>

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;                             // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);                                   // 0x00000001407E3030
void sub_00000001407E7E40(void* dest, const void* source, long long length); // 0x00000001407E7E40

struct Body_140801B80
{
    virtual void Destroy(int bDelete);
    volatile long nRefs; // 0x08
};

struct Ref_140801B80
{
    Body_140801B80* p;

    ~Ref_140801B80()
    {
        Body_140801B80* pBody = p;
        if (pBody && ((*(std::atomic<int>*)(&pBody->nRefs))--) == 1)
        {
            pBody->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pBody, 0);
            else
                reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(pBody, 0);
        }
    }
    // non-original: ABI-compatible free-hook fallback cast, as in the other units of this free helper
};

struct Array_140801B80
{
    Ref_140801B80* pData; // 0x00
    unsigned int nSize;   // 0x08

    void Erase(unsigned int nFirst, unsigned int nLast);
};

// Releases the references in [nFirst, nLast) and moves the tail down over them.
// 0x0000000140801B80
void Array_140801B80::Erase(unsigned int nFirst, unsigned int nLast)
{
    Ref_140801B80* pEnd = pData + nLast;
    for (int i = (int)(nFirst - nLast); i < 0; ++i)
        pEnd[i].~Ref_140801B80();
    unsigned int nTail = nSize - nLast;
    if (nTail)
        sub_00000001407E7E40(pData + nFirst, pData + nLast, (unsigned long long)nTail * sizeof(Ref_140801B80));
    nSize = nFirst + nTail;
}
