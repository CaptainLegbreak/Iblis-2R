void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Source_141384CB0
{
    char pad00[0x60];
    const char* pData;                      // 0x60
    unsigned long long nSize;               // 0x68
};

struct Owner_141384CB0
{
    char pad000[0x258];
    Source_141384CB0* pSource;              // 0x258
};

struct Object_141384CB0
{
    void* p00;                              // 0x00
    Owner_141384CB0* pOwner;                // 0x08
};

// Copies the owner's source text into pOut, or an empty string when there is no source.
// 0x0000000141384CB0
void* sub_0000000141384CB0(Object_141384CB0* pObject, void* pOut)
{
    if (pObject->pOwner->pSource)
    {
        sub_000000014005CDA0(pOut, pObject->pOwner->pSource->pData, pObject->pOwner->pSource->nSize);
    }
    else
    {
        sub_000000014005CDA0(pOut, g_00000001415F6C40, 0);
    }

    return pOut;
}
