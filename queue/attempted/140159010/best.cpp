extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC
extern bool g_0000000141E28F1A;   // 0x0000000141E28F1A

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400AB080();   // 0x00000001400AB080
struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs this caller tests the returned int of the pipe process

struct Registry_1400D4F90;
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90
void sub_00000001400DAA50(Registry_1400D4F90* pRegistry, int nId, int nA, int nB);   // 0x00000001400DAA50

struct Slot_140159010
{
    char pad00[0x1C];
    int nSkill;                     // 0x1C
    char pad20[0xB8 - 0x20];
};

struct Registry_140159010
{
    char pad000[0xD20];
    unsigned char bReady;           // 0xD20
    char padD21[0xD28 - 0xD21];
    Slot_140159010 aSlots[1];       // 0xD28
};

// Sends the player's slot skill on when the pipeline is running; true unless there is nothing to send.
// 0x0000000140159010
bool sub_0000000140159010()
{
    if (g_0000000141EBE4B7)
        return false;
    if (!sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_00000001400AB080())))
        return false;
    Registry_140159010* pRegistry = reinterpret_cast<Registry_140159010*>(sub_00000001400D4F90());
    int nSkill = pRegistry->aSlots[g_0000000141EBE5EC].nSkill;
    if (nSkill == -1)
        return false;
    int bGuard = *(volatile unsigned char*)&g_0000000141E28F1A;
    if (bGuard)
        return true;
    int nId = g_0000000141EBE5EC;
    pRegistry = reinterpret_cast<Registry_140159010*>(sub_00000001400D4F90());
    if (pRegistry->bReady)
        sub_00000001400DAA50(reinterpret_cast<Registry_1400D4F90*>(pRegistry), nId, nSkill, 0);
    return true;
}
