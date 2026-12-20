// Copy-constructs an object holding a shared reference and an array of shared references: adds a reference for the
// head and for each copied element.
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Shared_140F97C40
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Ref_140F97C40
{
    Shared_140F97C40* p;

    Ref_140F97C40(const Ref_140F97C40& o) : p(o.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
};

struct Array_1407E61B0
{
    Ref_140F97C40* pData;                   // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
void sub_00000001407E6130(Ref_140F97C40* pData, void* pUnused, int nCount);   // 0x00000001407E6130
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0

inline void* operator new(unsigned long long, void* p) { return p; }

struct Object_140F97C40
{
    Ref_140F97C40 tHead;                    // 0x00
    Array_1407E61B0 tArray;                 // 0x08

    Object_140F97C40(const Object_140F97C40& o);
};

// 0x0000000140F97C40
Object_140F97C40::Object_140F97C40(const Object_140F97C40& o) : tHead(o.tHead)
{
    tArray.pData = nullptr;
    tArray.nSize = 0;
    tArray.nCapacity = 0;
    const Ref_140F97C40* pSource = o.tArray.pData;
    unsigned int nSource = o.tArray.nSize;
    if (!pSource)
        return;
    sub_00000001407E6130(tArray.pData, (void*)&o.tArray, tArray.nSize);
    tArray.nSize = 0;
    if (nSource == 0)
        return;
    if (nSource > tArray.nCapacity && !sub_00000001407E61B0(&tArray, nSource))
        return;
    Ref_140F97C40* pDest = tArray.pData;
    tArray.nSize = nSource;
    for (unsigned int i = 0; i < nSource; ++i)
        new (&pDest[i]) Ref_140F97C40(pSource[i]);
}
