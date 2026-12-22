struct RefCount_140D5BFE0
{
    void* pVtbl;
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    long UseCount() const { return nUses; }
};

template <typename T>
struct WeakPtr_140D5BFE0
{
    T* pPtr;
    RefCount_140D5BFE0* pRep;

    long use_count() const { return pRep ? pRep->UseCount() : 0; }
    bool expired() const { return pRep ? pRep->nUses == 0 : true; }
};

struct SoundNative_140D5BFE0
{
    char pad00[0x10];
    int nTime;                              // 0x10
    unsigned int nValue;                    // 0x14
    char pad18[0xA4 - 0x18];
    unsigned int dwDirty;                   // 0xA4
    unsigned int dwPending;                 // 0xA8
};

struct SoundSource_140D5BFE0;

struct SoundSourceHolder_140D5BFE0
{
    char pad00[0x10];
    SoundSource_140D5BFE0* pSource;         // 0x10
};

struct SoundSource_140D5BFE0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual int GetLength(unsigned int* pLength, int nTimeUnit);   // 0xC0

    char pad08[0x1C0 - 0x08];
    int nState;                             // 0x1C0
};

struct SoundData_140D5BFE0
{
    WeakPtr_140D5BFE0<void> tOwner;             // 0x00
    SoundNative_140D5BFE0* pNative;         // 0x10
    char pad18[0x20 - 0x18];
    SoundSourceHolder_140D5BFE0* pHolder;   // 0x20
};

struct SoundHandle_140D5BFE0
{
    SoundData_140D5BFE0* pData;
};

struct SoundOwner_140D5BFE0;

int sub_0000000140D59830(void* pUnused, int nTimeUnit);   // 0x0000000140D59830
bool sub_0000000140D593E0(SoundOwner_140D5BFE0* pOwner, SoundHandle_140D5BFE0* pHandle, int nArg3);   // 0x0000000140D593E0

// Sets a sound's position (in the given time unit) when it is within the source's length, marking it for update.
// 0x0000000140D5BFE0
bool sub_0000000140D5BFE0(SoundOwner_140D5BFE0* pOwner, SoundHandle_140D5BFE0* pHandle, unsigned int nPosition, int nTimeUnit)
{
    if (!pHandle->pData || pHandle->pData->tOwner.expired())
        return false;
    SoundNative_140D5BFE0* pNative = pHandle->pData->pNative;
    if (!pNative)
        return false;
    SoundSourceHolder_140D5BFE0* pHolder = pHandle->pData->pHolder;
    if (!pHolder)
        return false;
    SoundSource_140D5BFE0* pSource = pHolder->pSource;
    if (!pSource)
        return false;
    int nUnit = sub_0000000140D59830(pOwner, nTimeUnit);
    unsigned int nLength = 0;
    if (pSource->nState != 0 && pSource->nState != 7)
        return false;
    if (pSource->GetLength(&nLength, nUnit))
        return false;
    if (nPosition > nLength)
        return false;
    pNative->nValue = nPosition;
    pNative->nTime = nUnit;
    pNative->dwDirty |= 0x200;
    pNative->dwPending |= 0x200;
    return sub_0000000140D593E0(pOwner, pHandle, 0);
}
