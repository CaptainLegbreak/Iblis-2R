struct Unit { int type; int cls; int id; int mode; };
struct Settings_077F30 { char pad[0x5C]; unsigned char b5C; };
struct Entry_140156D60 { char pad[0x20]; unsigned char b20; char pad21[0x78 - 0x21]; };
struct Registry_1400D4F90
{
    char pad000[0xD20];
    unsigned char bReady;                     // 0xD20
    char padD21[0x1610 - 0xD21];
    Entry_140156D60* pTable;              // 0x1610
};
struct Thing_1400AB080;

extern unsigned char g_0000000141D6826D;   // 0x0000000141D6826D
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern bool g_0000000141E28F1A;   // 0x0000000141E28F1A

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
bool sub_00000001400A03E0(int nValue);   // 0x00000001400A03E0
int sub_0000000140150290(int n);   // 0x0000000140150290
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400AB080();   // 0x00000001400AB080
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs this caller tests the int it leaves in eax (test eax,eax after the call) and passes the setting object from 0x1400AB080
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90
void sub_00000001400DAA50(Registry_1400D4F90* pRegistry, int nId, int nA, bool bB);   // 0x00000001400DAA50
// iblis: differs this caller passes its bool flag through, zero-extended into r9d (movzx r9d, sil) as a bool argument
void sub_00000001401504C0(int nIndex, int nArg);   // 0x00000001401504C0

// 0x0000000140156D60
void sub_0000000140156D60(int nSlot, bool bFallback)
{
    if (g_0000000141D6826D)
        return;
    Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
    if (!pUnit || pUnit->mode == 17)
        return;
    if (nSlot > 8 && g_0000000141E11688 && g_0000000141E11688->b5C == 1)
        return;
    if (sub_00000001400A03E0(3))
        return;
    int nIndex = sub_0000000140150290(nSlot);
    if (sub_0000000140823E40(sub_00000001400AB080()))
    {
        Registry_1400D4F90* pData = sub_00000001400D4F90();
        if (nIndex == -1 || (unsigned)(nIndex - 0x165) <= 7 || nIndex == 0x172 || !pData->pTable[nIndex].b20)
        {
            if ((*(volatile bool*)&g_0000000141E28F1A))
                return;
            int nId = g_PlayerIndex;
            Registry_1400D4F90* pData2 = sub_00000001400D4F90();
            if (!pData2->bReady || nSlot == -1)
                return;
            sub_00000001400DAA50(pData2, nId, nSlot, bFallback);
            return;
        }
    }
    if (bFallback)
        sub_00000001401504C0(nSlot, 0);
}
