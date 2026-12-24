#include <atomic>
#include <intrin.h>
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;                             // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);                                   // 0x0000000140771F10
void sub_0000000140776D20(void* dest, const void* source, long long length); // 0x0000000140776D20

struct Body_140790A60
{
    virtual void Destroy(int bDelete);
    volatile long nRefs; // 0x08
};

struct Ref_140790A60
{
    Body_140790A60* p;

    ~Ref_140790A60()
    {
        Body_140790A60* pBody = p;
        if (pBody && ((*(std::atomic<int>*)(&pBody->nRefs))--) == 1)
        {
            pBody->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pBody, 0);
            else
                reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(pBody, 0);
        }
    }
    // non-original: ABI-compatible free-hook fallback cast, as in the other units of this free helper
};

struct Array_140790A60
{
    Ref_140790A60* pData; // 0x00
    unsigned int nSize;   // 0x08

    void Erase(unsigned int nFirst, unsigned int nLast);
};

// Releases the references in [nFirst, nLast) and moves the tail down over them.
// 0x0000000140790A60
void Array_140790A60::Erase(unsigned int nFirst, unsigned int nLast)
{
    Ref_140790A60* pEnd = pData + nLast;
    for (int i = (int)(nFirst - nLast); i < 0; ++i)
        pEnd[i].~Ref_140790A60();
    unsigned int nTail = nSize - nLast;
    if (nTail)
        sub_0000000140776D20(pData + nFirst, pData + nLast, (unsigned long long)nTail * sizeof(Ref_140790A60));
    nSize = nFirst + nTail;
}
