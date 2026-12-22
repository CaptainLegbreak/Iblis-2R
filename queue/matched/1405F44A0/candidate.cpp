struct FloatVector_140556460
{
    float* pBegin;
    float* pEnd;
    float* pCapacity;
};
void sub_000000014059CE40(FloatVector_140556460* pVector, const float* pValue);   // 0x000000014059CE40

struct Delegate_1405F44A0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// Paged sparse set: the entity's bits 8-19 pick a page and its low byte the slot; a slot holds an index into the
// instances, with 0xFFFFF in its low 20 bits when empty.
struct Pool_1405F44A0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x20];
    FloatVector_140556460 tValues;      // 0x38
    Delegate_1405F44A0* pBegin;         // 0x50
    Delegate_1405F44A0* pEnd;           // 0x58
};

struct Pool_14058CF20;
struct Registry_14058CF20
{
    Pool_14058CF20& Assure();   // 0x000000014058CF20
};
struct Notifier_140554A70;
void sub_00000001405394F0(Notifier_140554A70* pStorage, int nKey);   // 0x00000001405394F0

static __forceinline bool Contains_1405F44A0(Pool_1405F44A0* pStorage, unsigned int nKey)
{
    unsigned long long nPage = (nKey >> 8) & 0xFFF;
    unsigned int** pPages = pStorage->ppPages;
    return nPage < (unsigned long long)(pStorage->ppPagesEnd - pPages) && pPages[nPage]
        && (pPages[nPage][nKey & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline float* Get_1405F44A0(Pool_1405F44A0* pStorage, unsigned int nKey)
{
    return &pStorage->tValues.pBegin[pStorage->ppPages[(nKey >> 8) & 0xFFF][nKey & 0xFF]];
}

// Returns the item stored for nKey, making it and telling the listeners when it is not there yet.
// 0x00000001405F44A0
float* sub_00000001405F44A0(void* pOwner, unsigned int nKey)
{
    Pool_1405F44A0* pStorage = reinterpret_cast<Pool_1405F44A0*>(&reinterpret_cast<Registry_14058CF20*>(pOwner)->Assure());
    if (Contains_1405F44A0(pStorage, nKey))
        return Get_1405F44A0(pStorage, nKey);
    const float fValue = 0.0f;
    sub_000000014059CE40(&pStorage->tValues, &fValue);
    sub_00000001405394F0((Notifier_140554A70*)pStorage, (int)nKey);
    for (Delegate_1405F44A0* pListener = pStorage->pBegin, *pEnd = pStorage->pEnd; pListener != pEnd; ++pListener)
        pListener->pFn(pListener->pInstance, pOwner, nKey);
    return Get_1405F44A0(pStorage, nKey);
}
