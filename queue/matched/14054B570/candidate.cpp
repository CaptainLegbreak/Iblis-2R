struct Instance_1405F4690
{
    char aData[0x20];
};

struct Delegate_1405F4690
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// Paged sparse set: the entity's bits 8-19 pick a page and its low byte the slot; a slot holds an index into the
// instances, with 0xFFFFF in its low 20 bits when empty.
struct Table_14057FED0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x20];
    char* pInstances;                   // 0x38
    char _unk0x40[0x10];
    Delegate_1405F4690* pBegin;         // 0x50
    Delegate_1405F4690* pEnd;           // 0x58
};

struct Pool_14057FCC0;
struct Registry_14057FCC0
{
    Pool_14057FCC0& Assure();   // 0x000000014057FCC0
};
unsigned char* sub_000000014057FED0(Table_14057FED0* pPool, unsigned int nEntity);   // 0x000000014057FED0

static __forceinline bool Contains_14054B570(Table_14057FED0* pStorage, unsigned int nKey)
{
    unsigned long long nPage = (nKey >> 8) & 0xFFF;
    unsigned int** pPages = pStorage->ppPages;
    return nPage < (unsigned long long)(pStorage->ppPagesEnd - pPages) && pPages[nPage]
        && (pPages[nPage][nKey & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline char* Get_14054B570(Table_14057FED0* pStorage, unsigned int nKey)
{
    return &pStorage->pInstances[pStorage->ppPages[(nKey >> 8) & 0xFFF][nKey & 0xFF]];
}

// Returns the one-byte item stored for nKey, making it and telling the listeners when it is not there yet.
// 0x000000014054B570
char* sub_000000014054B570(void* pOwner, unsigned int nKey)
{
    Table_14057FED0* pStorage = reinterpret_cast<Table_14057FED0*>(&static_cast<Registry_14057FCC0*>(pOwner)->Assure());
    if (Contains_14054B570(pStorage, nKey))
        return Get_14054B570(pStorage, nKey);
    sub_000000014057FED0(pStorage, nKey);
    for (Delegate_1405F4690* pListener = pStorage->pBegin, *pEnd = pStorage->pEnd; pListener != pEnd; ++pListener)
        pListener->pFn(pListener->pInstance, pOwner, nKey);
    return Get_14054B570(pStorage, nKey);
}
