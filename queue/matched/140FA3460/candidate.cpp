// iblis: std:c++17
#include <xmmintrin.h>
// An index into an array; the shared invalid one means "none".
struct Index_140FADA00
{
    int nValue;
};
struct A1_140FADDD0
{
    float a[1];
};
extern Index_140FADA00 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the invalid index is an index object, not a plain int

extern float g_0000000141F78F58;   // 0x0000000141F78F58
// 0x0000000140FA6250
static __declspec(noinline) float* sub_0000000140FA6250(float* pResult)
{
    *pResult = g_0000000141F78F58;
    return pResult;
}

// Where an element lives: which storage, and its place there.
struct Place_140FADA00
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

struct Slot_140FADA00
{
    unsigned int n00;                       // 0x00
    Place_140FADA00 tPlace;                 // 0x04
};

struct Handles_140FADA00
{
    char aPad00[0x28];
    Slot_140FADA00** ppPages;               // 0x28: 128 slots each

    inline const Place_140FADA00& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

template<class T>
struct View_140FADA00
{
    const char* pData;
    unsigned int nStride;

    inline View_140FADA00() : pData(nullptr), nStride(0) {}
    inline View_140FADA00(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }
};

struct Stream_140FADA00
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_140FADA00<T> As() const
    {
        if (pData && (!nStride || nStride >= sizeof(T)) && nCount)
            return View_140FADA00<T>(pData, nCount, nStride);
        return View_140FADA00<T>();
    }
};

struct Storage_140FADA00
{
    char aPad00[0x28];
    Stream_140FADA00* pStreams;             // 0x28

    const Stream_140FADA00& Get(unsigned int nStream) const { return pStreams[nStream]; }
};

struct Storages_140FADA00
{
    char aPad00[0x38];
    Storage_140FADA00** ppStorages;         // 0x38

    template<class T>
    inline View_140FADA00<T> GetStream(unsigned int nStorage, Index_140FADA00 tStream) const
    {
        if (tStream.nValue != g_0000000141C48F60.nValue)
            return ppStorages[nStorage]->pStreams[(unsigned int)tStream.nValue].template As<T>();
        return View_140FADA00<T>();
    }
};

struct Decoded { unsigned int nElement; unsigned int nStorage; };
inline Decoded Decode(const Place_140FADA00& p) { return Decoded{p.GetElement(), p.GetStorage()}; }

// Reads one element's value of a stream; infinity without an element.
// 0x0000000140FADDD0
static __declspec(noinline) void sub_0000000140FADDD0(Index_140FADA00 tStream, const Handles_140FADA00* pHandles, Index_140FADA00 tHandle, const Storages_140FADA00* pStorages, float* pOut)
{
    if (tHandle.nValue != g_0000000141C48F60.nValue)
    {
        const Decoded t = Decode(pHandles->Find((unsigned int)tHandle.nValue));
        const unsigned int nElement = t.nElement;
        const unsigned int nStorage = t.nStorage;
        *(A1_140FADDD0*)pOut = pStorages->GetStream<A1_140FADDD0>(nStorage, tStream)[nElement];
        return;
    }
    float tDefault;
    *(A1_140FADDD0*)pOut = *(A1_140FADDD0*)sub_0000000140FA6250(&tDefault);
}

struct Id_140F9A720
{
    unsigned int n;
};
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Position_140FA3460
{
    float x, y, z;
};

// A row of values nStride bytes apart; without a stride there is one value.
template<class T>
struct Span_140FA3460
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    unsigned int GetSize() const { return nStride ? nStride * nCount : (unsigned int)sizeof(T); }
    T* GetEnd() const { return (T*)((char*)pData + GetSize()); }
};
template<class T>
inline T* Advance(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA3460
{
    char aPad00[8];
    Id_140F9A720 tId;                       // 0x08
};
struct Entries_140FA3460
{
    const Entry_140FA3460* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08
};
struct Resource_140FA3460
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Entries_140FA3460* GetEntries();   // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual const Storages_140FADA00* GetStorages();   // 0x50
};
struct Class_140FA3460
{
    char aPad00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA3460
{
    void* p00;                              // 0x00
    const Class_140FA3460* pClass;          // 0x08
    char aPad10[0x10];
    const Handles_140FADA00* pHandles;      // 0x20
    Resource_140FA3460* pResource;          // 0x28
};
struct Layer_140FA3460
{
    char aPad00[0x18];
    const Descriptor_140FA3460* pDescriptor;   // 0x18
};
struct Table_140F9A720
{
    const Layer_140FA3460* pLayer;          // 0x00
    void* p08;                              // 0x08
    Id_140F9A720* pIds;                     // 0x10
    unsigned int nCount;                    // 0x18
};

// A search between two radii, and the element it found.
struct D2Unk140FA6190
{
    float f00;                              // 0x00
    float f04;                              // 0x04
    float f08;                              // 0x08
    Index_140FADA00 n0C;                               // 0x0C
    unsigned char n10;                      // 0x10
    const void* p18;                        // 0x18, not set here
};
// 0x0000000140FA6190
static __declspec(noinline) D2Unk140FA6190* sub_0000000140FA6190(D2Unk140FA6190* p1, float f2, float f3)
{
    p1->n0C.nValue = -1;
    p1->n10 = 0;
    p1->f04 = f3 * f3;
    p1->f00 = f2 * f2;
    p1->f08 = (f3 * f3) * 1.05f;
    return p1;
}
void sub_0000000140FA6C30(const Handles_140FADA00* pHandles, const Position_140FA3460* pPosition, float fRadius, D2Unk140FA6190* pSearch);   // 0x0000000140FA6C30

inline Index_140FADA00 FindId(const Entries_140FA3460* pEntries, Id_140F9A720 tId)
{
    if (tId.n)
    {
        for (unsigned int i = 0; i < pEntries->nCount; ++i)
            if (tId.n == pEntries->pEntries[i].tId.n)
                return Index_140FADA00{(int)i};
    }
    return g_0000000141C48F60;
}

inline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
inline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }
// For each position, finds the nearest element between its two radii and writes that element's value of the stream with
// this id; false when the layer has no such stream. The sixth, seventh and ninth arguments aren't read.
// 0x0000000140FA3460
bool sub_0000000140FA3460(Span_140FA3460<float>* pOut, const Table_140F9A720* pTable, const Span_140FA3460<const Position_140FA3460>* pPositions, const Span_140FA3460<const float>* pFirst, const Span_140FA3460<const float>* pSecond, int n6, int n7, Id_140F9A720 tId, int p9)
{
    if (!pTable || !pTable->pLayer || !pTable->p08)
        return false;
    const Descriptor_140FA3460* pDescriptor = pTable->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const Handles_140FADA00* pHandles = pDescriptor->pHandles;
    if (!pHandles)
        return false;
    Resource_140FA3460* pResource = pDescriptor->pResource;
    const Storages_140FADA00* pStorages = pResource->GetStorages();
    const Index_140FADA00 tStream = FindId(pResource->GetEntries(), tId);
    if (tStream.nValue == g_0000000141C48F60.nValue)
        return false;
    float* pTo = pOut->pData;
    float* const pEnd = pOut->GetEnd();
    const Position_140FA3460* pPosition = pPositions->pData;
    const float* pA = pFirst->pData;
    const float* pB = pSecond->pData;
    while (pTo < pEnd)
    {
        const float fMin = Min(*pA, *pB);
        const float fMax = Max(*pA, *pB);
        D2Unk140FA6190 tSearch;
        sub_0000000140FA6190(&tSearch, fMin, fMax);
        sub_0000000140FA6C30(pHandles, pPosition, fMax, &tSearch);
        sub_0000000140FADDD0(tStream, pHandles, tSearch.n0C, pStorages, pTo);
        pPosition = Advance(pPosition, pPositions->nStride);
        pA = Advance(pA, pFirst->nStride);
        pB = Advance(pB, pSecond->nStride);
        ++pTo;
    }
    return true;
}
