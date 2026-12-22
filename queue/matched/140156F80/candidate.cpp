// 0x0000000140156F80  slot-keyed state dispatch wrapper
extern unsigned char g_0000000141D6826D;   // 0x0000000141D6826D
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern bool g_0000000141E28F1A;   // 0x0000000141E28F1A

struct Unit
{
    char pad00[0xC];
    int mode;                        // +0x0C
};
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
bool sub_00000001400A03E0(int nValue);   // 0x00000001400A03E0
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400AB080();   // 0x00000001400AB080
struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs this caller tests the returned int of the pipe process
int sub_0000000140150290(int nSlot);   // 0x0000000140150290

struct Entry_140156F80
{
    char pad00[0x20];
    unsigned char bFlag;             // +0x20
    char pad21[0x78 - 0x21];
};
struct Registry_140156F80
{
    char pad00[0xD20];
    unsigned char bReady;            // +0xD20
    char padD21[0x1610 - 0xD21];
    Entry_140156F80* pTable;         // +0x1610
};
struct Registry_1400D4F90;
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90
void sub_00000001400DAA50(Registry_1400D4F90* pRegistry, int nId, int nA, int nB);   // 0x00000001400DAA50

// 0x0000000140156F80
void sub_0000000140156F80()
{
    if (g_0000000141D6826D)
        return;
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
        return;
    if (pPlayer->mode == 0x11)
        return;
    if (sub_00000001400A03E0(3))
        return;
    int nSkill = sub_0000000140150290(0);
    long long nSkill64 = nSkill;
    if (!sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_00000001400AB080())))
        return;
    Registry_140156F80* pRegistry = reinterpret_cast<Registry_140156F80*>(sub_00000001400D4F90());
    if (nSkill != -1 && (unsigned)(nSkill - 0x165) > 7 && nSkill != 0x172)
    {
        Entry_140156F80* pTable = pRegistry->pTable;
        if (pTable[nSkill64].bFlag)
            return;
    }
    int bGuard = *(volatile unsigned char*)&g_0000000141E28F1A;
    if (bGuard)
        return;
    int nId = g_PlayerIndex;
    pRegistry = reinterpret_cast<Registry_140156F80*>(sub_00000001400D4F90());
    if (!pRegistry->bReady)
        return;
    sub_00000001400DAA50(reinterpret_cast<Registry_1400D4F90*>(pRegistry), nId, 0, 0);
}
