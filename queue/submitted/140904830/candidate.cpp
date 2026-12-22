// Updates an entity's resource flags from its path: stores whether it is a global prop and whether it is not a
// character asset, and sets the entity's "keep" bit when the not-character level outranks the current detail
// setting; when that bit clears and the entity has no other bit left, its one-byte component is removed.
struct PathFlags_140904990
{
    unsigned char bGlobalProp;
    unsigned char bNotCharacter;

    PathFlags_140904990(unsigned char bProp, unsigned char bNotChar) : bGlobalProp(bProp), bNotCharacter(bNotChar) {}
};
PathFlags_140904990 sub_0000000140904990(const char* szPath, unsigned char bGlobalProp, unsigned char bNotCharacter);   // 0x0000000140904990

struct Instance_1415BB0D0
{
    char pad0[0x1290A0];
    unsigned char nDifficultyMode;          // 0x1290A0
};
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
void* sub_00000001406DB100();   // 0x00000001406DB100
char* sub_000000014054B570(void* pOwner, unsigned int nKey);   // 0x000000014054B570

struct Registry_14057FCC0;
struct Listener_140904830
{
    void (*pfnCall)(void* pContext, Registry_14057FCC0* pRegistry, unsigned int nEntity);
    void* pContext;
};
struct PackedVector_140904830
{
    unsigned int* pBegin;
    unsigned int* pEnd;

    unsigned int& back() { return pEnd[-1]; }
    unsigned int& operator[](unsigned long long n) { return pBegin[n]; }
    void pop_back() { --pEnd; }
};
struct Pool_14057FCC0
{
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    unsigned int** ppSparse;                    // 0x08
    char aUnk10[0x10];
    PackedVector_140904830 tPacked;             // 0x20
    char aUnk30[0x38];
    Listener_140904830* pListenersBegin;        // 0x68
    Listener_140904830* pListenersEnd;          // 0x70
};
struct Registry_14057FCC0
{
    Pool_14057FCC0& Assure();   // 0x000000014057FCC0
};

struct Resource_140904830
{
    char pad00[8];
    const char* szPath;                     // 0x08
};
struct Filter_14091A030
{
    char pad00[0x10];
    char nRequired;                         // 0x10
    unsigned char bNotCharacter;            // 0x11
    char pad12[0x0E];
    Resource_140904830* pResource;          // 0x20
};
void sub_000000014091A030(Filter_14091A030* pFilter);   // 0x000000014091A030

struct Handle_140904830
{
    Filter_14091A030* pFilter;

    void Update(unsigned int nEntity, unsigned char bGlobalProp, unsigned char bNotCharacter);
};

// 0x0000000140904830
void Handle_140904830::Update(unsigned int nEntity, unsigned char bGlobalProp, unsigned char bNotCharacter)
{
    Registry_14057FCC0* pRegistry = (Registry_14057FCC0*)sub_00000001406DB100();
    PathFlags_140904990 tFlags = sub_0000000140904990(pFilter->pResource->szPath, bGlobalProp, bNotCharacter);
    char nLevel;
    switch (sub_000000014085BA30()->nDifficultyMode)
    {
    case 1: nLevel = 0; break;
    case 2: nLevel = 1; break;
    case 3: nLevel = 2; break;
    case 4: nLevel = 3; break;
    default: nLevel = 0; break;
    }
    if ((char)tFlags.bNotCharacter > nLevel)
    {
        *sub_000000014054B570(pRegistry, nEntity) |= 1;
    }
    else if ((*sub_000000014054B570(pRegistry, nEntity) &= ~1) == 0)
    {
        Pool_14057FCC0* pStorage = &pRegistry->Assure();
        Listener_140904830* pEnd = pStorage->pListenersEnd;
        for (Listener_140904830* p = pStorage->pListenersBegin; p != pEnd; ++p)
            p->pfnCall(p->pContext, pRegistry, nEntity);
        unsigned int* pSlot = &pStorage->ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
        unsigned int nPosition = *pSlot;
        unsigned int nLast = pStorage->tPacked.back();
        pStorage->ppSparse[(nLast >> 8) & 0xFFF][nLast & 0xFF] = nPosition;
        pStorage->tPacked[nPosition] = nLast;
        *pSlot = 0xFFFFF;
        pStorage->tPacked.pop_back();
        pStorage->SwapAndPop(nPosition);
    }
    Filter_14091A030* pCurrent = pFilter;
    pCurrent->nRequired = tFlags.bGlobalProp;
    sub_000000014091A030(pCurrent);
    pFilter->bNotCharacter = bNotCharacter;
}
