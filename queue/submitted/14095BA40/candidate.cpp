// iblis: std:c++17
#include <new>
struct Array_1400AD4E0;
void sub_00000001400AD4E0(Array_1400AD4E0* pThis, unsigned long long nRequired);   // 0x00000001400AD4E0

struct Handles_14095BA40
{
    unsigned int* pData;                    // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void clear() { nCount = 0; }
    __forceinline void push_back(const unsigned int& nValue)
    {
        const unsigned long long nIndex = &nValue - pData;
        if (nCount == nCapacity)
            sub_00000001400AD4E0(reinterpret_cast<Array_1400AD4E0*>(this), nCapacity + 1);
        unsigned int* const pTo = pData + nCount;
        if (nIndex < nCount)
            *pTo = pData[nIndex];
        else
            *pTo = nValue;
        ++nCount;
    }
};

struct Entities_14095BA40
{
    unsigned int* pBegin;                   // 0x00
    unsigned int* pEnd;                     // 0x08

    unsigned long long size() const { return pEnd - pBegin; }
};

struct Object_14095BA40
{
    char pad00[0x38];
    Entities_14095BA40 tEntities;           // 0x038
    char pad48[0x20];
    unsigned int nFree;                     // 0x068, the first unused entity
    char pad6C[0xFC];
    int nMode;                              // 0x168
    Handles_14095BA40 tLive;                // 0x170

    __forceinline void Begin(int n) { nMode = n; tLive.nCount = 0; }

    template<class T> __forceinline void Each(T tVisit) const
    {
        if ((nFree & 0xFFFFF) == 0xFFFFF)
        {
            for (unsigned long long n = tEntities.size(); n; --n)
                tVisit(tEntities.pBegin[n - 1]);
        }
        else
        {
            for (unsigned long long n = tEntities.size(); n; --n)
            {
                const unsigned int nEntity = tEntities.pBegin[n - 1];
                if ((nEntity & 0xFFFFF) == n - 1)
                    tVisit(nEntity);
            }
        }
    }
};

// Sets the mode and lists every entity in use.
// 0x000000014095BA40
void sub_000000014095BA40(Object_14095BA40* pThis, void* pUnused, int nMode)
{
    pThis->nMode = nMode;
    pThis->tLive.nCount = 0;
    auto* const pObject = pThis;
    pObject->Each([pObject](const unsigned int nEntity) { pObject->tLive.push_back(nEntity); });
}
