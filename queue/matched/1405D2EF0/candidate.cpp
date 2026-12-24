// 0x00000001405D2EF0  tag the owner's entity with one of three empty components, by the owner's state (2, 1 or 0)
struct Delegate_1405D2EF0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Notifier_1404E61C0;
void sub_00000001404CAC50(Notifier_1404E61C0* pNotifier, int nValue);   // 0x00000001404CAC50

struct Pool_14053D620
{
    char _unk0x00[0x38];
    Delegate_1405D2EF0* pBegin;     // 0x38
    Delegate_1405D2EF0* pEnd;       // 0x40
};
struct Registry_14053D620
{
    Pool_14053D620& Assure();   // 0x000000014053D620
};

struct Pool_14053BEE0
{
    char _unk0x00[0x38];
    Delegate_1405D2EF0* pBegin;     // 0x38
    Delegate_1405D2EF0* pEnd;       // 0x40
};
struct Registry_14053BEE0
{
    Pool_14053BEE0& Assure();   // 0x000000014053BEE0
};

struct Pool_14053B340
{
    char _unk0x00[0x38];
    Delegate_1405D2EF0* pBegin;     // 0x38
    Delegate_1405D2EF0* pEnd;       // 0x40
};
struct Registry_14053B340
{
    Pool_14053B340& Assure();   // 0x000000014053B340
};


template <class Registry, class Pool>
inline void EmplaceTag_1405D2EF0(void* pRegistry, unsigned int nEntity)
{
    Pool& tPool = static_cast<Registry*>(pRegistry)->Assure();
    sub_00000001404CAC50(reinterpret_cast<Notifier_1404E61C0*>(&tPool), nEntity);
    Delegate_1405D2EF0* pEnd = tPool.pEnd;
    for (Delegate_1405D2EF0* pDelegate = tPool.pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
}

struct Owner_1405D2EF0
{
    void* pHandle;      // 0x00
};

void* sub_000000014066B4D0();                       // 0x000000014066B4D0
bool sub_00000001406F1DE0(void* pHandle);           // 0x00000001406F1DE0
struct Value_1406F28A0;
const Value_1406F28A0* sub_00000001406F28A0(unsigned long long nHandle);   // 0x00000001406F28A0
unsigned char sub_00000001406F1EE0(unsigned long long nHandle);   // 0x00000001406F1EE0

// 0x00000001405D2EF0
void sub_00000001405D2EF0(Owner_1405D2EF0* pOwner)
{
    void* pRegistry = sub_000000014066B4D0();
    unsigned int nEntity = 0xFFFFF;
    if (sub_00000001406F1DE0(pOwner->pHandle))
        nEntity = *((unsigned int*)sub_00000001406F28A0((unsigned long long)pOwner->pHandle));
    char nState = sub_00000001406F1EE0((unsigned long long)pOwner->pHandle);
    if (nState == 2)
        EmplaceTag_1405D2EF0<Registry_14053D620, Pool_14053D620>(pRegistry, nEntity);
    else if (nState == 1)
        EmplaceTag_1405D2EF0<Registry_14053BEE0, Pool_14053BEE0>(pRegistry, nEntity);
    else if (nState == 0)
        EmplaceTag_1405D2EF0<Registry_14053B340, Pool_14053B340>(pRegistry, nEntity);
}
