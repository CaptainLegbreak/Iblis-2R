struct Context_1408ADA20;
struct Key_1408ADA70
{
    int nFirst;
    int nSecond;
};
struct Entry_1408ADA70
{
    int nId;
    void (*pfnHandler)(Context_1408ADA20* pOwner);
};
int sub_00000001405B9DB0();   // 0x00000001405B9DB0
void sub_00000001408ADA20(Context_1408ADA20* pOwner);   // 0x00000001408ADA20
void sub_00000001406E84E0(void* pRegistry, Key_1408ADA70* pKey, Entry_1408ADA70* pEntry);   // 0x00000001406E84E0
extern void* g_0000000141E29410;   // 0x0000000141E29410

// 0x00000001408ADA70
void sub_00000001408ADA70()
{
    Key_1408ADA70 tKey;
    tKey.nFirst = sub_00000001405B9DB0();
    tKey.nSecond = sub_00000001405B9DB0();
    Entry_1408ADA70 tEntry;
    tEntry.nId = (int)(*(unsigned long long*)&tKey >> 32);
    tEntry.pfnHandler = sub_00000001408ADA20;
    sub_00000001406E84E0(&g_0000000141E29410, &tKey, &tEntry);
}
