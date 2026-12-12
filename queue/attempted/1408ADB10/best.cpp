struct Context_1408ADAC0;
struct Key_1408ADB10
{
    int nFirst;
    int nSecond;
};
struct Entry_1408ADB10
{
    int nId;
    void (*pfnHandler)(Context_1408ADAC0* pOwner);
};
int sub_00000001405BA470();   // 0x00000001405BA470
void sub_00000001408ADAC0(Context_1408ADAC0* pOwner);   // 0x00000001408ADAC0
void sub_00000001406E84E0(void* pRegistry, Key_1408ADB10* pKey, Entry_1408ADB10* pEntry);   // 0x00000001406E84E0
extern void* g_0000000141E29410;   // 0x0000000141E29410

// 0x00000001408ADB10
void sub_00000001408ADB10()
{
    Key_1408ADB10 tKey;
    tKey.nFirst = sub_00000001405BA470();
    tKey.nSecond = sub_00000001405BA470();
    Entry_1408ADB10 tEntry;
    tEntry.nId = (int)(*(unsigned long long*)&tKey >> 32);
    tEntry.pfnHandler = sub_00000001408ADAC0;
    sub_00000001406E84E0(&g_0000000141E29410, &tKey, &tEntry);
}
