struct Registry_1405B1500;

struct Vec4_1405B1500 { float f[4]; };

// The component copied into the pool (0x20 bytes).
struct Component_1405B1500
{
    float aValues[4];                       // 0x00
    int n10;                                // 0x10
    void* p18;                              // 0x18

    Component_1405B1500& operator=(const Component_1405B1500& other)
    {
        *(Vec4_1405B1500*)aValues = *(const Vec4_1405B1500*)other.aValues;
        n10 = other.n10;
        p18 = other.p18;
        return *this;
    }
};

struct PackedVector_1405B1500
{
    unsigned int* pBegin;                   // 0x00
    unsigned int* pEnd;                     // 0x08
    unsigned int& back() { return pEnd[-1]; }
    void pop_back() { --pEnd; }
};

struct Listener_1405B1500
{
    void (*pfnNotify)(void* pContext, Registry_1405B1500* pRegistry, unsigned int nEntity);
    void* pContext;
};

// entt-style storage of a tag component: sparse pages of 256 packed indices, the packed entities, and the
// listeners told when one is removed.
struct TagStorage_1405B1500
{
    virtual void Slot0();
    virtual void OnErased();                // 0x08
    unsigned int** pSparse;                 // 0x08
    char pad10[0x20 - 0x10];
    PackedVector_1405B1500 tPacked;         // 0x20
    char pad30[0x68 - 0x30];
    Listener_1405B1500* pListenersBegin;    // 0x68
    Listener_1405B1500* pListenersEnd;      // 0x70
};

struct Pool_140538480;
struct Registry_140538480
{
    Pool_140538480& Assure();   // 0x0000000140538480
};
Component_1405B1500* sub_00000001405B1600(Pool_140538480* pPool, Registry_1405B1500* pRegistry, unsigned int nEntity);   // 0x00000001405B1600
void sub_00000001405B1790(void* pSource, int nValue);   // 0x00000001405B1790
struct Pool_1405BB7D0;
struct Registry_1405BB7D0
{
    Pool_1405BB7D0& Assure();   // 0x00000001405BB7D0
};

// Sets the entity's component to a copy of the given one, announces the change, then removes the entity's tag
// (telling the tag's listeners first) by swapping the last packed entity into its place.
// 0x00000001405B1500
void sub_00000001405B1500(const Component_1405B1500* pComponent, unsigned int nEntity, Registry_1405B1500* pRegistry)
{
    Pool_140538480* pPool = &((Registry_140538480*)pRegistry)->Assure();
    Component_1405B1500* pDst = sub_00000001405B1600(pPool, pRegistry, nEntity);
    *pDst = *pComponent;
    sub_00000001405B1790(pRegistry, nEntity);

    TagStorage_1405B1500* pTags = (TagStorage_1405B1500*)&((Registry_1405BB7D0*)pRegistry)->Assure();
    Listener_1405B1500* pEnd = pTags->pListenersEnd;
    for (Listener_1405B1500* p = pTags->pListenersBegin; p != pEnd; ++p)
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
