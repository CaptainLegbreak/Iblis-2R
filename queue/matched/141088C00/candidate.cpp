struct Optional_141088C00
{
    long long nValue;   // 0x00
    bool bHasValue;     // 0x08

    Optional_141088C00(const Optional_141088C00& other)
        : bHasValue(other.bHasValue)
    {
        if (bHasValue)
        {
            nValue = other.nValue;
        }
    }
};

struct Request_141088C00
{
    char pad0[0x8];                 // 0x00
    void* pOwner;                   // 0x08
    char aKey[0x28];                // 0x10
    char aArgs[0x28];               // 0x38
    Optional_141088C00 tOption;     // 0x60
    char aCallback[0x8];            // 0x70
};

void sub_0000000141086790(void* pOwner, void* pKey, void* pArgs, Optional_141088C00 tOption, void* pCallback);   // 0x0000000141086790

// 0x0000000141088C00
void sub_0000000141088C00(Request_141088C00* pRequest)
{
    void* pCallback = pRequest->aCallback;
    sub_0000000141086790(pRequest->pOwner, pRequest->aKey, pRequest->aArgs, pRequest->tOption, pCallback);
}
