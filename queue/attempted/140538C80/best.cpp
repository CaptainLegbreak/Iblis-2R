// iblis: std:c++17
struct Registry_140538C80;

// A signal slot: the function and the instance it is bound to.
struct Delegate_140538C80
{
    void (*pfnCall)(void* pInstance, Registry_140538C80& tRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                        // 0x08
};

struct Storage_140538C80
{
    virtual void Slot0();
    virtual void SwapAndPop(unsigned long long nPosition);
    unsigned int** ppSparse;                // 0x08 (pages of 256 slots)
    char aPad10[0x10];
    unsigned int* pPackedBegin;             // 0x20
    unsigned int* pPackedEnd;               // 0x28
    char aPad30[0x20];
    struct Signal
    {
        Delegate_140538C80* pBegin;         // 0x50
        Delegate_140538C80* pEnd;           // 0x58
        Delegate_140538C80* begin() const { return pBegin; }
        Delegate_140538C80* end() const { return pEnd; }
    } tOnRemove;

    void Remove(Registry_140538C80& tRegistry, unsigned int nEntity);
};

inline unsigned int& SparseRef(unsigned int** ppSparse, unsigned int nEntity)
{
    return ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}

// Removes an entity: tells every listener, moves the last packed entity into its place, marks its sparse slot null
// (0xFFFFF), pops the packed list and lets the storage drop the element at that position.
// 0x0000000140538C80
void Storage_140538C80::Remove(Registry_140538C80& tRegistry, unsigned int nEntity)
{
    for (Delegate_140538C80& tSlot : tOnRemove)
        tSlot.pfnCall(tSlot.pInstance, tRegistry, nEntity);
    unsigned int& nRef = SparseRef(ppSparse, nEntity);
    unsigned int nPosition = nRef;
    unsigned int nLast = pPackedEnd[-1];
    SparseRef(ppSparse, nLast) = nPosition;
    pPackedBegin[nPosition] = nLast;
    nRef = 0xFFFFF;
    --pPackedEnd;
    SwapAndPop(nPosition);
}
