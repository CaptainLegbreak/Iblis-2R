void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Source_1412F64C0
{
    char pad00[0x60];
    const char* pData;                      // 0x60
    unsigned long long nSize;               // 0x68
};

struct Owner_1412F64C0
{
    char pad000[0x260];
    Source_1412F64C0* pSource;              // 0x258
};

struct Object_1412F64C0
{
    void* p00;                              // 0x00
    Owner_1412F64C0* pOwner;                // 0x08
};

// Copies the owner's source text into pOut, or an empty string when there is no source.
// 0x00000001412F64C0
void* sub_00000001412F64C0(Object_1412F64C0* pObject, void* pOut)
{
    if (pObject->pOwner->pSource)
    {
        sub_000000014005CDB0(pOut, pObject->pOwner->pSource->pData, pObject->pOwner->pSource->nSize);
    }
    else
    {
        sub_000000014005CDB0(pOut, "", 0);
    }

    return pOut;
}
