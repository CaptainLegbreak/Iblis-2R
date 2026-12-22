#include <intrin.h>

struct RefCounted_1407F7DC0
{
    virtual void v0();
    virtual void Destroy();
    volatile long nRefs;                    // 0x08
};

struct Array_1407F7DC0
{
    RefCounted_1407F7DC0** pData;           // 0x00
    unsigned int nCount;                    // 0x08

    void Clear();
};

// Releases every element and empties the array.
// 0x00000001407F7DC0
void Array_1407F7DC0::Clear()
{
    const unsigned int n = nCount;
    RefCounted_1407F7DC0** pEnd = pData + n;
    for (int i = -(int)n; i < 0; ++i)
    {
        RefCounted_1407F7DC0* p = pEnd[i];
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
    nCount = 0;
}
