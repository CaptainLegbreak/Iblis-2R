void* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs returns the object that 0x14080AD80 releases the entry into
struct Owner_14080AD80;
struct Item_14080AD80;
void sub_000000014080AD80(Owner_14080AD80* pOwner, Item_14080AD80* pItem);   // 0x000000014080AD80

struct PointerArray_14086E970
{
    void** ppData;   // 0x00
    unsigned long long nCount;   // 0x08
};

// Releases every non-null entry of the array through 0x14080AD80 and empties it.
// 0x000000014086E970
void sub_000000014086E970(PointerArray_14086E970* pArray)
{
    void** ppEnd = pArray->ppData + pArray->nCount;
    for (void** ppEntry = pArray->ppData; ppEntry != ppEnd; ++ppEntry)
    {
        if (*ppEntry)
        {
            void* pTarget = sub_00000001407EA880();
            sub_000000014080AD80((Owner_14080AD80*)pTarget, (Item_14080AD80*)(*ppEntry));
        }
    }
    pArray->nCount = 0;
}
