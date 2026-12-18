// ProcessGameSystemsBVT.cpp: after 0x140181750, takes the local player (0x142A98C70), its inventory (0x142A98C98)
// and the item on body location 4 (0x142A98C78, id kept at 0x142A98C88), and sends command 0x1C for that item.

struct D2UnitStrc;
struct D2InventoryStrc;

void sub_0000000140181750();   // 0x0000000140181750
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc);   // 0x00000001403886D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void sub_00000001400EC730(unsigned char nHeader, int nValue, int nOwnerGUID);   // 0x00000001400EC730
extern D2UnitStrc* g_0000000142A98C70;   // 0x0000000142A98C70
extern D2UnitStrc* g_0000000142A98C78;   // 0x0000000142A98C78
extern int g_0000000142A98C88;   // 0x0000000142A98C88
extern D2InventoryStrc* g_0000000142A98C98;   // 0x0000000142A98C98

// 0x00000001402566E0
void sub_00000001402566E0()
{
    sub_0000000140181750();
    g_0000000142A98C70 = sub_000000014009A480(sub_000000014008B2D0());
#line 489 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    g_0000000142A98C98 = UNITS_GetInventory(g_0000000142A98C70, __FILE__, __LINE__);
    g_0000000142A98C78 = INVENTORY_GetItemFromBodyLoc(g_0000000142A98C98, 4);
#line 491 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    g_0000000142A98C88 = UNITS_GetUnitId(g_0000000142A98C78, __FILE__, __LINE__);
#line 493 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    sub_00000001400EC730(0x1C, UNITS_GetUnitId(g_0000000142A98C78, __FILE__, __LINE__), 4);
}
