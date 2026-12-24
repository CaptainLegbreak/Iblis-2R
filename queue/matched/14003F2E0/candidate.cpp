float sub_0000000140771F30();   // 0x0000000140771F30
// iblis: differs this caller stores the xmm0 result to a float global right after the call, so it returns float

extern float g_0000000141F78F58;   // 0x0000000141F78F58

// 0x000000014003F2E0
void sub_000000014003F2E0()
{
    g_0000000141F78F58 = sub_0000000140771F30();
}
