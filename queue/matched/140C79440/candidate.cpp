extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_0000000140135760();   // 0x0000000140135760
void sub_00000001415222E0();   // 0x00000001415222E0
struct Table_1401DB770;
bool sub_00000001401DB770(Table_1401DB770* pTables, unsigned int nTable);   // 0x00000001401DB770
extern char g_0000000141E99E90[]; // 0x0000000141E99E90
extern int g_PlayerIndex;   // 0x0000000141DD2314

// non-original: initializer token models the shared table's set-up on first use and its observed atexit thunk.
struct Init_140C79440
{
    Init_140C79440()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Panel_140C79440;
void sub_0000000140C7B190(Panel_140C79440* pPanel);   // 0x0000000140C7B190

struct Panel_140C79440
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Refresh();                 // +0x18

    char unk0x08[0x51 - 0x08];
    bool bVisible;                          // 0x51
    char unk0x52[0x58 - 0x52];
    Panel_140C79440** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

// Updates the panel when the local player passes the check, then refreshes each visible child of a visible panel.
// 0x0000000140C79440
void sub_0000000140C79440(Panel_140C79440* pPanel)
{
    static Init_140C79440 init;
    if (sub_00000001401DB770((Table_1401DB770*)g_0000000141E99E90, g_PlayerIndex))
        sub_0000000140C7B190(pPanel);
    if (!pPanel->bVisible)
        return;
    for (Panel_140C79440** pp = pPanel->ppChildren, **ppEnd = pPanel->ppChildren + pPanel->nChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bVisible)
            (*pp)->Refresh();
    }
}
