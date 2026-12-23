// iblis: std:c++17
#include <xmmintrin.h>
// An index into an array; the shared invalid one means "none".
struct Index_141031CD0
{
    int nValue;
};
struct A1_1410320A0
{
    float a[1];
};
extern Index_141031CD0 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

extern float g_0000000142068548;   // 0x0000000142068548
// 0x000000014102A520
static __declspec(noinline) float* sub_000000014102A520(float* pResult)
{
    *pResult = g_0000000142068548;
    return pResult;
}

// Where an element lives: which storage, and its place there.
struct Place_141031CD0
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

struct Slot_141031CD0
{
    unsigned int n00;                       // 0x00
    Place_141031CD0 tPlace;                 // 0x04
};

struct Handles_141031CD0
{
    char aPad00[0x28];
    Slot_141031CD0** ppPages;               // 0x28: 128 slots each

    inline const Place_141031CD0& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

template<class T>
struct View_141031CD0
{
    const char* pData;
    unsigned int nStride;

    inline View_141031CD0() : pData(nullptr), nStride(0) {}
    inline View_141031CD0(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }
};

struct Stream_141031CD0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_141031CD0<T> As() const
    {
        if (pData && (!nStride || nStride >= sizeof(T)) && nCount)
            return View_141031CD0<T>(pData, nCount, nStride);
        return View_141031CD0<T>();
    }
};

struct Storage_141031CD0
{
    char aPad00[0x28];
    Stream_141031CD0* pStreams;             // 0x28

    const Stream_141031CD0& Get(unsigned int nStream) const { return pStreams[nStream]; }
};

struct Storages_141031CD0
{
    char aPad00[0x38];
    Storage_141031CD0** ppStorages;         // 0x38

    template<class T>
    inline View_141031CD0<T> GetStream(unsigned int nStorage, Index_141031CD0 tStream) const
    {
        if (tStream.nValue != g_0000000141D38140.nValue)
            return ppStorages[nStorage]->pStreams[(unsigned int)tStream.nValue].template As<T>();
        return View_141031CD0<T>();
    }
};

struct Decoded { unsigned int nElement; unsigned int nStorage; };
inline Decoded Decode(const Place_141031CD0& p) { return Decoded{p.GetElement(), p.GetStorage()}; }

// Reads one element's value of a stream; infinity without an element.
// 0x00000001410320A0
static __declspec(noinline) void sub_00000001410320A0(Index_141031CD0 tStream, const Handles_141031CD0* pHandles, Index_141031CD0 tHandle, const Storages_141031CD0* pStorages, float* pOut)
{
    if (tHandle.nValue != g_0000000141D38140.nValue)
    {
        const Decoded t = Decode(pHandles->Find((unsigned int)tHandle.nValue));
        const unsigned int nElement = t.nElement;
        const unsigned int nStorage = t.nStorage;
        *(A1_1410320A0*)pOut = pStorages->GetStream<A1_1410320A0>(nStorage, tStream)[nElement];
        return;
    }
    float tDefault;
    *(A1_1410320A0*)pOut = *(A1_1410320A0*)sub_000000014102A520(&tDefault);
}

struct Id_14101E9F0
{
    unsigned int n;
};
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only its 32-bit id is read here

struct Position_141027730
{
    float x, y, z;
};

// A row of values nStride bytes apart; without a stride there is one value.
template<class T>
struct Span_141027730
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    unsigned int GetSize() const { return nStride ? nStride * nCount : (unsigned int)sizeof(T); }
    T* GetEnd() const { return (T*)((char*)pData + GetSize()); }
};
template<class T>
inline T* Advance(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141027730
{
    char aPad00[8];
    Id_14101E9F0 tId;                       // 0x08
};
struct Entries_141027730
{
    const Entry_141027730* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08
};
struct Resource_141027730
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Entries_141027730* GetEntries();   // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual const Storages_141031CD0* GetStorages();   // 0x50
};
struct Class_141027730
{
    char aPad00[8];
    int nId;                                // 0x08
};
struct Descriptor_141027730
{
    void* p00;                              // 0x00
    const Class_141027730* pClass;          // 0x08
    char aPad10[0x10];
    const Handles_141031CD0* pHandles;      // 0x20
    Resource_141027730* pResource;          // 0x28
};
struct Layer_141027730
{
    char aPad00[0x18];
    const Descriptor_141027730* pDescriptor;   // 0x18
};
struct Table_14101E9F0
{
    const Layer_141027730* pLayer;          // 0x00
    void* p08;                              // 0x08
    Id_14101E9F0* pIds;                     // 0x10
    unsigned int nCount;                    // 0x18
};

// A search between two radii, and the element it found.
struct D2Unk14102A460
{
    float f00;                              // 0x00
    float f04;                              // 0x04
    float f08;                              // 0x08
    Index_141031CD0 n0C;                               // 0x0C
    unsigned char n10;                      // 0x10
    const void* p18;                        // 0x18, not set here
};
// 0x000000014102A460
static __declspec(noinline) D2Unk14102A460* sub_000000014102A460(D2Unk14102A460* p1, float f2, float f3)
{
    p1->n0C.nValue = -1;
    p1->n10 = 0;
    p1->f04 = f3 * f3;
    p1->f00 = f2 * f2;
    p1->f08 = (f3 * f3) * 1.05f;
    return p1;
}
void sub_000000014102AF00(const Handles_141031CD0* pHandles, const Position_141027730* pPosition, float fRadius, D2Unk14102A460* pSearch);   // 0x000000014102AF00

inline Index_141031CD0 FindId(const Entries_141027730* pEntries, Id_14101E9F0 tId)
{
    if (tId.n)
    {
        for (unsigned int i = 0; i < pEntries->nCount; ++i)
            if (tId.n == pEntries->pEntries[i].tId.n)
                return Index_141031CD0{(int)i};
    }
    return g_0000000141D38140;
}

inline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
inline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }
// For each position, finds the nearest element between its two radii and writes that element's value of the stream with
// this id; false when the layer has no such stream. The sixth, seventh and ninth arguments aren't read.
// 0x0000000141027730
bool sub_0000000141027730(Span_141027730<float>* pOut, const Table_14101E9F0* pTable, const Span_141027730<const Position_141027730>* pPositions, const Span_141027730<const float>* pFirst, const Span_141027730<const float>* pSecond, int n6, int n7, Id_14101E9F0 tId, int p9)
{
    if (!pTable || !pTable->pLayer || !pTable->p08)
        return false;
    const Descriptor_141027730* pDescriptor = pTable->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Handles_141031CD0* pHandles = pDescriptor->pHandles;
    if (!pHandles)
        return false;
    Resource_141027730* pResource = pDescriptor->pResource;
    const Storages_141031CD0* pStorages = pResource->GetStorages();
    const Index_141031CD0 tStream = FindId(pResource->GetEntries(), tId);
    if (tStream.nValue == g_0000000141D38140.nValue)
        return false;
    float* pTo = pOut->pData;
    float* const pEnd = pOut->GetEnd();
    const Position_141027730* pPosition = pPositions->pData;
    const float* pA = pFirst->pData;
    const float* pB = pSecond->pData;
    while (pTo < pEnd)
    {
        const float fMin = Min(*pA, *pB);
        const float fMax = Max(*pA, *pB);
        D2Unk14102A460 tSearch;
        sub_000000014102A460(&tSearch, fMin, fMax);
        sub_000000014102AF00(pHandles, pPosition, fMax, &tSearch);
        sub_00000001410320A0(tStream, pHandles, tSearch.n0C, pStorages, pTo);
        pPosition = Advance(pPosition, pPositions->nStride);
        pA = Advance(pA, pFirst->nStride);
        pB = Advance(pB, pSecond->nStride);
        ++pTo;
    }
    return true;
}
