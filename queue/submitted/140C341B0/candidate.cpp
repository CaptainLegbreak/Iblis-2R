struct Panel_140C350B0
{
    char pad0[0x168];
    bool bEnabled;          // 0x168
    char pad169[0x428 - 0x169];
    char tChild[0x8];       // 0x428
};

extern bool g_0000000141CFC61C;   // 0x0000000141CFC61C
struct Result_14008D2C0
{
    void Reset();   // 0x000000014008D2C0
};
struct Setting_0000000140093760;
Setting_0000000140093760* sub_00000001400982C0();   // 0x00000001400982C0
int sub_00000001407B2D20(void* pSettings);   // 0x00000001407B2D20
// iblis: differs the caller tests the int it returns
void sub_0000000140C350B0(Panel_140C350B0* pPanel);   // 0x0000000140C350B0

// 0x0000000140C341B0
void sub_0000000140C341B0(Panel_140C350B0* pPanel)
{
    pPanel->bEnabled = sub_00000001407B2D20(((void*)sub_00000001400982C0())) && !g_0000000141CFC61C;
    sub_0000000140C350B0(pPanel);
}
