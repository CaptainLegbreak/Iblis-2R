// Destroys the static element at 0x0000000141D61260 at exit.
struct Element_1407EE8C0
{
    char unk0x00[0x268];

    ~Element_1407EE8C0();   // 0x00000001407E4300
};

extern Element_1407EE8C0 g_0000000141D61260;   // 0x0000000141D61260

// 0x000000014152E050
void sub_000000014152E050()
{
    g_0000000141D61260.~Element_1407EE8C0();
}
