struct Owner_1405898A0;
struct Key_1405898F0
{
    int nFirst;
    int nSecond;
};
struct Entry_1405898F0
{
    int nId;
    void (*pfnHandler)(Owner_1405898A0* pOwner);
};
int sub_000000014059B8F0();   // 0x000000014059B8F0
void sub_00000001405898A0(Owner_1405898A0* pOwner);   // 0x00000001405898A0
void sub_00000001406E84E0(void* pRegistry, Key_1405898F0* pKey, Entry_1405898F0* pEntry);   // 0x00000001406E84E0
extern void* g_0000000141E29410;   // 0x0000000141E29410

// 0x00000001405898F0
void sub_00000001405898F0()
{
    Key_1405898F0 tKey;
    tKey.nFirst = sub_000000014059B8F0();
    tKey.nSecond = sub_000000014059B8F0();
    Entry_1405898F0 tEntry;
    tEntry.nId = (int)(*(unsigned long long*)&tKey >> 32);
    tEntry.pfnHandler = sub_00000001405898A0;
    sub_00000001406E84E0(&g_0000000141E29410, &tKey, &tEntry);
}
