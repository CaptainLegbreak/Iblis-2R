// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_1408DE280
{

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Block_1408DE280
{
    float aValues[12];
};

// A 64-byte element: an int, then a 48-byte block at 0x10.
struct Item_1408DE280
{
    int nKey;                               // 0x00
    char pad04[0xC];
    Block_1408DE280 tBlock;                 // 0x10

    Item_1408DE280& operator=(const Item_1408DE280& tOther)
    {
        nKey = tOther.nKey;
        tBlock = tOther.tBlock;
        return *this;
    }
};

struct Array_1404CF800
{
    Item_1408DE280* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bBorrowed : 1;           // set while pData is storage the array does not own
};

void* sub_00000001404CF800(Array_1404CF800* pThis, unsigned long long nRequired);   // 0x00000001404CF800

// Makes room for at least nRequired 64-byte elements: moves them to a bigger owned block and frees the old one
// when the array owned it.
// 0x00000001408DE280
static __declspec(noinline) void sub_00000001408DE280(Array_1404CF800* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        Item_1408DE280* pNew = (Item_1408DE280*)sub_00000001404CF800(pThis, nRequired);
        Item_1408DE280* pDest = pNew;
        Item_1408DE280* pEnd = pThis->pData + pThis->nCount;
        for (Item_1408DE280* pSrc = pThis->pData; pSrc != pEnd; ++pSrc, ++pDest)
            *pDest = *pSrc;
        if (!pThis->bBorrowed)
        {
            Item_1408DE280* pOld = pThis->pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pThis->bBorrowed = 0;
        pThis->pData = pNew;
    }
}

template<class A0, class A1> __forceinline void Call(A0&& a0, A1&& a1)
{
    sub_00000001408DE280((Array_1404CF800*)a0, (unsigned long long)a1);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140279320
{

// FNV-1a hash of a string, continued from nHash: each byte is xored in, then the hash is multiplied by the FNV prime.
// 0x0000000140279320
static __declspec(noinline) unsigned int sub_0000000140279320(const char* szText, unsigned int nHash)
{
    return *szText ? sub_0000000140279320(szText + 1, (nHash ^ (unsigned char)*szText) * 0x1000193) : nHash;
}

template<class A0, class A1> __forceinline unsigned int Call(A0&& a0, A1&& a1)
{
    return sub_0000000140279320((const char*)a0, (unsigned int)a1);
}
}
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

// The part of a granny variant and of its conversion that shows here; granny packs its structures to four bytes.
#pragma pack(push, 4)
struct Variant_1408DDAA0
{
    const void* pType;                      // 0x00
    const void* pObject;                    // 0x08
};
struct TrackGroup_1408DDAA0
{
    const char* szName;                     // 0x00
    char pad08[0x20];
    Variant_1408DDAA0 tExtendedData;        // 0x28
};
struct FileInfo_1408DDAA0
{
    char pad00[0x78];
    int nTrackGroups;                       // 0x78
    TrackGroup_1408DDAA0** ppTrackGroups;   // 0x7C
};
struct Conversion_1408DDAA0
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08
    void* p10 = nullptr;                    // 0x10
    int n18 = 1;                            // 0x18
    long long n1C = 1;                      // 0x1C
    void* pResult = nullptr;                // 0x24
    void* p2C = nullptr;                    // 0x2C
    void* p34 = nullptr;                    // 0x34

    Conversion_1408DDAA0() {}
    explicit Conversion_1408DDAA0(void* p) : pResult(p) {}
};
#pragma pack(pop)
struct Extents_1408DDAA0
{
    float vFirst[3];                        // 0x00
    float vSecond[3];                       // 0x0C
};
extern const char g_0000000141C1DE40[];   // 0x0000000141C1DE40
void sub_0000000140D8C1C0(Conversion_1408DDAA0* pConversion, const void* pType, const void* pObject, const void* pResultType, void* pResult);   // 0x0000000140D8C1C0
static __forceinline unsigned int Ask_sub_0000000140279320(const char* a0, unsigned int a1) { return (unsigned int)::Known_140279320::Call(a0, a1); }

struct NameId_1408DDAA0
{
    unsigned int nHash;                     // 0x00
    unsigned int nPad;                      // 0x04
};
struct Vec4_1408DDAA0
{
    float x, y, z, w;
};
struct __declspec(align(16)) Track_1408DDAA0
{
    TrackGroup_1408DDAA0* pGroup;           // 0x00
    NameId_1408DDAA0 tName;                 // 0x08
    Vec4_1408DDAA0 vFirst;                  // 0x10
    Vec4_1408DDAA0 vSecond;                 // 0x20
};
struct TrackNode_1408DDAA0
{
    unsigned int nKey;                      // 0x00
    Track_1408DDAA0 tTrack;                 // 0x10
};
struct TrackMap_1408DDAA0;
static __forceinline void Ask_sub_00000001408DE280(TrackMap_1408DDAA0* a0, long long a1) { ::Known_1408DE280::Call(a0, a1); }
TrackNode_1408DDAA0* sub_00000001408DE0E0(TrackMap_1408DDAA0* pMap, const NameId_1408DDAA0* pName);   // 0x00000001408DE0E0

struct Animation_1408DDAA0
{
    char pad000[0xC8];
    char nState;                            // 0x0C8
    char pad0C9[0xF];
    FileInfo_1408DDAA0* pFileInfo;          // 0x0D8
    char tTracks[0x20];                     // 0x0E0
};
void sub_00000001408DDD60(Animation_1408DDAA0* pAnimation);   // 0x00000001408DDD60

__forceinline unsigned int HashName(const char* szText)
{
    const unsigned char cFirst = *szText;
    return cFirst ? Ask_sub_0000000140279320(szText + 1, (cFirst ^ 0x811C9DC5u) * 0x1000193u) : 0x811C9DC5u;
}
__forceinline void Convert(const Variant_1408DDAA0& tVariant, const void* pType, Extents_1408DDAA0* pResult)
{
    Conversion_1408DDAA0 tConversion;
    tConversion.pResult = pResult;
    sub_0000000140D8C1C0(&tConversion, tVariant.pType, tVariant.pObject, pType, pResult);
}
__forceinline NameId_1408DDAA0 GetId(unsigned int nHash) { NameId_1408DDAA0 t; t.nHash = nHash; t.nPad = 0; return t; }
__forceinline unsigned int SetTrack(Track_1408DDAA0& tTrack, TrackGroup_1408DDAA0* pGroup)
{
    tTrack.pGroup = pGroup;
    const unsigned int nHash = HashName(pGroup->szName);
    tTrack.tName = GetId(nHash);
    Extents_1408DDAA0 tExtents = {};
    Convert(pGroup->tExtendedData, g_0000000141C1DE40, &tExtents);
    tTrack.vFirst = { tExtents.vFirst[0], tExtents.vFirst[1], tExtents.vFirst[2], 0.0f };
    tTrack.vSecond = { tExtents.vSecond[0], tExtents.vSecond[1], tExtents.vSecond[2], 0.0f };
    return nHash;
}

// Fills the table of an animation's track groups, by name, once its file is loaded, and marks the animation as ready.
// 0x00000001408DDAA0
void sub_00000001408DDAA0(Animation_1408DDAA0* pAnimation)
{
    FileInfo_1408DDAA0* const pInfo = pAnimation->pFileInfo;
    TrackMap_1408DDAA0* const pMap = reinterpret_cast<TrackMap_1408DDAA0*>(pAnimation->tTracks);
    Ask_sub_00000001408DE280(pMap, pInfo->nTrackGroups);
    for (int i = 0; i < pInfo->nTrackGroups; ++i)
    {
        Track_1408DDAA0 tTrack;
        tTrack.tName.nPad = 0;
        const unsigned int nKey = SetTrack(tTrack, pInfo->ppTrackGroups[i]);
        TrackNode_1408DDAA0* const pNode = sub_00000001408DE0E0(reinterpret_cast<TrackMap_1408DDAA0*>(pAnimation->tTracks), &tTrack.tName);
        pNode->tTrack = tTrack;
        pNode->nKey = nKey;
    }
    _InterlockedExchange8(&pAnimation->nState, 4);
    sub_00000001408DDD60(pAnimation);
}
