struct Entry_140999020
{
    unsigned int nKey;                  // 0x00
    char pad04[0x08 - 0x04];
    const void* pData;                  // 0x08
    char pad10[0x18 - 0x10];
    unsigned int nSize;                 // 0x18
    char pad1C[0x20 - 0x1C];
};
struct Table_140999020;
Entry_140999020* sub_0000000140999020(const Table_140999020* pTable, const unsigned int* pKey);   // 0x0000000140999020
extern const unsigned int g_000000014165BBA8[];   // 0x000000014165BBA8

class Sink_1408879F0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Write(int nKind, const void* pData, unsigned int nSize, int nFlags);   // slot 73 (+0x248)
};

struct Device_1408879F0
{
    char pad00[0x20];
    Sink_1408879F0 tSink;               // 0x20
};

struct Context_1408879F0
{
    char pad00[0x08];
    Device_1408879F0* pDevice;          // 0x08
};

struct Owner_1408879F0
{
    Context_1408879F0* pContext;        // 0x00
    char pad08[0x20 - 0x08];
    char* pTables;                      // 0x20
};

// Picks the table key from the flags (4, 8, 0x20, else the first), looks the entry up and writes it to the sink.
// 0x00000001408879F0
void sub_00000001408879F0(void* pUnused, Owner_1408879F0* pOwner, unsigned int nFlags)
{
    int nIndex;
    if (nFlags & 4)
        nIndex = 1;
    else if (nFlags & 8)
        nIndex = 2;
    else
    {
        nIndex = 0;
        if (nFlags & 0x20)
            nIndex = 3;
    }
    Entry_140999020* pEntry = sub_0000000140999020((const Table_140999020*)(pOwner->pTables + 0x3878), &g_000000014165BBA8[nIndex]);
    pOwner->pContext->pDevice->tSink.Write(0x1B, pEntry->pData, pEntry->nSize, 0xA0);
}
