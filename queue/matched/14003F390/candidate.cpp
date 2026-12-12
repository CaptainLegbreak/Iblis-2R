float sub_00000001407E3050();   // 0x00000001407E3050
// iblis: differs this caller stores the xmm0 result to a float global right after the call, so it returns float

extern float g_0000000142068548;   // 0x0000000142068548

// 0x000000014003F390
void sub_000000014003F390()
{
    g_0000000142068548 = sub_00000001407E3050();
}
