extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_00000001401619A0();   // 0x00000001401619A0
void sub_00000001415B0A60();   // 0x00000001415B0A60
struct Table_14021EEC0;
bool sub_000000014021EEC0(Table_14021EEC0* pTables, unsigned int nTable);   // 0x000000014021EEC0
extern char g_0000000141F892A0[]; // 0x0000000141F892A0
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

// non-original: initializer token models the shared table's set-up on first use and its observed atexit thunk.
struct Init_140CFC260
{
    Init_140CFC260()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Panel_140CFC260;
void sub_0000000140CFDF90(Panel_140CFC260* pPanel);   // 0x0000000140CFDF90

struct Panel_140CFC260
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Refresh();                 // +0x18

    char unk0x08[0x51 - 0x08];
    bool bVisible;                          // 0x51
    char unk0x52[0x58 - 0x52];
    Panel_140CFC260** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

// Updates the panel when the local player passes the check, then refreshes each visible child of a visible panel.
// 0x0000000140CFC260
void sub_0000000140CFC260(Panel_140CFC260* pPanel)
{
    static Init_140CFC260 init;
    if (sub_000000014021EEC0((Table_14021EEC0*)g_0000000141F892A0, g_PlayerIndex))
        sub_0000000140CFDF90(pPanel);
    if (!pPanel->bVisible)
        return;
    for (Panel_140CFC260** pp = pPanel->ppChildren, **ppEnd = pPanel->ppChildren + pPanel->nChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bVisible)
            (*pp)->Refresh();
    }
}
