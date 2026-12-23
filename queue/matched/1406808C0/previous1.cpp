void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct sub_00000001406808C0Strc
{
    char pad0[0x558];
    const char* pData;
    unsigned long long nSize;
};

// 0x00000001406808C0
void* sub_00000001406808C0(sub_00000001406808C0Strc* p, void* pString)
{
    sub_000000014005CDA0(pString, p->pData, p->nSize);
    return pString;
}
