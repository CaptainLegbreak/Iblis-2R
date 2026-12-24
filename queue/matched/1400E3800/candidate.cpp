#pragma pack(push, 1)
struct S17 { void* a; void* b; unsigned char c; };
#pragma pack(pop)
void sub_0000000140160910(S17* s);   // 0x0000000140160910

// 0x00000001400E3800
void sub_00000001400E3800(const S17* s)
{
    S17 t = *s;
    sub_0000000140160910(&t);
}
