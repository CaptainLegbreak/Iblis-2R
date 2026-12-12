struct Obj { char pad[0x459]; bool b459; char pad2[0x580 - 0x45A]; void* p580; void* p588; char pad3[0x18]; char sub5a8[8]; };
void sub_0000000140663BF0(void* a, void* b, void* c);   // 0x0000000140663BF0

// 0x00000001401F2E80
void sub_00000001401F2E80(Obj* o)
{
    o->b459 = false;
    if (o->p588)
        sub_0000000140663BF0(o->sub5a8, o->p580, 0);
}
