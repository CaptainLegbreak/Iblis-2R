// EnTT-style registry emplace: gets the component storage for this type, inserts the entity, fires every
// on-construct listener with (instance, registry, entity) and returns the entity's 0x1E8-byte component.
struct Registry_140907D60;

struct Component_140907D60
{
    char aUnk000[0x1E8];
};

struct Listener_140907D60
{
    void (*pfnCallback)(void* pInstance, Registry_140907D60* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                              // 0x08
};

struct Storage_140907D60
{
    void* pVtable;                              // 0x00
    unsigned int** ppSparsePages;               // 0x08
    char aUnk010[0x38 - 0x10];
    Component_140907D60* pComponents;           // 0x38
    char aUnk040[0x50 - 0x40];
    Listener_140907D60* pListenersFirst;        // 0x50
    Listener_140907D60* pListenersLast;         // 0x58
};

Storage_140907D60* sub_00000001405A88B0(Registry_140907D60* pRegistry);   // 0x00000001405A88B0
void sub_0000000140909DB0(Storage_140907D60* pStorage, unsigned int nEntity);   // 0x0000000140909DB0

// 0x0000000140907D60
Component_140907D60* sub_0000000140907D60(Registry_140907D60* pRegistry, unsigned int nEntity)
{
    Storage_140907D60* pStorage = sub_00000001405A88B0(pRegistry);
    sub_0000000140909DB0(pStorage, nEntity);
    for (Listener_140907D60* pListener = pStorage->pListenersFirst, *pEnd = pStorage->pListenersLast; pListener != pEnd; ++pListener)
        pListener->pfnCallback(pListener->pInstance, pRegistry, nEntity);
    return &pStorage->pComponents[pStorage->ppSparsePages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
