struct Store_1408E11A0
{
    char pad00[0x38];
    unsigned int nState;                    // 0x38: the top bit is set once it is closed

    bool IsClosed() const { return (nState >> 31) != 0; }
};

struct Key_1408E11A0
{
    volatile long nRefs;                    // 0x00
    char pad04[4];
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aText[1];                          // 0x18
};

struct Owner_1408E11A0
{
    char pad00[0x10];
    Store_1408E11A0* pStore;                // 0x10
    bool bOpen;                             // 0x18
    bool bFixed;                            // 0x19
    char pad1A[0x30 - 0x1A];
    char aWaiting[0x18];                    // 0x30

    bool IsOpen() const
    {
        if (pStore)
            return !pStore->IsClosed();
        return bOpen;
    }
};

int* sub_0000000140E81590(Store_1408E11A0* pStore, int* pId, const char* szName);   // 0x0000000140E81590
// Sets the value of an attribute by its number. LTCG dropped the last argument; the Debug build's typed wrappers
// (0x142FDCE30 for a float) all pass 0 for it.
bool sub_0000000140E81680(Store_1408E11A0* pStore, int nId, int nKind, const void* pValue, bool bLast);   // 0x0000000140E81680

// Sets a named attribute of three numbers of the running effect (PopcornFX), if there is one. True when it was set.
// 0x00000001408E11A0
bool sub_00000001408E11A0(Owner_1408E11A0* pOwner, Key_1408E11A0** ppKey, void* pExtra)
{
    Store_1408E11A0* pStore = pOwner->pStore;
    if (pOwner->IsOpen() && pStore)
    {
        int nId;
        return sub_0000000140E81680(pStore, *sub_0000000140E81590(pStore, &nId, (*ppKey)->aText), 0x21, pExtra, false);
    }
    return false;
}
