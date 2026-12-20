// Copy constructor: two plain words, an array of 0x18-byte entries and an array of pointers (each copied into
// storage of exactly the source's size), a reference-counted pointer, and the trailing fields.
#include <new>
#include <intrin.h>
#include <cstring>

struct Entry_1407EF550
{
    float a[4];                             // 0x00
    double f10;                             // 0x10
};

struct TripleArray_1407EFEA0
{
    Entry_1407EF550* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCount;                    // 0x0C
};

bool sub_00000001407EFEA0(TripleArray_1407EFEA0* pArray, unsigned int nCount);   // 0x00000001407EFEA0

struct Array_1407E61B0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0

struct EntryArray_1407EF550 : TripleArray_1407EFEA0
{
    EntryArray_1407EF550(const EntryArray_1407EF550& tOther)
    {
        pData = 0;
        nSize = 0;
        nCount = 0;
        Assign(tOther.pData, tOther.nSize);
    }

    void Assign(const Entry_1407EF550* pSource, unsigned int nSourceSize)
    {
        if (pSource && nSourceSize && sub_00000001407EFEA0(this, nSourceSize))
        {
            nSize = nSourceSize;
            Entry_1407EF550* pDst = pData;
            if (pDst)
            {
                unsigned int i = 0;
                do
                {
                    *pDst = *pSource;
                    ++i;
                    ++pDst;
                    ++pSource;
                } while (i < nSourceSize);
            }
        }
    }
};

struct PointerArray_1407EF550 : Array_1407E61B0
{
    PointerArray_1407EF550(const PointerArray_1407EF550& tOther)
    {
        pData = 0;
        nSize = 0;
        nCapacity = 0;
        Assign(tOther.pData, tOther.nSize);
    }

    void Assign(const void* pSource, unsigned int nSourceSize)
    {
        if (pSource && nSourceSize && sub_00000001407E61B0(this, nSourceSize))
        {
            nSize = nSourceSize;
            memcpy(pData, pSource, (unsigned long long)nSourceSize * sizeof(void*));
        }
    }
};

struct Shared_1407EF550
{
    void* pVtbl;                            // 0x00
    long nRefs;                             // 0x08
};

struct SharedPtr_1407EF550
{
    Shared_1407EF550* p;

    SharedPtr_1407EF550(const SharedPtr_1407EF550& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
};

struct Object_1407EF550
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    EntryArray_1407EF550 tEntries;          // 0x10
    PointerArray_1407EF550 tPointers;       // 0x20
    SharedPtr_1407EF550 tShared;            // 0x30
    int n38;                                // 0x38
    void* p40;                              // 0x40
    bool b48;                               // 0x48

    Object_1407EF550(const Object_1407EF550& tOther);
};

// 0x00000001407EF550
Object_1407EF550::Object_1407EF550(const Object_1407EF550& tOther) = default;
