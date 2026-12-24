#include <atomic>
#include <intrin.h>
#include <intrin.h>
#include <new>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

// A shared reference: adds a reference when copied, drops it (destroying and freeing on the last) when destroyed.
struct SharedRef_14077C510
{
    Shared_00000001405A5060* pShared;

    SharedRef_14077C510(const SharedRef_14077C510& tOther)
        : pShared(tOther.pShared)
    {
        if (pShared)
            (++(*(std::atomic<int>*)(&pShared->nRefs)));
    }
    ~SharedRef_14077C510()
    {
        Shared_00000001405A5060* p = pShared;
        if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

struct Array_140779330
{
    void* pData;            // 0x00
    unsigned int nSize;     // 0x08
    unsigned int nCapacity; // 0x0C
};
bool sub_0000000140779330(Array_140779330* pArray, unsigned int nCount); // 0x0000000140779330

// A growable array of shared references.
struct RefArray_14077C510
{
    SharedRef_14077C510* pData; // 0x00
    unsigned int nSize;         // 0x08
    unsigned int nCapacity;     // 0x0C

    void Truncate(unsigned int nCount)
    {
        unsigned int n = nSize; SharedRef_14077C510* pEnd = pData + n;
        for (int i = (int)(nCount - n); i < 0; ++i)
            pEnd[i].~SharedRef_14077C510();
        nSize = nCount;
    }

    RefArray_14077C510& operator=(const RefArray_14077C510& tOther);
};

// Copies the other array's references (sharing them) after dropping this array's own.
// 0x000000014077C510
RefArray_14077C510& RefArray_14077C510::operator=(const RefArray_14077C510& tOther)
{
    if (&tOther == this)
        return *this;
    unsigned int nCount = tOther.nSize;
    SharedRef_14077C510* pSource = tOther.pData;
    if (pSource == pData)
        return *this;
    Truncate(0);
    if (!pSource || !nCount)
        return *this;
    if (nCount > nCapacity && !sub_0000000140779330(reinterpret_cast<Array_140779330*>(this), nCount))
        return *this;
    nSize = nCount;
    SharedRef_14077C510* pDest = pData;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        SharedRef_14077C510* p = pDest + i;
        if (p)
            new (p) SharedRef_14077C510(pSource[i]);
    }
    return *this;
}
