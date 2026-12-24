struct Object_1407E4890;
// At exit: destroys the 9 elements (0xB0 bytes each) of the global array that ends at 0x0000000141D603B0, last first.
struct Object_0000000140930360;
void sub_00000001407E4890(Object_1407E4890* pThis);   // 0x00000001407E4890
extern char g_0000000141D603B0[];   // 0x0000000141D603B0

// 0x000000014152DB50
void sub_000000014152DB50()
{
    unsigned long long n = 9;
    char* pElement = g_0000000141D603B0;   // one past the last element
    do
    {
        pElement -= 0xB0;
        sub_00000001407E4890(reinterpret_cast<Object_1407E4890*>((Object_0000000140930360*)pElement));
    } while (--n);
}
