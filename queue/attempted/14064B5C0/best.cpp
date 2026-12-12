void sub_0000000140BBDAF0(void* pQueue, void* pItem);   // 0x0000000140BBDAF0

struct Owner_14064B5C0
{
    char pad0[0x20];
    void* pQueue;   // 0x20
};

// 0x000000014064B5C0
void sub_000000014064B5C0(Owner_14064B5C0* pOwner, void* pItem)
{
    sub_0000000140BBDAF0(pOwner->pQueue, pItem);
}
