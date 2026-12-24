#include <intrin.h>
struct Registry_1405B1060;

// A counted object; the component below keeps one alive.
struct Resource_1405D3C30
{
    char pad00[0xC4];
    volatile long nReferences;              // 0xC4

    void Release();   // 0x00000001405D3C30
    void AddRef() { _InterlockedExchangeAdd(&nReferences, 1); }
};

struct ResourcePtr_1405B1060
{
    Resource_1405D3C30* p;

    ResourcePtr_1405B1060& operator=(const ResourcePtr_1405B1060& tOther)
    {
        Resource_1405D3C30* pNew = tOther.p;
        if (pNew != p)
        {
            if (p)
                p->Release();
            p = pNew;
            if (pNew)
                pNew->AddRef();
        }
        return *this;
    }
};

// Ten rows of 16 bytes: a transform and what goes with it.
struct Rows_1405B1060 { float aValues[40]; };

// The component copied into the pool (0xC0 bytes).
struct Component_1405B1060
{
    bool b00;                               // 0x00
    char pad01[0x10 - 1];
    Rows_1405B1060 tRows;                   // 0x10
    ResourcePtr_1405B1060 tResource;        // 0xB0
    void* pB8;

    Component_1405B1060& operator=(const Component_1405B1060& tOther)
    {
        b00 = tOther.b00;
        tRows = tOther.tRows;
        tResource = tOther.tResource;
        return *this;
    }
};

struct PackedVector_1405B1060
{
    unsigned int* pBegin;                   // 0x00
    unsigned int* pEnd;                     // 0x08
    unsigned int& back() { return pEnd[-1]; }
    void pop_back() { --pEnd; }
};

struct Listener_1405B1060
{
    void (*pfnNotify)(void* pContext, Registry_1405B1060* pRegistry, unsigned int nEntity);
    void* pContext;
};

// entt-style storage of a tag component: sparse pages of 256 packed indices, the packed entities, and the
// listeners told when one is removed.
struct TagStorage_1405B1060
{
    virtual void Slot0();
    virtual void OnErased();                // 0x08
    unsigned int** pSparse;                 // 0x08
    char pad10[0x20 - 0x10];
    PackedVector_1405B1060 tPacked;         // 0x20
    char pad30[0x68 - 0x30];
    Listener_1405B1060* pListenersBegin;    // 0x68
    Listener_1405B1060* pListenersEnd;      // 0x70
};

struct Pool_140525150;
struct Registry_140525150
{
    Pool_140525150& Assure();   // 0x0000000140525150
};
Component_1405B1060* sub_00000001405B11F0(Pool_140525150* pPool, Registry_1405B1060* pRegistry, unsigned int nEntity);   // 0x00000001405B11F0
void sub_00000001405B1390(void* pSource, int nValue);   // 0x00000001405B1390
struct Pool_1405BB500;
struct Registry_1405BB500
{
    Pool_1405BB500& Assure();   // 0x00000001405BB500
};

// Sets the entity's component to a copy of the given one, announces the change, then removes the entity's tag
// (telling the tag's listeners first) by swapping the last packed entity into its place.
// 0x00000001405B1060
void sub_00000001405B1060(const Component_1405B1060* pComponent, unsigned int nEntity, Registry_1405B1060* pRegistry)
{
    Pool_140525150* pPool = &((Registry_140525150*)pRegistry)->Assure();
    Component_1405B1060* pDst = sub_00000001405B11F0(pPool, pRegistry, nEntity);
    *pDst = *pComponent;
    sub_00000001405B1390(pRegistry, nEntity);

    TagStorage_1405B1060* pTags = (TagStorage_1405B1060*)&((Registry_1405BB500*)pRegistry)->Assure();
    Listener_1405B1060* pEnd = pTags->pListenersEnd;
    for (Listener_1405B1060* p = pTags->pListenersBegin; p != pEnd; ++p)
        p->pfnNotify(p->pContext, pRegistry, nEntity);

    unsigned int* pSlot = &pTags->pSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    unsigned int nLast = pTags->tPacked.back();
    unsigned int nPosition = *pSlot;
    pTags->pSparse[(nLast >> 8) & 0xFFF][nLast & 0xFF] = nPosition;
    pTags->tPacked.pBegin[nPosition] = nLast;
    *pSlot = 0xFFFFF;
    pTags->tPacked.pop_back();
    pTags->OnErased();
}
