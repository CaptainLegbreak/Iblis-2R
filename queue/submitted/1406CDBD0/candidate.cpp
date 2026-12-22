// Registers the callbacks of two global tables (2 and 8 entries) by id.

struct Callback_140528150
{
    int nId;                                    // 0x00
    bool (*pfnCallback)();                      // 0x08
};

struct Handler_1406CDBD0
{
    char unk0x00[0x18];
};
extern Callback_140528150 g_0000000141A88E18[2];   // 0x0000000141A88E18
extern Handler_1406CDBD0 g_00000001419E9D38[8];   // 0x00000001419E9D38

void sub_0000000140089CE0(int nId, bool (*pfnCallback)());   // 0x0000000140089CE0

void sub_0000000140160170();   // 0x0000000140160170
void sub_0000000140161930(int nUnused, int nValue);   // 0x0000000140161930
// iblis: differs this unit's own view of the types; same registers and sizes
void Release(Handler_1406CDBD0* pHandler);   // 0x0000000140663DD0
// iblis: differs this unit's own view of the types; same registers and sizes
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern bool g_0000000141EDADCF;   // 0x0000000141EDADCF

// 0x00000001406CDBD0
int sub_00000001406CDBD0()
{
    {
        Callback_140528150* pEntry = g_0000000141A88E18;
        unsigned long long n = 2;
        while (n--)
        {
            sub_0000000140089CE0(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
    sub_0000000140160170();
    g_0000000141EDADCC = false;
    g_0000000141EDADCF = true;
    {
        Handler_1406CDBD0* pEntry = g_00000001419E9D38;
        unsigned long long n = 8;
        while (n--)
        {
            Release(pEntry);
            ++pEntry;
        }
    }
    sub_0000000140161930(0, 0);
    return 1;
}
