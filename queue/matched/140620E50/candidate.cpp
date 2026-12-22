struct Registry_140620E50;

struct Vec4_140620E50 { float f[4]; };

// The component copied into the pool (0x20 bytes).
struct Component_140620E50
{
    float aValues[4];                       // 0x00
    int n10;                                // 0x10
    void* p18;                              // 0x18

    Component_140620E50& operator=(const Component_140620E50& other)
    {
        *(Vec4_140620E50*)aValues = *(const Vec4_140620E50*)other.aValues;
        n10 = other.n10;
        p18 = other.p18;
        return *this;
    }
};

struct PackedVector_140620E50
{
    unsigned int* pBegin;                   // 0x00
    unsigned int* pEnd;                     // 0x08
    unsigned int& back() { return pEnd[-1]; }
    void pop_back() { --pEnd; }
};

struct Listener_140620E50
{
    void (*pfnNotify)(void* pContext, Registry_140620E50* pRegistry, unsigned int nEntity);
    void* pContext;
};

// entt-style storage of a tag component: sparse pages of 256 packed indices, the packed entities, and the
// listeners told when one is removed.
struct TagStorage_140620E50
{
    virtual void Slot0();
    virtual void OnErased();                // 0x08
    unsigned int** pSparse;                 // 0x08
    char pad10[0x20 - 0x10];
    PackedVector_140620E50 tPacked;         // 0x20
    char pad30[0x68 - 0x30];
    Listener_140620E50* pListenersBegin;    // 0x68
    Listener_140620E50* pListenersEnd;      // 0x70
};

struct Pool_1405A6DB0;
struct Registry_1405A6DB0
{
    Pool_1405A6DB0& Assure();   // 0x00000001405A6DB0
};
Component_140620E50* sub_0000000140620F50(Pool_1405A6DB0* pPool, Registry_140620E50* pRegistry, unsigned int nEntity);   // 0x0000000140620F50
void sub_00000001406210E0(void* pSource, int nValue);   // 0x00000001406210E0
struct Pool_14062B140;
struct Registry_14062B140
{
    Pool_14062B140& Assure();   // 0x000000014062B140
};

// Sets the entity's component to a copy of the given one, announces the change, then removes the entity's tag
// (telling the tag's listeners first) by swapping the last packed entity into its place.
// 0x0000000140620E50
void sub_0000000140620E50(const Component_140620E50* pComponent, unsigned int nEntity, Registry_140620E50* pRegistry)
{
    Pool_1405A6DB0* pPool = &((Registry_1405A6DB0*)pRegistry)->Assure();
    Component_140620E50* pDst = sub_0000000140620F50(pPool, pRegistry, nEntity);
    *pDst = *pComponent;
    sub_00000001406210E0(pRegistry, nEntity);

    TagStorage_140620E50* pTags = (TagStorage_140620E50*)&((Registry_14062B140*)pRegistry)->Assure();
    Listener_140620E50* pEnd = pTags->pListenersEnd;
    for (Listener_140620E50* p = pTags->pListenersBegin; p != pEnd; ++p)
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
