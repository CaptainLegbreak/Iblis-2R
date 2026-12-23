void* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the object that 0x14087BF90 releases the entry into
struct Owner_14087BF90;
struct Item_14087BF90;
void sub_000000014087BF90(Owner_14087BF90* pOwner, Item_14087BF90* pItem);   // 0x000000014087BF90

struct PointerArray_1408DFDB0
{
    void** ppData;   // 0x00
    unsigned long long nCount;   // 0x08
};

// Releases every non-null entry of the array through 0x14087BF90 and empties it.
// 0x00000001408DFDB0
void sub_00000001408DFDB0(PointerArray_1408DFDB0* pArray)
{
    void** ppEnd = pArray->ppData + pArray->nCount;
    for (void** ppEntry = pArray->ppData; ppEntry != ppEnd; ++ppEntry)
    {
        if (*ppEntry)
        {
            void* pTarget = sub_000000014085BA30();
            sub_000000014087BF90((Owner_14087BF90*)pTarget, (Item_14087BF90*)(*ppEntry));
        }
    }
    pArray->nCount = 0;
}
