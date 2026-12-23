struct String_140088E90;
void Member_140079D20(char* pMember);   // 0x0000000140085E30
// iblis: differs LTCG dropped the three unused trailing arguments at this call site
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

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
    ((String_140088E90*)pThis)->MoveFrom(*(String_140088E90*)((String_140088E90*)pFrom));
    Member_140079D20((char*)&pThis->pTable);
    pThis->pTable = pFrom->pTable;
    pThis->nValue = pFrom->nValue;
    pThis->pSecond = pFrom->pSecond;
    pThis->pFirst = pFrom->pFirst;
    pFrom->pSecond = nullptr;
    pFrom->pFirst = nullptr;
    return pThis;
}
