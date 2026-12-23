struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Source_141384C30
{
    char pad00[0x88];
    const char* pData;                      // 0x88
    unsigned long long nSize;               // 0x90
};

struct Owner_141384C30
{
    char pad000[0x258];
    Source_141384C30* pSource;              // 0x258
};

struct Object_141384C30
{
    void* p00;                              // 0x00
    Owner_141384C30* pOwner;                // 0x08
};

// Copies the owner's source text into pOut, or an empty string when there is no source.
// 0x0000000141384C30
void* sub_0000000141384C30(Object_141384C30* pObject, void* pOut)
{
    if (pObject->pOwner->pSource)
    {
        sub_000000014005CDA0((String_140035890*)pOut, (const char*)pObject->pOwner->pSource->pData, pObject->pOwner->pSource->nSize);
    }
    else
    {
        sub_000000014005CDA0((String_140035890*)pOut, (const char*)g_00000001415F6C40, 0);
    }

    return pOut;
}
