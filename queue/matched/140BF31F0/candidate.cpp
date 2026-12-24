void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct RefCount_140BF31F0
{
    void* pVtable;                          // 0x00
    volatile long nUses;                    // 0x08
    unsigned long nWeaks;                   // 0x0C
};

struct Request_140BF31F0
{
    char _unk0x00[0x18];
    int nState;                             // 0x18
    char _unk0x1C[0x24];
    char* pError;                           // 0x40
};

template <class T>
struct WeakPtr_140BF31F0
{
    T* pPtr;                                // 0x00
    RefCount_140BF31F0* pRep;               // 0x08
    bool Expired() const { return pRep ? pRep->nUses == 0 : true; }
};

struct Callback_140BF31F0
{
    void* pVtable;                          // 0x00
    WeakPtr_140BF31F0<Request_140BF31F0> tWeak; // 0x08
    Request_140BF31F0* pRequest;            // 0x18
};

struct Result_140BF31F0
{
    unsigned int nHigh;                     // 0x00
    unsigned int nLow;                      // 0x04
};

// 0x0000000140BF31F0
void sub_0000000140BF31F0(Callback_140BF31F0* pThis, Result_140BF31F0* pResult)
{
    Result_140BF31F0 tResult = *pResult;
    if (!pThis->tWeak.Expired())
    {
        Request_140BF31F0* pRequest = pThis->pRequest;
        unsigned long long nError = ((unsigned long long)tResult.nHigh << 32) | tResult.nLow;
        if (nError)
        {
            sub_0000000140B57020("\"ReportPlayerRequest\"", 4, "<>", 0, "InternalCallback: failure. Error code: %u", nError);
            *(const char**)(pRequest->pError + 0x18) = "Failed to report player.";
            *(int*)(pRequest->pError + 0x28) = 15;
        }
        pRequest->nState = 3;
    }
}
