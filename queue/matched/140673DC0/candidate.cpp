// iblis: std:c++17
// 0x0000000140673DC0  move a grid's cursor up to the nearest row that accepts it, with the cursor sound
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_0000000140170DF0();   // 0x0000000140170DF0
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs the caller tests the int it returns
int sub_00000001400AB7F0(const char* szName);   // 0x00000001400AB7F0
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7
extern unsigned char g_0000000141EDADCD; // 0x0000000141EDADCD

struct PanelGroup;
void sub_000000014065D360(PanelGroup* pGroup, void* pWidget); // 0x000000014065D360

struct UI
{
    char pad00[0xB8];
    bool pending;                   // 0xB8
    char padB9[0xD0 - 0xB9];
    PanelGroup* group;              // 0xD0
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910

struct Cell_140673DC0
{
    int nColumn;
    int nRow;
};

struct Grid_140673DC0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16();
    virtual bool CanSelect(Cell_140673DC0 tCell);   // 0x88
    virtual void Slot18();
    virtual bool Select(Cell_140673DC0 tCell);      // 0x98

    char pad008[0x338 - 0x8];
    char tWidget[0x544 - 0x338];    // 0x338
    int nColumn;                    // 0x544
    int nRow;                       // 0x548

    void sub_0000000140673DC0();
};

inline void PlayCursorSound_140673DC0()
{
    if (g_0000000141EBE4B7 && !g_0000000141EDADCD && sub_0000000140823E40(sub_0000000140170DF0()))
    {
        int nSoundId = sub_00000001400AB7F0((const char*)(const_cast<char*>("cursor_movement_hd")));
        if (nSoundId)
            sub_000000014010F530(nSoundId, nullptr, nullptr, nullptr, false);
    }
}

inline bool Moved_140673DC0()
{
    UI* pUI = g_0000000141EF6910;
    return pUI && pUI->pending;
}

// 0x0000000140673DC0
void Grid_140673DC0::sub_0000000140673DC0()
{
    int nNewRow = nRow;
    if (nNewRow > 0)
    {
        do
            --nNewRow;
        while (nNewRow > 0 && !CanSelect(Cell_140673DC0{ nColumn, nNewRow }));
        if (Select(Cell_140673DC0{ nColumn, nNewRow }))
        {
            PlayCursorSound_140673DC0();
            if (UI* __restrict pUI = g_0000000141EF6910)
                pUI->pending = true;
        }
    }
    if (!Moved_140673DC0())
        sub_000000014065D360(g_0000000141EF6910->group, tWidget);
}
