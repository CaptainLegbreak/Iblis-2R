struct D2Entry140F5E500Strc
{
    volatile int nValue;                // 0x00
    char pad0x04[0x78 - 0x04];
};

struct D2Object140F5E500Strc
{
    char pad0x00[0x144];
    D2Entry140F5E500Strc aEntries[1];   // 0x144
    char pad0x1BC[0x1C4 - 0x1BC];
    unsigned int nIndex;                // 0x1C4
};

// nValue reads as mov eax,[...]; test eax,eax: a volatile (likely atomic) field.
// 0x0000000140F5E500
bool sub_0000000140F5E500(void* pUnused, D2Object140F5E500Strc* pObject)
{
    return pObject && pObject->aEntries[pObject->nIndex].nValue != 0;
}
