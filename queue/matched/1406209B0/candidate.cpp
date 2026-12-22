#include <intrin.h>
struct Registry_1406209B0;

// A counted object; the component below keeps one alive.
struct Resource_1406435A0
{
    char pad00[0xC4];
    volatile long nReferences;              // 0xC4

    void Release();   // 0x00000001406435A0
    void AddRef() { _InterlockedExchangeAdd(&nReferences, 1); }
};

struct ResourcePtr_1406209B0
{
    Resource_1406435A0* p;

    ResourcePtr_1406209B0& operator=(const ResourcePtr_1406209B0& tOther)
    {
        Resource_1406435A0* pNew = tOther.p;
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
struct Rows_1406209B0 { float aValues[40]; };

// The component copied into the pool (0xC0 bytes).
struct Component_1406209B0
{
    bool b00;                               // 0x00
    char pad01[0x10 - 1];
    Rows_1406209B0 tRows;                   // 0x10
    ResourcePtr_1406209B0 tResource;        // 0xB0
    void* pB8;

    Component_1406209B0& operator=(const Component_1406209B0& tOther)
    {
        b00 = tOther.b00;
        tRows = tOther.tRows;
        tResource = tOther.tResource;
        return *this;
    }
};

struct PackedVector_1406209B0
{
    unsigned int* pBegin;                   // 0x00
    unsigned int* pEnd;                     // 0x08
    unsigned int& back() { return pEnd[-1]; }
    void pop_back() { --pEnd; }
};

struct Listener_1406209B0
{
    void (*pfnNotify)(void* pContext, Registry_1406209B0* pRegistry, unsigned int nEntity);
    void* pContext;
};

// entt-style storage of a tag component: sparse pages of 256 packed indices, the packed entities, and the
// listeners told when one is removed.
struct TagStorage_1406209B0
{
    virtual void Slot0();
    virtual void OnErased();                // 0x08
    unsigned int** pSparse;                 // 0x08
    char pad10[0x20 - 0x10];
    PackedVector_1406209B0 tPacked;         // 0x20
    char pad30[0x68 - 0x30];
    Listener_1406209B0* pListenersBegin;    // 0x68
    Listener_1406209B0* pListenersEnd;      // 0x70
};

struct Pool_140593AE0;
struct Registry_140593AE0
{
    Pool_140593AE0& Assure();   // 0x0000000140593AE0
};
Component_1406209B0* sub_0000000140620B40(Pool_140593AE0* pPool, Registry_1406209B0* pRegistry, unsigned int nEntity);   // 0x0000000140620B40
void sub_0000000140620CE0(void* pSource, int nValue);   // 0x0000000140620CE0
struct Pool_14062AE70;
struct Registry_14062AE70
{
    Pool_14062AE70& Assure();   // 0x000000014062AE70
};

// Sets the entity's component to a copy of the given one, announces the change, then removes the entity's tag
// (telling the tag's listeners first) by swapping the last packed entity into its place.
// 0x00000001406209B0
void sub_00000001406209B0(const Component_1406209B0* pComponent, unsigned int nEntity, Registry_1406209B0* pRegistry)
{
    Pool_140593AE0* pPool = &((Registry_140593AE0*)pRegistry)->Assure();
    Component_1406209B0* pDst = sub_0000000140620B40(pPool, pRegistry, nEntity);
    *pDst = *pComponent;
    sub_0000000140620CE0(pRegistry, nEntity);

    TagStorage_1406209B0* pTags = (TagStorage_1406209B0*)&((Registry_14062AE70*)pRegistry)->Assure();
    Listener_1406209B0* pEnd = pTags->pListenersEnd;
    for (Listener_1406209B0* p = pTags->pListenersBegin; p != pEnd; ++p)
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
