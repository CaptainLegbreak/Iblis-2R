// Copy constructor: two plain words, an array of 0x18-byte entries and an array of pointers (each copied into
// storage of exactly the source's size), a reference-counted pointer, and the trailing fields.
#include <new>
#include <intrin.h>
#include <cstring>

struct Entry_14077E430
{
    float a[4];                             // 0x00
    double f10;                             // 0x10
};

struct TripleArray_14077ED80
{
    Entry_14077E430* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCount;                    // 0x0C
};

bool sub_000000014077ED80(TripleArray_14077ED80* pArray, unsigned int nCount);   // 0x000000014077ED80

struct Array_140775090
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090

struct EntryArray_14077E430 : TripleArray_14077ED80
{
    EntryArray_14077E430(const EntryArray_14077E430& tOther)
    {
        pData = 0;
        nSize = 0;
        nCount = 0;
        Assign(tOther.pData, tOther.nSize);
    }

    void Assign(const Entry_14077E430* pSource, unsigned int nSourceSize)
    {
        if (pSource && nSourceSize && sub_000000014077ED80(this, nSourceSize))
        {
            nSize = nSourceSize;
            Entry_14077E430* pDst = pData;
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

struct PointerArray_14077E430 : Array_140775090
{
    PointerArray_14077E430(const PointerArray_14077E430& tOther)
    {
        pData = 0;
        nSize = 0;
        nCapacity = 0;
        Assign(tOther.pData, tOther.nSize);
    }

    void Assign(const void* pSource, unsigned int nSourceSize)
    {
        if (pSource && nSourceSize && sub_0000000140775090(this, nSourceSize))
        {
            nSize = nSourceSize;
            memcpy(pData, pSource, (unsigned long long)nSourceSize * sizeof(void*));
        }
    }
};

struct Shared_14077E430
{
    void* pVtbl;                            // 0x00
    long nRefs;                             // 0x08
};

struct SharedPtr_14077E430
{
    Shared_14077E430* p;

    SharedPtr_14077E430(const SharedPtr_14077E430& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
};

struct Object_14077E430
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    EntryArray_14077E430 tEntries;          // 0x10
    PointerArray_14077E430 tPointers;       // 0x20
    SharedPtr_14077E430 tShared;            // 0x30
    int n38;                                // 0x38
    void* p40;                              // 0x40
    bool b48;                               // 0x48

    Object_14077E430(const Object_14077E430& tOther);
};

// 0x000000014077E430
Object_14077E430::Object_14077E430(const Object_14077E430& tOther) = default;
