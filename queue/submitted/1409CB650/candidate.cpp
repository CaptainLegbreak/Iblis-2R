extern char g_0000000141D0B630[];   // 0x0000000141D0B630
extern void* g_00000001417619A8[];   // 0x00000001417619A8
struct Slots_1409CB650
{
    void* pFirst;                    // 0x00
    void* pSecond;                   // 0x08
    void* pThird;                    // 0x10
};

struct Info_1409CB650
{
    const void* pTable;              // 0x00
    void* pArgument;                 // 0x08
    int nSize;                       // 0x10
    int nKind;                       // 0x14
};

struct Message_1409CB650
{
    const void* pVtbl;               // 0x00
    Info_1409CB650 tInfo;            // 0x08
    Message_1409CB650(Info_1409CB650 t) : pVtbl(g_00000001417619A8), tInfo(t) {}
};

void sub_00000001409CA060(Slots_1409CB650* pSlots, Message_1409CB650* pMessage);   // 0x00000001409CA060

// Returns false when all three slots are filled; otherwise posts a message (kind 4, size 0x80) carrying the argument
// and returns true.
// 0x00000001409CB650
bool sub_00000001409CB650(void* pUnused0, void* pArgument, void* pUnused2, Slots_1409CB650* pSlots)
{
    if (pSlots->pFirst && pSlots->pSecond && pSlots->pThird)
        return false;
    Info_1409CB650 tInfo = { g_0000000141D0B630, pArgument, 0x80, 4 };
    Message_1409CB650 tMessage(tInfo);
    sub_00000001409CA060(pSlots, &tMessage);
    return true;
}
