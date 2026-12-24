extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_0000000141DD2314;   // 0x0000000141DD2314
extern bool g_0000000141D39C9A;   // 0x0000000141D39C9A

struct Setting_0000000140093760;
Setting_0000000140093760* sub_000000014009A4B0();   // 0x000000014009A4B0
struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs this caller tests the returned int of the pipe process

struct Registry_1400BD800;
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
void sub_00000001400C3270(Registry_1400BD800* pRegistry, int nId, int nA, int nB);   // 0x00000001400C3270

struct Slot_14012DFF0
{
    char pad00[0x1C];
    int nSkill;                     // 0x1C
    char pad20[0xB8 - 0x20];
};

struct Registry_14012DFF0
{
    char pad000[0xD20];
    unsigned char bReady;           // 0xD20
    char padD21[0xD28 - 0xD21];
    Slot_14012DFF0 aSlots[1];       // 0xD28
};

// Sends the player's slot skill on when the pipeline is running; true unless there is nothing to send.
// 0x000000014012DFF0
bool sub_000000014012DFF0()
{
    if (g_0000000141DCF25F)
        return false;
    if (!sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_000000014009A4B0())))
        return false;
    Registry_14012DFF0* pRegistry = reinterpret_cast<Registry_14012DFF0*>(sub_00000001400BD800());
    int nSkill = pRegistry->aSlots[g_0000000141DD2314].nSkill;
    if (nSkill == -1)
        return false;
    int bGuard = *(volatile unsigned char*)&g_0000000141D39C9A;
    if (bGuard)
        return true;
    int nId = g_0000000141DD2314;
    pRegistry = reinterpret_cast<Registry_14012DFF0*>(sub_00000001400BD800());
    if (pRegistry->bReady)
        sub_00000001400C3270(reinterpret_cast<Registry_1400BD800*>(pRegistry), nId, nSkill, 0);
    return true;
}
