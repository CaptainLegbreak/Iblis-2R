// Unregisters an object: drops it from the ordered list at +0x18; if it has no pending count at +0x28, tells the
// listeners (with 1), drops it from the unordered list at +8 by moving the last entry into its place; then
// rebuilds the unique list.

#include <atomic>
#include <intrin.h>

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;                             // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);                                   // 0x00000001407E3030

struct Body_140801450
{
    virtual void Destroy(int bDelete);
    volatile long nRefs; // 0x08
};

struct Ref_140801450
{
    Body_140801450* p;

    ~Ref_140801450()
    {
        Body_140801450* pBody = p;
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
    Ref_140801450* pData; // 0x00
    unsigned int nSize;   // 0x08

    void Erase(unsigned int nFirst, unsigned int nLast);   // 0x0000000140801B80
};

struct Object_140801450 : Body_140801450
{
    char unk0x10[0x18];
    int nPending;                           // 0x28
};

struct SwapArray_140801450
{
    Ref_140801450* pData; // 0x00
    unsigned int nSize;   // 0x08

    void RemoveSwap(unsigned int nIndex, unsigned int nNext)
    {
        Ref_140801450* pEnd = pData + nNext;
        unsigned int nLast = nSize - 1;
        for (int i = (int)(nIndex - nNext); i < 0; ++i)
            pEnd[i].~Ref_140801450();
        nSize = nLast;
        if (nIndex != nLast)
        {
            unsigned char* pDst = (unsigned char*)&pData[nIndex];
            const unsigned char* pSrc = (const unsigned char*)&pData[nLast];
            for (int i = 0; i < (int)sizeof(Ref_140801450); ++i)
                pDst[i] = pSrc[i];
        }
    }
};

struct Owner_140801450
{
    void* pVtbl;                            // 0x00
    SwapArray_140801450 tActive;            // 0x08
    Array_140801B80 tOrdered;               // 0x18
};

struct Dispatcher_1408017A0;
void sub_00000001408017A0(Dispatcher_1408017A0* pThis, void* pArg, int nArg);   // 0x00000001408017A0
struct Owner_140801690;
void sub_0000000140801690(Owner_140801690* pOwner);   // 0x0000000140801690

// 0x0000000140801450
void sub_0000000140801450(Owner_140801450* __restrict pOwner, Object_140801450* pObject)
{
    if (!pObject)
        return;
    const unsigned int nOrdered = pOwner->tOrdered.nSize;
    for (unsigned int i = 0; i < nOrdered; ++i)
    {
        if (pObject == pOwner->tOrdered.pData[i].p)
        {
            pOwner->tOrdered.Erase(i, i + 1);
            break;
        }
    }
    if (pObject->nPending == 0)
    {
        sub_00000001408017A0((Dispatcher_1408017A0*)pOwner, pObject, 1);
        for (unsigned int i = 0; i < pOwner->tActive.nSize; ++i)
        {
            if (pObject == pOwner->tActive.pData[i].p)
            {
                pOwner->tActive.RemoveSwap(i, i + 1);
                break;
            }
        }
    }
    sub_0000000140801690((Owner_140801690*)pOwner);
}
