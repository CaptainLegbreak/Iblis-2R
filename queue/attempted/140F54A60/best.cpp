extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Counted_0000000140F54A60
{
    virtual ~Counted_0000000140F54A60();
    long volatile nRefs;            // 0x08
};

struct Element_0000000140F54A60
{
    char _pad00[0x18];
    Counted_0000000140F54A60* pObject;   // 0x18
    char _pad20[0x08];
};

// Inlined shrink of an element array to zero: releases the reference held by each removed element.
// 0x0000000140F54A60
void sub_0000000140F54A60(Element_0000000140F54A60* pData, int nUnused, unsigned int nSize)
{
    long long nDelta = (int)(0 - nSize);
    if (nDelta < 0)
    {
        Element_0000000140F54A60* pElement = &pData[nSize + nDelta];
        for (long long n = -nDelta; n != 0; --n)
        {
            Counted_0000000140F54A60* pObject = pElement->pObject;
            if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
            {
                pObject->~Counted_0000000140F54A60();
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pObject, 0);
                else
                    sub_00000001407E3030(pObject, 0);
            }
            ++pElement;
        }
    }
}
