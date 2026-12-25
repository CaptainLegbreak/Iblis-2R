#include <xmmintrin.h>
// Builds one stream of a mesh section: gathers where every enabled target writes its copy of the stream, then runs the copy.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void FreeMemory_140E69960(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Place_140E69960 {};
__forceinline void* operator new(unsigned long long, void* pMemory, Place_140E69960) noexcept { return pMemory; }
__forceinline void operator delete(void*, void*, Place_140E69960) noexcept {}


// Where one target writes: the start and the stride.
struct Dest_140E69960
{
    unsigned char* pData;                   // 0x00
    unsigned int nStride;                   // 0x08
    unsigned int nOffset;                   // 0x0C

    __forceinline Dest_140E69960(const Dest_140E69960& o) { _mm_storeu_ps((float*)this, _mm_loadu_ps((const float*)&o)); }
    __forceinline Dest_140E69960(void* p, unsigned int nTheStride, unsigned int nTheOffset) : pData((unsigned char*)p), nStride(nTheStride), nOffset(nTheOffset) {}
};

// A growable array that keeps its first 32 elements inside itself.
struct SmallArray_140E6B8E0
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        struct
        {
            Dest_140E69960* pElements;      // 0x08
            unsigned int nCapacity;         // 0x10
        } tHeap;
        unsigned char aInline[32 * 0x10 + 7];
    };

    bool sub_0000000140E6B8E0(unsigned int nNew);   // 0x0000000140E6B8E0

    __forceinline SmallArray_140E6B8E0() : nCountAndFlag(0) {}
    __forceinline ~SmallArray_140E6B8E0()
    {
        nCountAndFlag &= 0x80000000;
        if (IsHeap())
        {
            Dest_140E69960* pOld = Elements();
            if (pOld)
                FreeMemory_140E69960(pOld);
        }
    }
    __forceinline bool IsHeap() const { return (unsigned char)(nCountAndFlag >> 31) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline void SetCount(unsigned int nNew) { nCountAndFlag = (nCountAndFlag & 0x80000000) | nNew; }
    __forceinline unsigned int Capacity() const
    {
        unsigned int nCapacity = tHeap.nCapacity;
        if (!IsHeap())
            nCapacity = 32;
        return nCapacity;
    }
    __forceinline Dest_140E69960* Elements()
    {
        return (nCountAndFlag & 0x80000000) ? tHeap.pElements : (Dest_140E69960*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    __forceinline void Reserve(unsigned int nNew)
    {
        if (nNew > 32)
            sub_0000000140E6B8E0(nNew);
    }
    __forceinline Dest_140E69960& operator[](unsigned int n) { return Elements()[n]; }
    __forceinline bool Grow(unsigned int nNeed)
    {
        if (nNeed <= 32 && !IsHeap())
            return true;
        unsigned int nGrown = nNeed ? nNeed + (nNeed >> 1) + 8 : 8;
        return nGrown >= nNeed && sub_0000000140E6B8E0(nGrown);
    }
    __forceinline void Add(const Dest_140E69960& tNew)
    {
        unsigned int nOld = Count();
        if (nOld >= Capacity() && !Grow(nOld + 1))
            return;
        SetCount(nOld + 1);
        Dest_140E69960* pAt = Elements() + nOld;
        new (pAt, Place_140E69960()) Dest_140E69960(tNew);
    }
};

struct Slice_140E69960
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline Slice_140E69960(unsigned char* p, unsigned int n, unsigned int nTheStride) : pData(p), nCount(n), nStride(nTheStride) {}
    __forceinline bool Empty() const { return !pData || !nCount; }
    __forceinline unsigned char* At(unsigned int n) const { return pData + n * nStride; }
    __forceinline Slice_140E69960(const Slice_140E69960& o) { _mm_storeu_ps((float*)this, _mm_loadu_ps((const float*)&o)); }
};
struct DestSlice_140E69960
{
    Dest_140E69960* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline DestSlice_140E69960(Dest_140E69960* p, unsigned int n, unsigned int nTheStride) : pData(p), nCount(n), nStride(nTheStride) {}
    __forceinline DestSlice_140E69960(const DestSlice_140E69960& o) { _mm_storeu_ps((float*)this, _mm_loadu_ps((const float*)&o)); }
};
struct CopyArgs_140E6B390
{
    Slice_140E69960 tOut;                   // 0x00
    Slice_140E69960 tRecords;               // 0x10
    DestSlice_140E69960 tDests;             // 0x20

    __forceinline CopyArgs_140E6B390(const Slice_140E69960& a, const Slice_140E69960& b, const DestSlice_140E69960& c) : tOut(a), tRecords(b), tDests(c) {}
};
void sub_0000000140E6B390(void* pUnused, const CopyArgs_140E6B390& tArgs);   // 0x0000000140E6B390

struct Header_140E69960
{
    char pad00[0x1C];
    unsigned int nBase;                     // 0x1C
};
struct Range_140E69960
{
    Header_140E69960* pHeader;              // 0x00
    unsigned int nFirstRecord;              // 0x08
    unsigned int nFirst;                    // 0x0C
    unsigned int n10;
    unsigned int nRecords;                  // 0x14
    unsigned int nMax;                      // 0x18
};
struct StreamDesc_140E69960
{
    unsigned int n00;
    unsigned int nStream;                   // 0x04
    unsigned int n08;
};
struct Layout_140E69960
{
    char pad00[0x20];
    StreamDesc_140E69960* pStreams;         // 0x20
};
struct Batch_140E69960
{
    char pad00[0x0C];
    unsigned int nGranularity;              // 0x0C
};
struct Records_140E69960
{
    char pad00[0x20];
    unsigned char* pData;                   // 0x20
    unsigned int n28;
    unsigned int nStride;                   // 0x2C
};
struct Section_140E69960
{
    Layout_140E69960* pLayout;              // 0x00
    Batch_140E69960* pBatch;                // 0x08
    Records_140E69960* pRecords;            // 0x10
};
struct Lookup_140E69960
{
    long long* pOffsets;                    // 0x00
    long long n08;
    unsigned int nKey;                      // 0x10
};
struct Shared_140E69960
{
    char aData[0x40];
};
struct Source_140E69960
{
    char pad00[0x38];
    unsigned int nLookups;                  // 0x38
    Lookup_140E69960* pLookups;             // 0x40
    char pad48[8];
    Shared_140E69960* pShared;              // 0x50

    __forceinline long long* Find(unsigned int nKey)
    {
        Lookup_140E69960* pEnd = pLookups + nLookups;
        for (Lookup_140E69960* p = pLookups; p != pEnd; ++p)
            if (p->nKey == nKey)
                return p->pOffsets;
        return nullptr;
    }
};
struct Memory_140E69960
{
    char pad00[0x10];
    unsigned char* pData;                   // 0x10
};
struct Target_140E69960
{
    Memory_140E69960* pMemory;              // 0x00
    unsigned int n08;
    unsigned int nStride;                   // 0x0C
    unsigned int n10;
    unsigned int nKey;                      // 0x14
    Source_140E69960* pSource;              // 0x18
    char pad20[0x18];
    bool bSkip;                             // 0x38
    char pad39[7];
};
struct StreamInfo_140E69960
{
    unsigned int nOffset;
    unsigned int n04;
    unsigned int n08;
};
struct Targets_140E69960
{
    char pad00[0x28];
    StreamInfo_140E69960* pStreams;         // 0x28
    char pad30[0x30];
    Target_140E69960* pTargets;             // 0x60
    unsigned int nTargets;                  // 0x68

    __forceinline Target_140E69960* At(unsigned int i) const { return i >= nTargets ? nullptr : &pTargets[i]; }
};
struct Out_140E69960
{
    char pad00[8];
    Slice_140E69960 tSlice;                 // 0x08
};
struct Outs_140E69960
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline Out_140E69960& operator[](unsigned int n) { return *(Out_140E69960*)(pData + n * nStride); }
};
struct Builder_140E69960
{
    Range_140E69960* pRange;                // 0x00
    Section_140E69960* pSection;            // 0x08
    Targets_140E69960* pTargets;            // 0x10

    void sub_0000000140E69960(Outs_140E69960& tOuts, unsigned int nOut, unsigned int nStream);
};

// Which of a target's streams the section reads.
struct Index_140E69960
{
    unsigned int n;
};

// 0x0000000140E69960
void Builder_140E69960::sub_0000000140E69960(Outs_140E69960& tOuts, unsigned int nOut, unsigned int nStream)
{
    Out_140E69960& tOut = tOuts[nOut];
    unsigned int nCount = tOut.tSlice.nCount;
    if (pRange->pHeader->nBase + pRange->nFirst >= nCount)
        return;
    nCount = nCount - pRange->pHeader->nBase - pRange->nFirst;
    {
        unsigned int nAll = nCount;
        nCount = *(nAll < pRange->nMax ? &nAll : &pRange->nMax);
    }
    if (!nCount)
        return;
    Slice_140E69960 tSlice = tOut.tSlice;
    Section_140E69960* pTheSection = pSection;
    nCount -= nCount % pTheSection->pBatch->nGranularity;
    if (!tSlice.pData || !tSlice.nCount)
        return;

    Layout_140E69960* pLayout = pSection->pLayout;
    SmallArray_140E6B8E0 tDests;
    Index_140E69960 tSource;
    tSource.n = pLayout->pStreams[nStream].nStream;
    tDests.Reserve(pTargets->nTargets);
    for (unsigned int i = 0; i < pTargets->nTargets; ++i)
    {
        Target_140E69960* pTarget = i >= pTargets->nTargets ? nullptr : &pTargets->pTargets[i];
        if (pTarget->bSkip)
            continue;
        Source_140E69960* pSource = pTarget->pSource;
        unsigned int nKey = pTarget->nKey;
        long long nWhere = pSource->Find(nKey)[tSource.n];
        void* pWhere = nWhere < 0 ? (void*)&pSource->pShared[(unsigned int)~nWhere] : (void*)(pTarget->pMemory->pData + nWhere);
        tDests.Add(Dest_140E69960(pWhere, pTarget->nStride, pTargets->pStreams[tSource.n].nOffset));
    }

    unsigned int nDests = tDests.Count();
    DestSlice_140E69960 tDestSlice(tDests.Elements(), nDests, sizeof(Dest_140E69960));
    Records_140E69960* pRecords = pSection->pRecords;
    Range_140E69960* pTheRange = pRange;
    Slice_140E69960 tRecordSlice(pRecords->pData + pTheRange->nFirstRecord * pRecords->nStride, pTheRange->nRecords, pRecords->nStride);
    Slice_140E69960 tOutSlice(tSlice.At(pTheRange->nFirst + pTheRange->pHeader->nBase), nCount, tSlice.nStride);
    CopyArgs_140E6B390 tArgs(tOutSlice, tRecordSlice, tDestSlice);
    // non-original: the callee never reads its first argument and the original sets nothing for it, so its value is not known
    sub_0000000140E6B390(nullptr, tArgs);
}
