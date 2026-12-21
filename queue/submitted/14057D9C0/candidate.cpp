struct Inner_1405A26B0;
void Member_140079D20(char* pMember);   // 0x0000000140085E30
// iblis: differs LTCG dropped the three unused trailing arguments at this call site
void Payload_1402A5F60(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc);   // 0x0000000140088E90

struct Object_14057D9C0
{
    char pad00[0xB8];
    char* pTable;                           // 0xB8
    void* pFirst;                           // 0xC0
    void* pSecond;                          // 0xC8
    int nValue;                             // 0xD0
};

// Move-assigns the object: the base part, then steals the table at 0xB8.
// 0x000000014057D9C0
Object_14057D9C0* sub_000000014057D9C0(Object_14057D9C0* pThis, Object_14057D9C0* pFrom)
{
    Payload_1402A5F60((Inner_1405A26B0*)pThis, (Inner_1405A26B0*)pFrom);
    Member_140079D20((char*)&pThis->pTable);
    pThis->pTable = pFrom->pTable;
    pThis->nValue = pFrom->nValue;
    pThis->pSecond = pFrom->pSecond;
    pThis->pFirst = pFrom->pFirst;
    pFrom->pSecond = nullptr;
    pFrom->pFirst = nullptr;
    return pThis;
}
