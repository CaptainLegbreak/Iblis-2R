// EnTT: basic_registry::emplace<Component>(entity) for a 0x2C-byte component made zeroed: pushes the component,
// adds the entity to the sparse set, tells the on_construct listeners and returns the stored component.
struct Registry_1406F6F60;

struct Component_1406EBF80
{
    unsigned int aData[10] = {};            // 0x00
    bool bFlag = false;                     // 0x28
};

struct Listener_1406EBF80
{
    void (*pfnCall)(void* pContext, Registry_1406F6F60* pRegistry, unsigned int nEntity);
    void* pContext;
};

struct ComponentVector_1406EBF80
{
    Component_1406EBF80* pBegin;
    Component_1406EBF80* pEnd;
    Component_1406EBF80* pCapacity;
};

class Pool_1406F6F60
{
public:
    void* pVtbl;                            // 0x00
    unsigned int** ppSparseBegin;           // 0x08
    unsigned int** ppSparseEnd;             // 0x10
    void* pSparseCapacity;                  // 0x18
    void* aPacked[3];                       // 0x20
    ComponentVector_1406EBF80 tDense;       // 0x38
    Listener_1406EBF80* pConstructBegin;    // 0x50
    Listener_1406EBF80* pConstructEnd;      // 0x58
};
// iblis: differs only the members this function touches are spelled out

struct Registry_1406F6F60
{
    void* tPools[3];

    Pool_1406F6F60& Assure();   // 0x00000001406F6F60
    Component_1406EBF80& Emplace(unsigned int nEntity);
};

void sub_00000001406F9810(ComponentVector_1406EBF80* pVector, Component_1406EBF80* pValue);   // 0x00000001406F9810
struct Notifier_140554A70;
void sub_00000001405394F0(Notifier_140554A70* pStorage, int nEntity);   // 0x00000001405394F0

// 0x00000001406EBF80
Component_1406EBF80& Registry_1406F6F60::Emplace(unsigned int nEntity)
{
    Pool_1406F6F60& tPool = Assure();
    Component_1406EBF80 tValue;
    sub_00000001406F9810(&tPool.tDense, &tValue);
    sub_00000001405394F0(reinterpret_cast<Notifier_140554A70*>(&tPool), (int)nEntity);
    Listener_1406EBF80* pEnd = tPool.pConstructEnd;
    for (Listener_1406EBF80* p = tPool.pConstructBegin; p != pEnd; ++p)
        p->pfnCall(p->pContext, this, nEntity);
    return tPool.tDense.pBegin[tPool.ppSparseBegin[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
