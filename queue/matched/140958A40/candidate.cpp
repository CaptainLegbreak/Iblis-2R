extern char g_0000000141C1C460[];   // 0x0000000141C1C460
extern void* g_0000000141674758[];   // 0x0000000141674758
struct Slots_140958A40
{
    void* pFirst;                    // 0x00
    void* pSecond;                   // 0x08
    void* pThird;                    // 0x10
};

struct Info_140958A40
{
    const void* pTable;              // 0x00
    void* pArgument;                 // 0x08
    int nSize;                       // 0x10
    int nKind;                       // 0x14
};

struct Message_140958A40
{
    const void* pVtbl;               // 0x00
    Info_140958A40 tInfo;            // 0x08
    Message_140958A40(Info_140958A40 t) : pVtbl(g_0000000141674758), tInfo(t) {}
};

void sub_0000000140957450(Slots_140958A40* pSlots, Message_140958A40* pMessage);   // 0x0000000140957450

// Returns false when all three slots are filled; otherwise posts a message (kind 4, size 0x80) carrying the argument
// and returns true.
// 0x0000000140958A40
bool sub_0000000140958A40(void* pUnused0, void* pArgument, void* pUnused2, Slots_140958A40* pSlots)
{
    if (pSlots->pFirst && pSlots->pSecond && pSlots->pThird)
        return false;
    Info_140958A40 tInfo = { g_0000000141C1C460, pArgument, 0x80, 4 };
    Message_140958A40 tMessage(tInfo);
    sub_0000000140957450(pSlots, &tMessage);
    return true;
}
