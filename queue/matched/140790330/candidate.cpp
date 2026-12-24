// Unregisters an object: drops it from the ordered list at +0x18; if it has no pending count at +0x28, tells the
// listeners (with 1), drops it from the unordered list at +8 by moving the last entry into its place; then
// rebuilds the unique list.

#include <atomic>
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;                             // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);                                   // 0x0000000140771F10

struct Body_140790330
{
    virtual void Destroy(int bDelete);
    volatile long nRefs; // 0x08
};

struct Ref_140790330
{
    Body_140790330* p;

    ~Ref_140790330()
    {
        Body_140790330* pBody = p;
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
    Ref_140790330* pData; // 0x00
    unsigned int nSize;   // 0x08

    void Erase(unsigned int nFirst, unsigned int nLast);   // 0x0000000140790A60
};

struct Object_140790330 : Body_140790330
{
    char unk0x10[0x18];
    int nPending;                           // 0x28
};

struct SwapArray_140790330
{
    Ref_140790330* pData; // 0x00
    unsigned int nSize;   // 0x08

    void RemoveSwap(unsigned int nIndex, unsigned int nNext)
    {
        Ref_140790330* pEnd = pData + nNext;
        unsigned int nLast = nSize - 1;
        for (int i = (int)(nIndex - nNext); i < 0; ++i)
            pEnd[i].~Ref_140790330();
        nSize = nLast;
        if (nIndex != nLast)
        {
            unsigned char* pDst = (unsigned char*)&pData[nIndex];
            const unsigned char* pSrc = (const unsigned char*)&pData[nLast];
            for (int i = 0; i < (int)sizeof(Ref_140790330); ++i)
                pDst[i] = pSrc[i];
        }
    }
};

struct Owner_140790330
{
    void* pVtbl;                            // 0x00
    SwapArray_140790330 tActive;            // 0x08
    Array_140790A60 tOrdered;               // 0x18
};

struct Dispatcher_140790680;
void sub_0000000140790680(Dispatcher_140790680* pThis, void* pArg, int nArg);   // 0x0000000140790680
struct Owner_140790570;
void sub_0000000140790570(Owner_140790570* pOwner);   // 0x0000000140790570

// 0x0000000140790330
void sub_0000000140790330(Owner_140790330* __restrict pOwner, Object_140790330* pObject)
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
        sub_0000000140790680((Dispatcher_140790680*)pOwner, pObject, 1);
        for (unsigned int i = 0; i < pOwner->tActive.nSize; ++i)
        {
            if (pObject == pOwner->tActive.pData[i].p)
            {
                pOwner->tActive.RemoveSwap(i, i + 1);
                break;
            }
        }
    }
    sub_0000000140790570((Owner_140790570*)pOwner);
}
