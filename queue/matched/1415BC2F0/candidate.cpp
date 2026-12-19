struct Object_140855A40;
// At exit: destroys the 9 elements (0xB0 bytes each) of the global array that ends at 0x0000000141E4F660, last first.
struct Object_00000001409A2FA0;
void sub_0000000140855A40(Object_140855A40* pThis);   // 0x0000000140855A40
extern char g_0000000141E4F660[];   // 0x0000000141E4F660

// 0x00000001415BC2F0
void sub_00000001415BC2F0()
{
    unsigned long long n = 9;
    char* pElement = g_0000000141E4F660;   // one past the last element
    do
    {
        pElement -= 0xB0;
        sub_0000000140855A40(reinterpret_cast<Object_140855A40*>((Object_00000001409A2FA0*)pElement));
    } while (--n);
}
