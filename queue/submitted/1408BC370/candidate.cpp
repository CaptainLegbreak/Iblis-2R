#include <atomic>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
// The inlined operator new: installs the default allocator on first use.
static __forceinline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void* operator new(unsigned long long nSize, IAllocator* pAllocator) noexcept { return pAllocator->Alloc(nSize, 16); }

// The particle effect asset, counted by its users.
struct Resource_1408AAD30
{
    unsigned char a00[0xC4];
    std::atomic<int> nRefs;   // 0xC4
    void Release();   // 0x00000001408AAD30
};
struct AssetRef_1408BC370
{
    Resource_1408AAD30* pAsset;
    __forceinline AssetRef_1408BC370(Resource_1408AAD30* pNew)
    {
        pAsset = pNew;
        if (pAsset)
            pAsset->nRefs.fetch_add(1);
    }
    __forceinline AssetRef_1408BC370(const AssetRef_1408BC370& tOther) : pAsset(tOther.pAsset)
    {
        if (pAsset)
            pAsset->nRefs.fetch_add(1);
    }
    __forceinline ~AssetRef_1408BC370()
    {
        if (pAsset)
            pAsset->Release();
    }
};
struct Matrix_1408BC370
{
    float m[16];
};
struct Vector_1408BC370
{
    float x, y, z;
};
struct __declspec(align(16)) AlignedMatrix_1408BC370 : Matrix_1408BC370 {};
extern const AlignedMatrix_1408BC370 g_0000000141FA2680;   // 0x0000000141FA2680
// iblis: differs the identity matrix is named by its type here
extern const Vector_1408BC370 g_0000000141C48F70;   // 0x0000000141C48F70
// iblis: differs the zero vector, by its fields

struct List_1408BC370
{
    void* pFirst;
    void* pLast;
    void* pEnd;
    __forceinline List_1408BC370() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
};
// One playing particle effect (popcorn_instance.cpp).
struct Instance_1408BC370
{
    bool b00;                       // 0x00
    AssetRef_1408BC370 tAsset;      // 0x08
    AssetRef_1408BC370 tEffect;     // 0x10
    bool b18, b19, b1A, b1B;        // 0x18
    bool b1C;                       // 0x1C
    void* p20;                      // 0x20
    bool b28;                       // 0x28
    List_1408BC370 tList;           // 0x30
    Matrix_1408BC370 tCurrent;      // 0x48
    Matrix_1408BC370 tPrevious;     // 0x88
    Vector_1408BC370 vC8;           // 0xC8
    Vector_1408BC370 vD4;           // 0xD4
    __forceinline Instance_1408BC370(AssetRef_1408BC370 tNewAsset)
        : b00(false), tAsset(tNewAsset), tEffect(nullptr), tList()
    {
        b18 = true;
        b19 = false;
        b1A = false;
        b1B = false;
        b1C = true;
        p20 = nullptr;
        b28 = false;
        tCurrent = g_0000000141FA2680;
        tPrevious = g_0000000141FA2680;
        vC8 = g_0000000141C48F70;
        vD4 = g_0000000141C48F70;
    }
};
struct Creator_1408BC370
{
    Instance_1408BC370* sub_00000001408BC370(AssetRef_1408BC370 tAsset);
};

// Debug twin: 0x0000000142FDADD0 is the constructor, inlined here.
// 0x00000001408BC370
Instance_1408BC370* Creator_1408BC370::sub_00000001408BC370(AssetRef_1408BC370 tAsset)
{
    Resource_1408AAD30* const pAsset = tAsset.pAsset;
    return new (GetAllocator()) Instance_1408BC370(pAsset);
}
