// iblis: std:c++17
// 0x0000000140604750  move a grid's cursor left to the nearest column that accepts it, with the cursor sound
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140142650();   // 0x0000000140142650
int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs the caller tests the int it returns
int sub_000000014009AA70(const char* szName);   // 0x000000014009AA70
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
extern char g_0000000141DCF25F; // 0x0000000141DCF25F
extern unsigned char g_0000000141DEBB2D; // 0x0000000141DEBB2D

struct PanelGroup;
void sub_00000001405ED9A0(PanelGroup* pGroup, void* pWidget); // 0x00000001405ED9A0

struct UI
{
    char pad00[0xB8];
    bool pending;                   // 0xB8
    char padB9[0xD0 - 0xB9];
    PanelGroup* group;              // 0xD0
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8

struct Cell_140604750
{
    int nColumn;
    int nRow;
};

struct Grid_140604750
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16();
    virtual bool CanSelect(Cell_140604750 tCell);   // 0x88
    virtual void Slot18();
    virtual bool Select(Cell_140604750 tCell);      // 0x98

    char pad008[0x338 - 0x8];
    char pad338[0x398 - 0x338];
    char tWidget[0x544 - 0x398];    // 0x398
    int nColumn;                    // 0x544
    int nRow;                       // 0x548

    void sub_0000000140604750();
};

inline void PlayCursorSound_140604750()
{
    if (g_0000000141DCF25F && !g_0000000141DEBB2D && sub_00000001407B2D20(sub_0000000140142650()))
    {
        int nSoundId = sub_000000014009AA70((const char*)(const_cast<char*>("cursor_movement_hd")));
        if (nSoundId)
            sub_00000001400F0180(nSoundId, nullptr, nullptr, nullptr, false);
    }
}

inline bool Moved_140604750()
{
    UI* pUI = g_0000000141E076A8;
    return pUI && pUI->pending;
}

// 0x0000000140604750
void Grid_140604750::sub_0000000140604750()
{
    int nNewColumn = nColumn;
    if (nNewColumn > 0)
    {
        do
            --nNewColumn;
        while (nNewColumn > 0 && !CanSelect(Cell_140604750{ nNewColumn, nRow }));
        if (Select(Cell_140604750{ nNewColumn, nRow }))
        {
            PlayCursorSound_140604750();
            if (UI* __restrict pUI = g_0000000141E076A8)
                pUI->pending = true;
        }
    }
    if (!Moved_140604750())
        sub_00000001405ED9A0(g_0000000141E076A8->group, tWidget);
}
