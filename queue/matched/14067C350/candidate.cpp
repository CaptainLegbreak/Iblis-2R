// EnTT: basic_registry::emplace<Component>(entity) for a 0x2C-byte component made zeroed: pushes the component,
// adds the entity to the sparse set, tells the on_construct listeners and returns the stored component.
struct Registry_140687330;

struct Component_14067C350
{
    unsigned int aData[10] = {};            // 0x00
    bool bFlag = false;                     // 0x28
};

struct Listener_14067C350
{
    void (*pfnCall)(void* pContext, Registry_140687330* pRegistry, unsigned int nEntity);
    void* pContext;
};

struct ComponentVector_14067C350
{
    Component_14067C350* pBegin;
    Component_14067C350* pEnd;
    Component_14067C350* pCapacity;
};

class Pool_140687330
{
public:
    void* pVtbl;                            // 0x00
    unsigned int** ppSparseBegin;           // 0x08
    unsigned int** ppSparseEnd;             // 0x10
    void* pSparseCapacity;                  // 0x18
    void* aPacked[3];                       // 0x20
    ComponentVector_14067C350 tDense;       // 0x38
    Listener_14067C350* pConstructBegin;    // 0x50
    Listener_14067C350* pConstructEnd;      // 0x58
};
// iblis: differs only the members this function touches are spelled out

struct Registry_140687330
{
    void* tPools[3];

    Pool_140687330& Assure();   // 0x0000000140687330
    Component_14067C350& Emplace(unsigned int nEntity);
};

void sub_0000000140689BE0(ComponentVector_14067C350* pVector, Component_14067C350* pValue);   // 0x0000000140689BE0
struct Notifier_1404E61C0;
void sub_00000001404CAC50(Notifier_1404E61C0* pStorage, int nEntity);   // 0x00000001404CAC50

// 0x000000014067C350
Component_14067C350& Registry_140687330::Emplace(unsigned int nEntity)
{
    Pool_140687330& tPool = Assure();
    Component_14067C350 tValue;
    sub_0000000140689BE0(&tPool.tDense, &tValue);
    sub_00000001404CAC50(reinterpret_cast<Notifier_1404E61C0*>(&tPool), (int)nEntity);
    Listener_14067C350* pEnd = tPool.pConstructEnd;
    for (Listener_14067C350* p = tPool.pConstructBegin; p != pEnd; ++p)
        p->pfnCall(p->pContext, this, nEntity);
    return tPool.tDense.pBegin[tPool.ppSparseBegin[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
