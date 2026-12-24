// Updates an entity's resource flags from its path: stores whether it is a global prop and whether it is not a
// character asset, and sets the entity's "keep" bit when the not-character level outranks the current detail
// setting; when that bit clears and the entity has no other bit left, its one-byte component is removed.
struct PathFlags_1408933F0
{
    unsigned char bGlobalProp;
    unsigned char bNotCharacter;

    PathFlags_1408933F0(unsigned char bProp, unsigned char bNotChar) : bGlobalProp(bProp), bNotCharacter(bNotChar) {}
};
PathFlags_1408933F0 sub_00000001408933F0(const char* szPath, unsigned char bGlobalProp, unsigned char bNotCharacter);   // 0x00000001408933F0

struct Instance_14152C930
{
    char pad0[0x1290A0];
    unsigned char nDifficultyMode;          // 0x1290A0
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void* sub_000000014066B4D0();   // 0x000000014066B4D0
char* sub_00000001404DCD10(void* pOwner, unsigned int nKey);   // 0x00000001404DCD10

struct Registry_1405112B0;
struct Listener_140893290
{
    void (*pfnCall)(void* pContext, Registry_1405112B0* pRegistry, unsigned int nEntity);
    void* pContext;
};
struct PackedVector_140893290
{
    unsigned int* pBegin;
    unsigned int* pEnd;

    unsigned int& back() { return pEnd[-1]; }
    unsigned int& operator[](unsigned long long n) { return pBegin[n]; }
    void pop_back() { --pEnd; }
};
struct Pool_1405112B0
{
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    unsigned int** ppSparse;                    // 0x08
    char aUnk10[0x10];
    PackedVector_140893290 tPacked;             // 0x20
    char aUnk30[0x38];
    Listener_140893290* pListenersBegin;        // 0x68
    Listener_140893290* pListenersEnd;          // 0x70
};
struct Registry_1405112B0
{
    Pool_1405112B0& Assure();   // 0x00000001405112B0
};

struct Resource_140893290
{
    char pad00[8];
    const char* szPath;                     // 0x08
};
struct Filter_1408A8A20
{
    char pad00[0x10];
    char nRequired;                         // 0x10
    unsigned char bNotCharacter;            // 0x11
    char pad12[0x0E];
    Resource_140893290* pResource;          // 0x20
};
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20

struct Handle_140893290
{
    Filter_1408A8A20* pFilter;

    void Update(unsigned int nEntity, unsigned char bGlobalProp, unsigned char bNotCharacter);
};

// 0x0000000140893290
void Handle_140893290::Update(unsigned int nEntity, unsigned char bGlobalProp, unsigned char bNotCharacter)
{
    Registry_1405112B0* pRegistry = (Registry_1405112B0*)sub_000000014066B4D0();
    PathFlags_1408933F0 tFlags = sub_00000001408933F0(pFilter->pResource->szPath, bGlobalProp, bNotCharacter);
    char nLevel;
    switch (sub_00000001407EA880()->nDifficultyMode)
    {
    case 1: nLevel = 0; break;
    case 2: nLevel = 1; break;
    case 3: nLevel = 2; break;
    case 4: nLevel = 3; break;
    default: nLevel = 0; break;
    }
    if ((char)tFlags.bNotCharacter > nLevel)
    {
        *sub_00000001404DCD10(pRegistry, nEntity) |= 1;
    }
    else if ((*sub_00000001404DCD10(pRegistry, nEntity) &= ~1) == 0)
    {
        Pool_1405112B0* pStorage = &pRegistry->Assure();
        Listener_140893290* pEnd = pStorage->pListenersEnd;
        for (Listener_140893290* p = pStorage->pListenersBegin; p != pEnd; ++p)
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
    Filter_1408A8A20* pCurrent = pFilter;
    pCurrent->nRequired = tFlags.bGlobalProp;
    sub_00000001408A8A20(pCurrent);
    pFilter->bNotCharacter = bNotCharacter;
}
