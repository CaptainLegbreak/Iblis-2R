// Move constructor: copies the first word, move-constructs the small array, takes the owned pointer from the
// source (left empty), then move-constructs the trailing member.
struct Array_140510050;
void sub_0000000140510050(Array_140510050* pThis, Array_140510050* pOther);   // 0x0000000140510050

struct Member_140962820
{
    char a[0x10];
};
void sub_000000014093EF50(Member_140962820* pThis, Member_140962820* pFrom);   // 0x000000014093EF50

// A small array with fifteen inline 8-byte slots.
struct SmallArray_0000000140940200
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    void* aInline[15];                      // 0x18

    SmallArray_0000000140940200()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 15;
        bNotOwned = 1;
    }
};

struct Object_0000000140940200
{
    void* p00;                              // 0x00
    SmallArray_0000000140940200 tArray;     // 0x08
    void* pOwned;                           // 0x98
    Member_140962820 member;                // 0xA0

    Object_0000000140940200(Object_0000000140940200* pFrom);
};

// 0x0000000140940200
Object_0000000140940200::Object_0000000140940200(Object_0000000140940200* pFrom)
    : p00(pFrom->p00)
{
    sub_0000000140510050(reinterpret_cast<Array_140510050*>(&tArray), (Array_140510050*)(reinterpret_cast<const Array_140510050*>(&pFrom->tArray)));
    pOwned = 0;
    pOwned = pFrom->pOwned;
    pFrom->pOwned = 0;
    sub_000000014093EF50(&member, &pFrom->member);
}
