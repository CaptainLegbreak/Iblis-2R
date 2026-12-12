struct Owner_1408A9940;
struct Key_1408A9AA0
{
    int nFirst;
    int nSecond;
};
struct Entry_1408A9AA0
{
    int nId;
    void (*pfnHandler)(Owner_1408A9940* pOwner);
};
int sub_00000001405B9E70();   // 0x00000001405B9E70
void sub_00000001408A9940(Owner_1408A9940* pOwner);   // 0x00000001408A9940
void sub_00000001406E84E0(void* pRegistry, Key_1408A9AA0* pKey, Entry_1408A9AA0* pEntry);   // 0x00000001406E84E0
extern void* g_0000000141E29410;   // 0x0000000141E29410

// 0x00000001408A9AA0
void sub_00000001408A9AA0()
{
    Key_1408A9AA0 tKey;
    tKey.nFirst = sub_00000001405B9E70();
    tKey.nSecond = sub_00000001405B9E70();
    Entry_1408A9AA0 tEntry;
    tEntry.nId = (int)(*(unsigned long long*)&tKey >> 32);
    tEntry.pfnHandler = sub_00000001408A9940;
    sub_00000001406E84E0(&g_0000000141E29410, &tKey, &tEntry);
}
