struct String_14007A040;
void Member_14006EFD0(char* pMember);   // 0x0000000140077120
// iblis: differs LTCG dropped the three unused trailing arguments at this call site
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Object_14050EFB0
{
    char pad00[0xB8];
    char* pTable;                           // 0xB8
    void* pFirst;                           // 0xC0
    void* pSecond;                          // 0xC8
    int nValue;                             // 0xD0
};

// Move-assigns the object: the base part, then steals the table at 0xB8.
// 0x000000014050EFB0
Object_14050EFB0* sub_000000014050EFB0(Object_14050EFB0* pThis, Object_14050EFB0* pFrom)
{
    ((String_14007A040*)pThis)->MoveFrom(*(String_14007A040*)((String_14007A040*)pFrom));
    Member_14006EFD0((char*)&pThis->pTable);
    pThis->pTable = pFrom->pTable;
    pThis->nValue = pFrom->nValue;
    pThis->pSecond = pFrom->pSecond;
    pThis->pFirst = pFrom->pFirst;
    pFrom->pSecond = nullptr;
    pFrom->pFirst = nullptr;
    return pThis;
}
