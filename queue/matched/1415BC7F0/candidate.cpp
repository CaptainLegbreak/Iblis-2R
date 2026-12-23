// Destroys the static element at 0x0000000141E50510 at exit.
struct Element_14085FB10
{
    char unk0x00[0x268];

    ~Element_14085FB10();   // 0x00000001408554B0
};

extern Element_14085FB10 g_0000000141E50510;   // 0x0000000141E50510

// 0x00000001415BC7F0
void sub_00000001415BC7F0()
{
    g_0000000141E50510.~Element_14085FB10();
}
