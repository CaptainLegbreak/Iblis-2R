// 0x0000000140642860  tag the owner's entity with one of three empty components, by the owner's state (2, 1 or 0)
struct Delegate_140642860
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Notifier_140554A70;
void sub_00000001405394F0(Notifier_140554A70* pNotifier, int nValue);   // 0x00000001405394F0

struct Pool_1405ABF50
{
    char _unk0x00[0x38];
    Delegate_140642860* pBegin;     // 0x38
    Delegate_140642860* pEnd;       // 0x40
};
struct Registry_1405ABF50
{
    Pool_1405ABF50& Assure();   // 0x00000001405ABF50
};

struct Pool_1405AA810
{
    char _unk0x00[0x38];
    Delegate_140642860* pBegin;     // 0x38
    Delegate_140642860* pEnd;       // 0x40
};
struct Registry_1405AA810
{
    Pool_1405AA810& Assure();   // 0x00000001405AA810
};

struct Pool_1405A9C70
{
    char _unk0x00[0x38];
    Delegate_140642860* pBegin;     // 0x38
    Delegate_140642860* pEnd;       // 0x40
};
struct Registry_1405A9C70
{
    Pool_1405A9C70& Assure();   // 0x00000001405A9C70
};


template <class Registry, class Pool>
inline void EmplaceTag_140642860(void* pRegistry, unsigned int nEntity)
{
    Pool& tPool = static_cast<Registry*>(pRegistry)->Assure();
    sub_00000001405394F0(reinterpret_cast<Notifier_140554A70*>(&tPool), nEntity);
    Delegate_140642860* pEnd = tPool.pEnd;
    for (Delegate_140642860* pDelegate = tPool.pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
}

struct Owner_140642860
{
    void* pHandle;      // 0x00
};

void* sub_00000001406DB100();                       // 0x00000001406DB100
bool sub_0000000140761AE0(void* pHandle);           // 0x0000000140761AE0
struct Value_1407625A0;
const Value_1407625A0* sub_00000001407625A0(unsigned long long nHandle);   // 0x00000001407625A0
unsigned char sub_0000000140761BE0(unsigned long long nHandle);   // 0x0000000140761BE0

// 0x0000000140642860
void sub_0000000140642860(Owner_140642860* pOwner)
{
    void* pRegistry = sub_00000001406DB100();
    unsigned int nEntity = 0xFFFFF;
    if (sub_0000000140761AE0(pOwner->pHandle))
        nEntity = *((unsigned int*)sub_00000001407625A0((unsigned long long)pOwner->pHandle));
    char nState = sub_0000000140761BE0((unsigned long long)pOwner->pHandle);
    if (nState == 2)
        EmplaceTag_140642860<Registry_1405ABF50, Pool_1405ABF50>(pRegistry, nEntity);
    else if (nState == 1)
        EmplaceTag_140642860<Registry_1405AA810, Pool_1405AA810>(pRegistry, nEntity);
    else if (nState == 0)
        EmplaceTag_140642860<Registry_1405A9C70, Pool_1405A9C70>(pRegistry, nEntity);
}
