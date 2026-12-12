typedef void (*Fn)(void*, unsigned char, unsigned int);
extern Fn g_00000001419F2A50[];   // 0x00000001419F2A50

// 0x00000001403D7310
void sub_00000001403D7310(void* p, unsigned char i, unsigned char b)
{
    Fn fn = g_00000001419F2A50[i];
    if (fn)
        fn(p, i, b);
}
