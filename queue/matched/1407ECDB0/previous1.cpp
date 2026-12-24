inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
struct Array_1407ECDB0
{
    unsigned long long* pData;   // 0x00
    unsigned int nCount;   // 0x08
    unsigned int nCapacity;   // 0x0C
};
bool sub_00000001407E61B0(Array_1407ECDB0* pArray, unsigned int nCapacity);   // 0x00000001407E61B0
struct Owner_1407ECDB0
{
    char pad0[0x20];
    Array_1407ECDB0 tArray;   // 0x20
};
// 0x00000001407ECDB0
void sub_00000001407ECDB0(Owner_1407ECDB0* pOwner, unsigned long long nValue)
{
    Array_1407ECDB0* pArray = &pOwner->tArray;
    const unsigned int nCount = pArray->nCount;
    const unsigned int nNewCount = nCount + 1;
    if (nCount >= pArray->nCapacity)
    {
        unsigned int nCapacity;
        if (!nNewCount)
        {
            nCapacity = nNewCount + 8;
        }
        else
        {
            nCapacity = nNewCount + 8 + (nNewCount >> 1);
            if (nCapacity < nNewCount)
            {
                return;
            }
        }
        if (!sub_00000001407E61B0(pArray, nCapacity))
        {
            return;
        }
    }
    unsigned long long* pData = pArray->pData;
    pArray->nCount = nNewCount;
    new (&pData[nCount]) unsigned long long(nValue);
}
