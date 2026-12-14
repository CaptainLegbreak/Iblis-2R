// 0x00000001406CDBD0: registers the two callbacks from the table, runs the setup step, sets the two state flags,
// destroys the eight 0x18-byte entries of the second table and runs the final step with 0; always reports success.

struct Callback_1406CDBD0
{
    int nId;
    bool (*pfnCallback)();
};

void sub_0000000140089CE0(int nId, bool (*pfnCallback)());   // 0x0000000140089CE0
void sub_0000000140160170();   // 0x0000000140160170
void sub_0000000140161930(int nValue);   // 0x0000000140161930
void sub_0000000140663DD0(void* pMember);   // 0x0000000140663DD0
// iblis: differs the member destructor takes only the member; the four-argument declarations came from a forwarder that passes its registers through

struct Entry_1406CDBD0
{
    char aData[0x18];
};

extern Callback_1406CDBD0 g_0000000141A88E18[2];   // 0x0000000141A88E18
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern bool g_0000000141EDADCF;   // 0x0000000141EDADCF
extern Entry_1406CDBD0 g_00000001419E9D38[8];   // 0x00000001419E9D38

// 0x00000001406CDBD0
int sub_00000001406CDBD0()
{
    Callback_1406CDBD0* pCallback = g_0000000141A88E18;
    for (int i = 0; i < 2; ++i)
    {
        sub_0000000140089CE0(pCallback->nId, pCallback->pfnCallback);
        ++pCallback;
    }
    sub_0000000140160170();
    g_0000000141EDADCC = false;
    g_0000000141EDADCF = true;
    for (int i = 0; i < 8; i++)
        sub_0000000140663DD0(&g_00000001419E9D38[i]);
    sub_0000000140161930(0);
    return 1;
}
