struct Instance_140585870
{
    char aData[0x20];
};

struct Delegate_140585870
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// Paged sparse set: the entity's bits 8-19 pick a page and its low byte the slot; a slot holds an index into the
// instances, with 0xFFFFF in its low 20 bits when empty.
struct Table_1405114C0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x20];
    char* pInstances;                   // 0x38
    char _unk0x40[0x10];
    Delegate_140585870* pBegin;         // 0x50
    Delegate_140585870* pEnd;           // 0x58
};

struct Pool_1405112B0;
struct Registry_1405112B0
{
    Pool_1405112B0& Assure();   // 0x00000001405112B0
};
unsigned char* sub_00000001405114C0(Table_1405114C0* pPool, unsigned int nEntity);   // 0x00000001405114C0

static __forceinline bool Contains_1404DCD10(Table_1405114C0* pStorage, unsigned int nKey)
{
    unsigned long long nPage = (nKey >> 8) & 0xFFF;
    unsigned int** pPages = pStorage->ppPages;
    return nPage < (unsigned long long)(pStorage->ppPagesEnd - pPages) && pPages[nPage]
        && (pPages[nPage][nKey & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline char* Get_1404DCD10(Table_1405114C0* pStorage, unsigned int nKey)
{
    return &pStorage->pInstances[pStorage->ppPages[(nKey >> 8) & 0xFFF][nKey & 0xFF]];
}

// Returns the one-byte item stored for nKey, making it and telling the listeners when it is not there yet.
// 0x00000001404DCD10
char* sub_00000001404DCD10(void* pOwner, unsigned int nKey)
{
    Table_1405114C0* pStorage = reinterpret_cast<Table_1405114C0*>(&static_cast<Registry_1405112B0*>(pOwner)->Assure());
    if (Contains_1404DCD10(pStorage, nKey))
        return Get_1404DCD10(pStorage, nKey);
    sub_00000001405114C0(pStorage, nKey);
    for (Delegate_140585870* pListener = pStorage->pBegin, *pEnd = pStorage->pEnd; pListener != pEnd; ++pListener)
        pListener->pFn(pListener->pInstance, pOwner, nKey);
    return Get_1404DCD10(pStorage, nKey);
}
