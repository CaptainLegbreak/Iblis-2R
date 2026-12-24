typedef void (*Fn)(void*, unsigned char, unsigned int);
extern Fn g_0000000141574260[];   // 0x0000000141574260

// 0x00000001403DABF0
void sub_00000001403DABF0(void* p, unsigned char i, unsigned char b)
{
    Fn fn = g_0000000141574260[i];
    if (fn)
        fn(p, i, b);
}
