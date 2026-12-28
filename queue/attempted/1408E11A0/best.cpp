// 0x00000001408E11A0

struct State_1408E11A0
{
    int nState;                             // 0x00
    int pad04[3];                           // 0x04

    bool IsClosed() const { return nState < 0; }
};

struct Store_1408E11A0
{
    char pad00[0x38];
    State_1408E11A0 tState;                 // 0x38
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
        {
            State_1408E11A0 tState = pStore->tState;
            return !tState.IsClosed();
        }
        return bOpen;
    }
};

int* sub_0000000140E81590(Store_1408E11A0* pStore, int* pId, const char* szName);   // 0x0000000140E81590
bool sub_0000000140E81680(Store_1408E11A0* pStore, int nId, int nKind, const void* pValue);   // 0x0000000140E81680

// 0x00000001408E11A0
bool sub_00000001408E11A0(Owner_1408E11A0* pOwner, Key_1408E11A0** ppKey, void* pExtra)
{
    Store_1408E11A0* pStore = pOwner->pStore;
    if (pOwner->IsOpen() && pStore)
    {
        __declspec(align(8)) int nId;
        return sub_0000000140E81680(pStore, *sub_0000000140E81590(pStore, &nId, (*ppKey)->aText), 0x21, pExtra);
    }
    return false;
}
