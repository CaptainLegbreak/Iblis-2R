bool sub_0000000140A317B0(void* p); // 0x0000000140A317B0

struct Obj_141221480 { void* vtbl; char m8[8]; };

// 0x0000000141221480
bool sub_0000000141221480(Obj_141221480* p)
{
    return sub_0000000140A317B0(p->m8) != 0;
}
