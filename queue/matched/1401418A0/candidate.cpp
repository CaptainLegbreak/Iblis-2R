// Iblis-Codex: UNITSND_GetFootstepSound (0x004CAEB0, Source/D2Client/UNIT/UnitSnd.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"
#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
struct StringView
{
    const char* pText;                      // 0x00
    unsigned long long nSize;             // 0x08
};
// A string with a buffer of its own; the capacity's top bit is set while the text is in it.
template <int nBuffer>
struct FixedString
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[nBuffer + 1];              // 0x18

    __forceinline FixedString()
    {
        pData = aBuffer;
        nCapacity = 0x8000000000000000ull | nBuffer;
        nSize = 0;
        aBuffer[0] = 0;
    }
    __forceinline FixedString(const StringView& tText)
    {
        const unsigned long long nLength = tText.nSize;
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        const char* pText = tText.pText;
        nCapacity = 0x8000000000000000ull | nBuffer;
        reinterpret_cast<String_140035890*>(this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline ~FixedString()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    template <int n> __forceinline void Append(const FixedString<n>& tText)
    {
        reinterpret_cast<String_140035890*>(this)->append(tText.pData, tText.nSize);
    }
    __forceinline const char* c_str() const { return pData; }
    __forceinline void Append(const char* pText, unsigned long long nLength)
    {
        reinterpret_cast<String_140035890*>(this)->append(pText, nLength);
    }
    __forceinline void Append(const char* pText)
    {
        Append(pText, *pText ? strlen(pText) : 0);
    }
};

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct TileMaterial
{
    StringView tName;                       // 0x00
    char pad10[0x60 - 0x10];
};
struct Shared_140144890
{
    char aUnk0000[0x4250];
    TileMaterial* pMaterials;               // 0x4250
    unsigned long long nMaterials;          // 0x4258
    char aUnk4260[0x4688 - 0x4260];
    volatile long nRefCount;                // 0x4688
};
struct sub_0000000140BC7BB0_Object;
void sub_00000001408E62C0(Shared_140144890* pObject);   // 0x00000001408E62C0
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E4EBB0;   // 0x0000000141E4EBB0
extern _RTL_SRWLOCK g_0000000141E4EC48;                  // 0x0000000141E4EC48

struct SharedRef_0000000140532C30
{
    Shared_140144890* pObject;

    __forceinline SharedRef_0000000140532C30() : pObject(nullptr) {}
    __forceinline explicit SharedRef_0000000140532C30(Shared_140144890* p) : pObject(p) {}
    __forceinline SharedRef_0000000140532C30(const SharedRef_0000000140532C30& tOther) : pObject(tOther.pObject) {}
    __forceinline ~SharedRef_0000000140532C30()
    {
        Shared_140144890* p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            sub_00000001408E62C0(p);
            AcquireSRWLockExclusive(&g_0000000141E4EC48);
            sub_0000000140BC8180(&g_0000000141E4EBB0, reinterpret_cast<char*>(p));
            ReleaseSRWLockExclusive(&g_0000000141E4EC48);
        }
    }
};
SharedRef_0000000140532C30* sub_0000000140532C30(SharedRef_0000000140532C30* pThis, SharedRef_0000000140532C30* pOther);   // 0x0000000140532C30

__forceinline void SHARED_Delete(Shared_140144890* const& pObject)
{
    sub_00000001408E62C0(pObject);
    AcquireSRWLockExclusive(&g_0000000141E4EC48);
    sub_0000000140BC8180(&g_0000000141E4EBB0, reinterpret_cast<char*>(pObject));
    ReleaseSRWLockExclusive(&g_0000000141E4EC48);
}
struct RoomTilesRef
{
    Shared_140144890* pObject;

    __forceinline RoomTilesRef() : pObject(nullptr) {}
    __forceinline explicit RoomTilesRef(Shared_140144890* p) : pObject(p) {}
    __forceinline RoomTilesRef(const RoomTilesRef& tOther) : pObject(tOther.pObject) {}
    __forceinline ~RoomTilesRef()
    {
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
            SHARED_Delete(pObject);
    }
};
struct D2DrlgRoomStrc;
struct D2ActiveRoomStrc
{
    char pad00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char pad004[0xD8 - 4];
    unsigned long long pUnkD8;            // 0x0D8
};
struct RoomTiles
{
    SharedRef_0000000140532C30 Find(D2DrlgRoomStrc* pRoom);   // 0x000000014052F750
};
struct TileNode
{
    TileNode* pNext;                        // 0x00
    unsigned long long nKey;                // 0x08
    unsigned int nMaterial;                 // 0x10
};
struct TileIterator
{
    TileNode* pNode;
    TileNode** ppBucket;
    TileNode** ppEnd;

    TileIterator(TileNode* n, TileNode** b, TileNode** e) : pNode(n), ppBucket(b), ppEnd(e) {}
    bool operator!=(const TileIterator& o) const { return pNode != o.pNode; }
};
struct TileMap
{
    unsigned long long nBuckets;            // 0x00
    TileNode** ppBuckets;                   // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
    static __forceinline TileNode** FindLink(TileNode** ppLink, unsigned long long nKey)
    {
        TileNode* pNode = *ppLink;
        while (pNode)
        {
            if (nKey == pNode->nKey)
                break;
            ppLink = &pNode->pNext;
            pNode = *ppLink;
        }
        return ppLink;
    }
    __forceinline TileIterator end() { return TileIterator(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets); }
    __forceinline TileIterator find(const unsigned long long& nKey)
    {
        if (!ppBuckets)
            return end();
        TileNode** ppBucket = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        TileNode** ppLink = FindLink(ppBucket, nKey);
        if (!*ppLink)
            return end();
        return TileIterator(*ppLink, ppBucket, ppBuckets + nBuckets);
    }
};
struct TileView
{
    char pad000[0xFB0];
    TileMap tMaterials;                     // 0xFB0
};
struct Context_140544FD0
{
    char pad00[0x18];
    RoomTiles* p18;                         // 0x18, the tiles of each room
    TileView* pView;                        // 0x20
};
struct D2UnitSndPlayerStrc
{
    int nGetHitSound;                       // 0x00
    int nDeathSound;                        // 0x04
    int anEventSounds[8];                   // 0x08
    int nFootstep;                          // 0x28
};
struct MonSoundsRecord
{
    char pad00[0x54];
    int nFootstep;                          // 0x54
};

extern D2UnitSndPlayerStrc* const g_0000000141619940[8];   // 0x0000000141619940
extern bool g_0000000141D6826A;   // 0x0000000141D6826A
Context_140544FD0* sub_0000000140544FD0();   // 0x0000000140544FD0
int sub_0000000140140E60(D2UnitStrc* pUnit);   // 0x0000000140140E60
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140140DF0(D2UnitStrc* pUnit);   // 0x0000000140140DF0
MonSoundsRecord* sub_0000000140140F20(D2UnitStrc* pUnit);   // 0x0000000140140F20
// iblis: differs the same object, seen through the types this unit names
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_00000001400AB7F0(const char* szName);   // 0x00000001400AB7F0
int UNITSND_GetUnitFloorMaterial(D2UnitStrc* pUnit);   // 0x0000000140141670

inline D2UnitSndPlayerStrc* UNITSND_GetPlayerSoundRecord(unsigned int nClassId)
{
    D2_ASSERT(nClassId < 8);
    return g_0000000141619940[nClassId];
}
struct RoomTilesHolder
{
    Shared_140144890* pObject;
};
__forceinline Shared_140144890* UNITSND_GetRoomTiles(Context_140544FD0* pContext, D2UnitStrc* pUnit)
{
    RoomTilesHolder tTiles;
    tTiles.pObject = nullptr;
    RoomTiles* pRoomTiles = pContext->p18;
    if (!pUnit)
        return nullptr;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return nullptr;
    sub_0000000140532C30(reinterpret_cast<SharedRef_0000000140532C30*>(&tTiles), &pRoomTiles->Find(pRoom->data));
    return tTiles.pObject;
}

// The sound of a unit's footstep: the player's or monster's own, by what the floor is made of and whether it runs.
// 0x00000001401418A0
int UNITSND_GetFootstepSound(D2UnitStrc* pUnit, int bRun)
{
    int nSound;
    const int nType = sub_0000000140140E60(pUnit);
    if (nType == 0)
    {
        D2UnitSndPlayerStrc* pRecord = UNITSND_GetPlayerSoundRecord(sub_0000000140140DF0(pUnit));
        if (!pRecord)
            return 0;
        nSound = pRecord->nFootstep;
    }
    else if (nType == 1)
    {
        MonSoundsRecord* pMonSoundsTxtRecord = sub_0000000140140F20(pUnit);
        if (!pMonSoundsTxtRecord)
            return 0;
        nSound = pMonSoundsTxtRecord->nFootstep;
    }
    else
    {
        return 0;
    }

    if (!nSound)
        return 0;

    if ((*(char*)&g_0000000141D6826A))
    {
        TileView* pView = sub_0000000140544FD0()->pView;
        RoomTilesRef tTiles(UNITSND_GetRoomTiles(sub_0000000140544FD0(), pUnit));
        if (tTiles.pObject && pView)
        {
            const unsigned long long nKey = pUnit->pUnkD8;
            TileIterator it = pView->tMaterials.find(nKey);
            unsigned int nIndex;
            if (it.pNode && (nIndex = it.pNode->nMaterial) < tTiles.pObject->nMaterials)
            {
                if (tTiles.pObject->pMaterials[nIndex].tName.nSize)
                {
                    FixedString<0x10> tMaterial(tTiles.pObject->pMaterials[nIndex].tName);
                    FixedString<0x2F> tName;
                    switch (nSound)
                    {
                    case 0xAD0: tName.Append("medium_", 7); break;
                    case 0xB00: tName.Append("heavy_", 6); break;
                    default: tName.Append("light_", 6); break;
                    }
                    tName.Append(bRun ? "run_" : "walk_");
                    tName.Append(tMaterial);
                    tName.Append("_1", 2);
                    const int nTileSound = sub_00000001400AB7F0(tName.c_str());
                    if (nTileSound)
                        return nTileSound;
                }
            }
        }
    }

    const int nMaterial = UNITSND_GetUnitFloorMaterial(pUnit);
    if (nSound == 0xAA0 || nSound == 0xAD0 || nSound == 0xB00)
    {
        switch (nMaterial)
        {
        case 2: nSound += 4; break;
        case 3: nSound += 8; break;
        case 4: nSound += 0xC; break;
        case 5: nSound += 0x10; break;
        case 6: nSound += 0x14; break;
        }
        if (bRun)
            nSound += 0x18;
    }
    return nSound;
}
