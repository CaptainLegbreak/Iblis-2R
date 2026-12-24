#include <intrin.h>

struct Registry_14080BA10;
struct Pool_140175400;
struct Registry_140175400
{
    Pool_140175400& Assure();   // 0x0000000140175400
};
struct Record_1405D50C0;
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Sink_1408E0C70;
Sink_1408E0C70* sub_000000014080AE50(Instance_14152C930* pOwner, const void* pSource, void** ppOut);   // 0x000000014080AE50
// iblis: differs this unit's own types for the same values
unsigned int sub_000000014050DC70(Registry_14080BA10* pRegistry);   // 0x000000014050DC70
// iblis: differs this unit's own types for the same values
Record_1405D50C0* sub_00000001404E5750(Pool_140175400* pPool, Registry_14080BA10* pRegistry, unsigned int nEntity);   // 0x00000001404E5750
// iblis: differs this unit's own types for the same values
struct Model_14080BA10
{
    Sink_1408E0C70* pModel;                     // 0x00
    char pad08[0x18];
    int nLayer;                                 // 0x20
};
Model_14080BA10* sub_000000014058D6E0(Registry_14080BA10* pRegistry, unsigned int nEntity);   // 0x000000014058D6E0
// iblis: differs this unit's own types for the same values
struct Key_1408E0C70;
void sub_00000001408E0C70(Sink_1408E0C70* pSink, const Key_1408E0C70* pKey, float fValue);   // 0x00000001408E0C70
extern const Key_1408E0C70 g_0000000141D37DD8;   // 0x0000000141D37DD8

struct Entry_14058E290
{
    void* pModel;                              // 0x00
    char a08[0xB0];
};
struct Table_14058E290
{
    char a00[0x60];
    bool bField60;                             // 0x60
    unsigned int nEntity;                      // 0x64
    char a68[0x8];
    Entry_14058E290 aEntries[1];               // 0x70
};
// What a callback keeps: the table, which model, and a value for it.
struct Args_14058E290
{
    Table_14058E290* pTable;                   // 0x00
    int nEntry;                                // 0x08
    float fValue;                              // 0x0C
};
struct Unused_14058E290 { void* p; ~Unused_14058E290() {}  };
struct Callback_14058E290
{
    void* pVtbl;                               // 0x00
    Args_14058E290 tArgs;                      // 0x08

    void operator()(void* const pUnused, Registry_14080BA10* const& pWorld) const;   // 0x000000014058E290
};

inline void Touch(void* const& p) { const void* q = p; }
// Makes the entity of the model that the callback asks for.
// 0x000000014058E290
void Callback_14058E290::operator()(void* const pUnused, Registry_14080BA10* const& pWorld) const
{
    const int nUnused = pUnused ? *(const int*)pUnused : 0;
    Registry_14080BA10* const pRegistry = pWorld;
    const Args_14058E290 a = tArgs;
    Instance_14152C930* const pInstance = sub_00000001407EA880();
    void* pOut = nullptr;
    Sink_1408E0C70* const pModel = sub_000000014080AE50(pInstance, a.pTable->aEntries[a.nEntry].pModel, &pOut);
    if (!pModel)
        return;
    const unsigned int nEntity = sub_000000014050DC70(pRegistry);
    Model_14080BA10* const p = sub_000000014058D6E0(pRegistry, nEntity);
    Pool_140175400* const pPool = &reinterpret_cast<Registry_140175400*>(pRegistry)->Assure();
    sub_00000001404E5750(pPool, pRegistry, nEntity);
    a.pTable->nEntity = nEntity;
    p->pModel = pModel;
    p->nLayer = 1;
    sub_00000001408E0C70(pModel, &g_0000000141D37DD8, a.fValue);
    a.pTable->bField60 = false;
}
