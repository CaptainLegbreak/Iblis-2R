struct Edit_14061BED0;
struct Object;

// One stored option. Slot 1 brings its value up to date.
struct Setting_0000000140093760
{
    virtual void Slot0();
    virtual void Refresh();
};

struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs the definition is written as returning nothing; this caller uses what it leaves in eax
void sub_000000014061BE10(Edit_14061BED0* pEdit, int nValue);   // 0x000000014061BE10
void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0
Setting_0000000140093760* sub_0000000140C2A580();   // 0x0000000140C2A580
Setting_0000000140093760* sub_0000000140C2A6A0();   // 0x0000000140C2A6A0
Setting_0000000140093760* sub_0000000140C2A7D0();   // 0x0000000140C2A7D0
Setting_0000000140093760* sub_0000000140C2A8F0();   // 0x0000000140C2A8F0
Setting_0000000140093760* sub_0000000140C2AA10();   // 0x0000000140C2AA10
Setting_0000000140093760* sub_0000000140C2AB30();   // 0x0000000140C2AB30
Setting_0000000140093760* sub_0000000140C2AC50();   // 0x0000000140C2AC50

inline int GetValue(Setting_0000000140093760* pSetting)
{
    pSetting->Refresh();
    return sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(pSetting));
}

struct Owner_140CB4170
{
    void sub_0000000140CB3EF0(int nDifficulty);        // 0x0000000140CB3EF0

    char _unk0x000[0x1C0];
    Edit_14061BED0* pSlider1C0;                      // +0x1C0
    Edit_14061BED0* pSlider1C8;                      // +0x1C8
    Object* pToggle1D0;                      // +0x1D0
    Object* pToggle1D8;                      // +0x1D8
    Object* pToggle1E0;                      // +0x1E0
    Object* pToggle1E8;                      // +0x1E8
};

// Puts the remembered choices back into the panel's controls (the reverse of 0x140CB2ED0).
// 0x0000000140CB4000
void sub_0000000140CB4000(Owner_140CB4170* pPanel)
{
    pPanel->sub_0000000140CB3EF0(GetValue(sub_0000000140C2A580()));
    Edit_14061BED0* pSlider1C0 = pPanel->pSlider1C0;
    sub_000000014061BE10(pSlider1C0, GetValue(sub_0000000140C2A6A0()));
    Edit_14061BED0* pSlider1C8 = pPanel->pSlider1C8;
    sub_000000014061BE10(pSlider1C8, GetValue(sub_0000000140C2A7D0()));
    if (Object* pToggle = pPanel->pToggle1D0)
        sub_000000014060C1B0(pToggle, GetValue(sub_0000000140C2A8F0()) != 0);
    if (Object* pToggle = pPanel->pToggle1E0)
        sub_000000014060C1B0(pToggle, GetValue(sub_0000000140C2AA10()) != 0);
    if (Object* pToggle = pPanel->pToggle1D8)
        sub_000000014060C1B0(pToggle, GetValue(sub_0000000140C2AB30()) != 0);
    if (Object* pToggle = pPanel->pToggle1E8)
        sub_000000014060C1B0(pToggle, GetValue(sub_0000000140C2AC50()) != 0);
}
