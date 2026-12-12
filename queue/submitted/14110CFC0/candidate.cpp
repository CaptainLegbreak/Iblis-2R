struct Optional_14110CFC0
{
    long long nValue;   // 0x00
    bool bHasValue;     // 0x08

    Optional_14110CFC0(const Optional_14110CFC0& other)
        : bHasValue(other.bHasValue)
    {
        if (bHasValue)
        {
            nValue = other.nValue;
        }
    }
};

struct Request_14110CFC0
{
    char pad0[0x8];                 // 0x00
    void* pOwner;                   // 0x08
    char aKey[0x28];                // 0x10
    char aArgs[0x28];               // 0x38
    Optional_14110CFC0 tOption;     // 0x60
    char aCallback[0x8];            // 0x70
};

void sub_000000014110AB50(void* pOwner, void* pKey, void* pArgs, Optional_14110CFC0 tOption, void* pCallback);   // 0x000000014110AB50

// 0x000000014110CFC0
void sub_000000014110CFC0(Request_14110CFC0* pRequest)
{
    void* pCallback = pRequest->aCallback;
    sub_000000014110AB50(pRequest->pOwner, pRequest->aKey, pRequest->aArgs, pRequest->tOption, pCallback);
}
