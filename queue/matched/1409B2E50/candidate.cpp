// Move constructor: copies the first word, move-constructs the small array, takes the owned pointer from the
// source (left empty), then move-constructs the trailing member.
struct SmallArray_140839220;
void sub_000000014057EA60(SmallArray_140839220* pThis, const SmallArray_140839220* pOther);   // 0x000000014057EA60

struct Member_1409D5430
{
    char a[0x10];
};
void sub_00000001409B1BA0(Member_1409D5430* pThis, Member_1409D5430* pFrom);   // 0x00000001409B1BA0

// A small array with fifteen inline 8-byte slots.
struct SmallArray_00000001409B2E50
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    void* aInline[15];                      // 0x18

    SmallArray_00000001409B2E50()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 15;
        bNotOwned = 1;
    }
};

struct Object_00000001409B2E50
{
    void* p00;                              // 0x00
    SmallArray_00000001409B2E50 tArray;     // 0x08
    void* pOwned;                           // 0x98
    Member_1409D5430 member;                // 0xA0

    Object_00000001409B2E50(Object_00000001409B2E50* pFrom);
};

// 0x00000001409B2E50
Object_00000001409B2E50::Object_00000001409B2E50(Object_00000001409B2E50* pFrom)
    : p00(pFrom->p00)
{
    sub_000000014057EA60(reinterpret_cast<SmallArray_140839220*>(&tArray), reinterpret_cast<const SmallArray_140839220*>(&pFrom->tArray));
    pOwned = 0;
    pOwned = pFrom->pOwned;
    pFrom->pOwned = 0;
    sub_00000001409B1BA0(&member, &pFrom->member);
}
