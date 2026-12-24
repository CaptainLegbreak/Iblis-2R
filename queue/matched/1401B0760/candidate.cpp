struct Obj { char pad[0x459]; bool b459; char pad2[0x580 - 0x45A]; void* p580; void* p588; char pad3[0x18]; char sub5a8[8]; };
void sub_00000001405F42B0(void* a, void* b, void* c);   // 0x00000001405F42B0

// 0x00000001401B0760
void sub_00000001401B0760(Obj* o)
{
    o->b459 = false;
    if (o->p588)
        sub_00000001405F42B0(o->sub5a8, o->p580, 0);
}
