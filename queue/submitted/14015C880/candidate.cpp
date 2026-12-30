#include <new>
template<class T, class I> __forceinline T& At1(T* p, I i) { return p[i]; }
template<class T, class I> __forceinline T& At2(I i, T* p) { return p[i]; }
template<class T, class I> __forceinline T& At3(T* const& p, const I& i) { return p[i]; }
template<class T, class I> __forceinline T& At4(T* p, I i) { return *(T*)((unsigned long long)p + i * sizeof(T)); }
template<class T, class I> __forceinline T& At5(T* p, I i) { return *(T*)(i * sizeof(T) + (unsigned long long)p); }
template<class T, class I> __forceinline T& At6(T* p, I i) { T* q = p; q += i; return *q; }
template<class T, class I> __forceinline T& At7(T* p, I i) { const unsigned long long n = i * sizeof(T); return *(T*)((char*)p + n); }
template<class T, class I> __forceinline T& At8(T* p, I i) { const long long n = (long long)i; T* const q = p; return *(n + q); }
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& At9(T* p, I i) { AtS<T> s = { p }; return s[i]; }
template<class T, class I> __forceinline T& AtA(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; return r[(long long)i]; }
template<class T, class I> __forceinline T& AtB(T* p, I i) { long long n = (long long)i; long long& r = n; return p[r]; }
template<class T, class I> __forceinline T& AtC(T* p, I i) { T* q = p; T*& r = q; return r[i]; }
template<class T, class I> __forceinline T& AtD(T* p, I i) { const T* q = p + i; return *(T*)q; }
template<class T, class I> __forceinline T& AtE(T* p, I i) { return *(T*)((char*)p - (-(long long)i * (long long)sizeof(T))); }
template<class T, class I> __forceinline T& AtF(T* p, I i) { union { T* q; unsigned long long n; } u; u.q = p; u.n += i * sizeof(T); return *u.q; }
template<class T, class I> __forceinline T& AtG(T* const& p, const I& i) { T* q = p; I n = i; return q[n]; }
template<class T, class I> __forceinline T& AtH(T* const& p, const I& i) { I n = i; T* q = p; return q[n]; }
template<class T, class I> struct AtP { T* b; I n; };
template<class T, class I> struct AtQ { I n; T* b; };
template<class T, class I> __forceinline T& AtI(T* p, I i) { AtP<T, I> s; s.b = p; s.n = i; const AtP<T, I>& r = s; return r.b[r.n]; }
template<class T, class I> __forceinline T& AtJ(T* p, I i) { AtQ<T, I> s; s.n = i; s.b = p; const AtQ<T, I>& r = s; return r.b[r.n]; }
template<class T, class I> __forceinline T& AtK(T* p, I i) { AtS<I> s; I n = i; s.b = &n; return p[*s.b]; }
template<class T, class I> __forceinline T& AtL(T* p, I i) { AtS<T> s; s.b = p; AtS<T>& r = s; r.b += i; return *r.b; }
template<class T, class I> __forceinline T& AtM(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; const long long n = (long long)i; const long long& k = n; return r.b[k]; }
template<class T, class I> __forceinline T& AtN(T* p, I i) { T* const* pp = &p; const I* pi = &i; return (*pp)[*pi]; }
template<class T, class I> __forceinline T& AtO(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>* r = &s; return *(T*)((unsigned long long)i * sizeof(T) + (unsigned long long)r->b); }
template<class T, class I> __forceinline T& AtR(T* p, I i) { AtS<T> s; s.b = p; T*& r = s.b; return r[i]; }
struct Unit;
struct D2InventoryStrc
{
    int dwSignature;                    // 0x00
    char pad04[0xC];
    Unit* pFirstItem;                       // 0x10
};
struct StaticPath
{
    char pad00[0x10];
    int nX;                                 // 0x10
    int y;                                 // 0x14
};
struct DynamicPath
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short y;                      // 0x06
};
struct ItemInvData
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Unit* pNextItem;                        // 0x10
};
struct ItemData
{
    char pad00[0x18];
    int flags;                         // 0x18
    char pad1C[0x39];
    char pad55[0x4B];
    ItemInvData tInvData;                   // 0xA0
};
struct Unit
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    unsigned int id;                        // 0x008
    int nMode;                              // 0x00C
    ItemData* pItemData;                    // 0x010
    char pad018[0x20];
    void* pDynamicPath;                     // 0x038
};
void* GetPlayerData(Unit* pUnit);   // 0x0000000140236970

#pragma pack(push, 1)
struct Offer_14015C880
{
    int nItemId;                            // 0x00
    int flags;                         // 0x04
    int nClassId;                           // 0x08
    unsigned short nX;                      // 0x0C
    unsigned short y;                      // 0x0E
    int n10;                                // 0x10
    unsigned char n14;                      // 0x14
    int n15;                                // 0x15

    Offer_14015C880(int nId, int nFile, int nClass, unsigned short x, unsigned short y, int n) : nItemId(nId), flags(nFile), nClassId(nClass), nX(x), y(y), n10(n), n14(0), n15(0) {}
};
#pragma pack(pop)
struct Offers_14015C880;
struct Array;
void sub_00000001401602D0(Array* pOffers, unsigned long long nCapacity);   // 0x00000001401602D0
struct Offers_14015C880
{
    Offer_14015C880* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Add(const int& nId, const int& nFile, const int& nClass, const unsigned short& nX, const unsigned short& y, const int& n)
    {
        if (nSize == nCapacity)
            sub_00000001401602D0(reinterpret_cast<Array*>(this), nCapacity + 1);
        new ((&AtM(pData, nSize))) Offer_14015C880(nId, nFile, nClass, nX, y, n);
        ++nSize;
    }
};

inline Unit* GetFirstItem(const D2InventoryStrc* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline int GetId(const Unit* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}
inline int GetFileIndex(const Unit* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    ItemData* pData = pItem->pItemData;
    if (!pData)
        return 0;
    return pData->flags;
}
inline int GetClass(const Unit* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->nClassId;
}
inline int GetX(const DynamicPath* pPath) { return pPath->nX; }
inline int GetY(const DynamicPath* pPath) { return pPath->y; }
inline int GetX(const Unit* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return static_cast<const StaticPath*>(pUnit->pDynamicPath)->nX;
    default:
        if (pUnit->pDynamicPath)
            return GetX(static_cast<const DynamicPath*>(pUnit->pDynamicPath));
        else
            return 0;
    }
}
inline int GetY(const Unit* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return static_cast<const StaticPath*>(pUnit->pDynamicPath)->y;
    default:
        if (pUnit->pDynamicPath)
            return GetY(static_cast<const DynamicPath*>(pUnit->pDynamicPath));
        else
            return 0;
    }
}
inline ItemInvData* GetInvData(Unit* pItem)
{
    if (pItem->dwUnitType != 4)
        return nullptr;
    ItemData* pData = pItem->pItemData;
    if (!pData)
        return nullptr;
    return &pData->tInvData;
}
inline Unit* GetNextItem(Unit* pItem)
{
    if (!pItem)
        return nullptr;
    if (pItem->dwUnitType != 4)
        return nullptr;
    ItemInvData* pInvData = GetInvData(pItem);
    if (!pInvData)
        return nullptr;
    return pInvData->pNextItem;
}

// Adds the items that a unit holds to the list of a trade, with what each of them holds after it.
// 0x000000014015C880
void sub_000000014015C880(Unit* pOwner, Offers_14015C880* pOffers)
{
    D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(GetPlayerData(pOwner));
    if (!pInventory)
        return;
    for (Unit* pItem = GetFirstItem(pInventory); pItem; pItem = GetNextItem(pItem))
    {
        pOffers->Add(GetId(pItem), GetFileIndex(pItem), GetClass(pItem), static_cast<unsigned short>(GetX(pItem)), static_cast<unsigned short>(GetY(pItem)), GetId(pOwner));
        sub_000000014015C880(pItem, pOffers);
    }
}
