// iblis: std:c++17
#include <intrin.h>
struct UI {char unknown00[0xB8];bool pending,bEnabled;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328
struct Direction_1405FC1C0 {int nCount;char padding[252];};
extern const Direction_1405FC1C0 g_00000001415CBD10[]; // 0x00000001415CBD10
struct FirstSprite_1405FC1C0 {char padding[0xC0];int nHeight;char gapC4[12];int nWidth;};
struct SecondSprite_1405FC1C0 {char padding[0x10];unsigned int nMask;int nFrame;unsigned int aOffsets[1];};
struct Frame_1405FC1C0 {unsigned int unknown;int nWidth,nHeight;};
inline bool SpriteMode_1405FC1C0() {if(g_0000000141E076A8)return g_0000000141E076A8->bEnabled;return g_0000000141DEF328>0.0f;}
// non-original: names the observed guarded first-set-bit ordinal operation.
inline unsigned int FirstBitOrdinal_1405FC1C0(unsigned int mask) {if(mask){unsigned long index;_BitScanForward(&index,mask);return index+1;}return 0;}
// non-original: the scan's result slot starts at zero (the original stores it before the bsf).
inline unsigned int FirstBitOrdinal_1405F4570(unsigned int mask) {if(mask){unsigned long index=0;_BitScanForward(&index,mask);return index+1;}return 0;}

struct Size_1405F4570
{
    int nWidth;
    int nHeight;
    Size_1405F4570() : nWidth(0), nHeight(0) {}
    Size_1405F4570(int w, int h) : nWidth(w), nHeight(h) {}
};


struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Sprite;
void sub_00000001405F42B0(Sprite* pSprite, const char* szPath, void* pExtra);   // 0x00000001405F42B0
// iblis: differs types of this unit
void sub_00000001405F4490(Sprite* pSprite);   // 0x00000001405F4490
// iblis: differs types of this unit

// The callees' verified bodies, so the compiler knows which registers they leave alone (LTCG knew).
namespace
{
struct SpriteHolder_1405F4570
{
    FirstSprite_1405FC1C0* pFirst;
    SecondSprite_1405FC1C0* pSecond;

    Size_1405F4570 GetFrameSize(int nDirection) const;
};

// The size of one direction's frame: the HD sprite's own size, or the SD sprite's frame for that direction.
// 0x00000001405F4570
__declspec(noinline) Size_1405F4570 SpriteHolder_1405F4570::GetFrameSize(int nDirection) const
{
    Size_1405F4570 tSize;
    if (SpriteMode_1405FC1C0())
    {
        if (pFirst)
            tSize = Size_1405F4570(pFirst->nWidth, pFirst->nHeight);
    }
    else if (pSecond)
    {
        unsigned int index = FirstBitOrdinal_1405F4570(pSecond->nMask);
        int frame = g_00000001415CBD10[index].nCount * pSecond->nFrame + nDirection;
        unsigned int offset = pSecond->aOffsets[frame];
        const Frame_1405FC1C0* p = (const Frame_1405FC1C0*)((const char*)pSecond + offset);
        tSize = Size_1405F4570(p->nWidth, p->nHeight);
    }
    return tSize;
}

}
struct Sprite : SpriteHolder_1405F4570
{
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Alloc(nSize, 16); }
    static void operator delete(void* p) { GetAllocator()->Free(p); }
    Sprite(const char* szPath) { pFirst = nullptr; pSecond = nullptr; sub_00000001405F42B0(this, szPath, nullptr); }
    ~Sprite() { sub_00000001405F4490(this); }
};
template <class T> inline void Delete(T* p)
{
    delete p;
}
struct SpriteOwner
{
    Sprite* p;
    explicit SpriteOwner(Sprite* pNew) : p(pNew) {}
    ~SpriteOwner() { Delete(p); }
};

// The measures of a glyph, in 64ths of a pixel.
struct ButtonIcon
{
    unsigned short n00;                     // 0x00
    unsigned short nId;                     // 0x02
    int nWidth;                             // 0x04
    int nHeight;                            // 0x08
    int nHoriBearingX;                      // 0x0C
    int nHoriBearingY;                      // 0x10
    int nHoriAdvance;                       // 0x14
    int nVertBearingX;                      // 0x18
    int nVertBearingY;                      // 0x1C
    int nVertAdvance;                       // 0x20
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct VTable_140666000
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};
// A node of the map from a button's icon to the sprite it shows, which the node owns.
struct Node_140666000
{
    Node_140666000* pNext;                  // 0x00
    ButtonIcon* pKey;                       // 0x08
    Sprite* pSprite;                        // 0x10
};
Node_140666000* sub_00000001406656F0(Node_140666000* pNode);   // 0x00000001406656F0
// iblis: differs types of this unit
struct BlzHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140666000** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzHashTable g_141999F90;   // 0x0000000141999F90
// iblis: differs the nodes are seen with the sprite they hold

inline unsigned long long Hash(ButtonIcon* const& key)
{
    unsigned long long h = (unsigned long long)key;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

// Rehashes the global map at 0x141999F90.
// 0x140666510
static __declspec(noinline) void sub_140666510(BlzHashTable* pUnused, unsigned long long nRequested)
{
    BlzHashTable* pMap = &g_141999F90;
    const float fSize = (float)pMap->nSize;
    unsigned long long nMinimum = (unsigned long long)(fSize / pMap->fMaxLoadFactor);
    if (fSize > (float)nMinimum * pMap->fMaxLoadFactor)
        ++nMinimum;
    if (nMinimum < nRequested)
        nMinimum = nRequested;

    unsigned long long nBuckets = 8;
    while (nBuckets < nMinimum)
        nBuckets += nBuckets;

    if (nBuckets == pMap->nBucketCount && pMap->ppBuckets)
        return;

    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_140666000** ppNewBuckets = static_cast<Node_140666000**>(pfAlloc(pAllocator, nBuckets * sizeof(Node_140666000*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            Node_140666000* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = Hash(pNode->pKey);
                Node_140666000** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                Node_140666000* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    Node_140666000** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}

inline Node_140666000** FindLink(Node_140666000** link, ButtonIcon* key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->pKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Iterator_140666000
{
    Node_140666000* pNode;                  // 0x00
    Node_140666000** ppBucket;              // 0x08
    Node_140666000** ppEnd;                 // 0x10
    Iterator_140666000(Node_140666000* node, Node_140666000** bucket, Node_140666000** end) : pNode(node), ppBucket(bucket), ppEnd(end) {}
};
struct InsertResult_140666000
{
    Iterator_140666000 it;                  // 0x00
    bool bInserted;                         // 0x18
    InsertResult_140666000(const Iterator_140666000& i, bool b) : it(i), bInserted(b) {}
};

struct SpriteMap_140666000 : BlzHashTable
{
    InsertResult_140666000 Emplace(ButtonIcon* const& key, SpriteOwner& value);
};

// Puts a button's icon with its sprite into the global map; the sprite moves into the new node.
// 0x0000000140666000
__declspec(noinline) InsertResult_140666000 SpriteMap_140666000::Emplace(ButtonIcon* const& key, SpriteOwner& value)
{
    BlzHashTable& tMap = g_141999F90;
    if (!tMap.ppBuckets)
        sub_140666510(nullptr, tMap.nBucketCount);
    auto allocator = sub_0000000140B3AC60();
    auto allocate = (*reinterpret_cast<VTable_140666000**>(allocator))->Allocate;
    auto node = static_cast<Node_140666000*>(allocate(allocator, sizeof(Node_140666000), 16));
    node->pNext = nullptr;
    node->pKey = key;
    Sprite* pSprite = value.p;
    value.p = nullptr;
    node->pSprite = pSprite;
    ButtonIcon* const& nodeKey = node->pKey;
    auto bucket = &tMap.ppBuckets[Hash(nodeKey) & (tMap.nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        sub_00000001406656F0(node);
        sub_0000000140B3AC60()->Free(node);
        return InsertResult_140666000(Iterator_140666000(existing, bucket, tMap.ppBuckets + tMap.nBucketCount), false);
    }

    node->pNext = nullptr;
    *link = node;
    ++tMap.nSize;
    const float fSize = (float)tMap.nSize;
    // Non-original: a loop that leaves no code; it keeps the load of the bucket count behind the conversion.
    for (int nOnce = 1; nOnce; --nOnce) {}
    if (fSize / (float)tMap.nBucketCount > tMap.fMaxLoadFactor)
    {
        sub_140666510(nullptr, tMap.nBucketCount * 2);
        bucket = &tMap.ppBuckets[Hash(node->pKey) & (tMap.nBucketCount - 1)];
    }
    return InsertResult_140666000(Iterator_140666000(node, bucket, tMap.ppBuckets + tMap.nBucketCount), true);
}

static inline int ToFixed(float f) { return (int)(f * 64.0f); }
static inline int WidthOf(Sprite* p) { return p->GetFrameSize(0).nWidth; }
static inline int HeightOf(Sprite* p) { return p->GetFrameSize(0).nHeight; }

static inline Node_140666000* AddSprite(const char* szPath, ButtonIcon* pIcon)
{
    SpriteOwner tSprite(new Sprite(szPath));
    ButtonIcon* pKey = pIcon;
    // Neither the map's emplace nor its rehash reads the map it is given (each names the one global map), and the original
    // sets no first argument; the value passed here is not known and only settles which registers the others get.
    return ((SpriteMap_140666000*)szPath)->Emplace(pKey, tSprite).it.pNode;
}
// Loads a button's picture, keeps it with its icon and fills in the icon's measures.
// 0x0000000140660F80
__declspec(noinline) void sub_0000000140660F80(const char* szPath, ButtonIcon* pIcon, unsigned short nId, float fScale)
{
    Node_140666000* pNode = AddSprite(szPath, pIcon);
    pIcon->nWidth = ToFixed((float)WidthOf(pNode->pSprite) * fScale);
    pIcon->nHeight = ToFixed((float)HeightOf(pNode->pSprite) * fScale);
    pIcon->nHoriBearingX = 0;
    pIcon->nHoriBearingY = 0;
    pIcon->nHoriAdvance = ToFixed((float)WidthOf(pNode->pSprite) * fScale);
    pIcon->nVertBearingX = 0;
    pIcon->nVertBearingY = 0;
    pIcon->nVertAdvance = ToFixed((float)HeightOf(pNode->pSprite) * fScale);
    pIcon->nId = nId;
}
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Channel_0000000140137FD0
{
    int bActive;                            // 0x00
    int nType;                              // 0x04
    char pad0x08[8];
    long long nDeviceId;                    // 0x10
};
extern Channel_0000000140137FD0 g_0000000141C2D670[8];   // 0x0000000141C2D670
// iblis: differs this unit reads the type that sits in the padding of the other view
unsigned char sub_0000000140135F10(unsigned int nDevice);   // 0x0000000140135F10

// A string with room for fifteen characters of its own; the capacity's top bit marks storage it doesn't own.
struct String16
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aStorage[16];                      // 0x18
    String16()
    {
        pData = aStorage;
        nLength = 0;
        nCapacity = 0x800000000000000Full;
        aStorage[0] = 0;
    }
    ~String16()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0

struct ButtonName { const char* sz; };

static inline int ControllerType(int nPlayer)
{
    char nChannel = sub_0000000140135F10(nPlayer);
    if ((unsigned char)nChannel <= 7)
        return g_0000000141C2D670[nChannel].nType;
    return 9;
}

// Loads the picture of a controller button for the kind of controller in use.
// 0x0000000140661150
void sub_0000000140661150(ButtonName* pName, ButtonIcon* pIcon, unsigned short nId, float fScale)
{
    const char* szKind;
    switch (ControllerType(g_PlayerIndex))
    {
    case 2:
        szKind = "ps4";
        break;
    case 3:
        szKind = "ps5";
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        szKind = "switch";
        break;
    case 8:
        szKind = "steam";
        break;
    case 0:
    case 1:
    default:
        szKind = "xbox";
        break;
    }
    String16 sPath;
    sub_0000000140084AD0(&sPath, "Controller/ControllerButtons/%s/%s", szKind, pName->sz);
    sub_0000000140660F80(sPath.pData, pIcon, nId, fScale);
}
