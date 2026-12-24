struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Source_1412F6440
{
    char pad00[0x88];
    const char* pData;                      // 0x88
    unsigned long long nSize;               // 0x90
};

struct Owner_1412F6440
{
    char pad000[0x260];
    Source_1412F6440* pSource;              // 0x258
};

struct Object_1412F6440
{
    void* p00;                              // 0x00
    Owner_1412F6440* pOwner;                // 0x08
};

// Copies the owner's source text into pOut, or an empty string when there is no source.
// 0x00000001412F6440
void* sub_00000001412F6440(Object_1412F6440* pObject, void* pOut)
{
    if (pObject->pOwner->pSource)
    {
        sub_000000014005CDB0((String_1400357E0*)pOut, (const char*)pObject->pOwner->pSource->pData, pObject->pOwner->pSource->nSize);
    }
    else
    {
        sub_000000014005CDB0((String_1400357E0*)pOut, "", 0);
    }

    return pOut;
}
