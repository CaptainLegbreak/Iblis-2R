// EnTT-style registry emplace: gets the component storage for this type, inserts the entity, fires every
// on-construct listener with (instance, registry, entity) and returns the entity's 0x1E8-byte component.
struct Registry_140896740;

struct Component_140896740
{
    char aUnk000[0x1E8];
};

struct Listener_140896740
{
    void (*pfnCallback)(void* pInstance, Registry_140896740* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                              // 0x08
};

struct Storage_140896740
{
    void* pVtable;                              // 0x00
    unsigned int** ppSparsePages;               // 0x08
    char aUnk010[0x38 - 0x10];
    Component_140896740* pComponents;           // 0x38
    char aUnk040[0x50 - 0x40];
    Listener_140896740* pListenersFirst;        // 0x50
    Listener_140896740* pListenersLast;         // 0x58
};

Storage_140896740* Assure(Registry_140896740* pRegistry);   // 0x0000000140539F80
void sub_0000000140898790(Storage_140896740* pStorage, unsigned int nEntity);   // 0x0000000140898790

// 0x0000000140896740
Component_140896740* sub_0000000140896740(Registry_140896740* pRegistry, unsigned int nEntity)
{
    Storage_140896740* pStorage = Assure(pRegistry);
    sub_0000000140898790(pStorage, nEntity);
    for (Listener_140896740* pListener = pStorage->pListenersFirst, *pEnd = pStorage->pListenersLast; pListener != pEnd; ++pListener)
        pListener->pfnCallback(pListener->pInstance, pRegistry, nEntity);
    return &pStorage->pComponents[pStorage->ppSparsePages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
