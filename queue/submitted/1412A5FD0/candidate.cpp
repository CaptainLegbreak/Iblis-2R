bool sub_0000000140AAB600(void* p); // 0x0000000140AAB600

struct Obj_1412A5FD0 { void* vtbl; char m8[8]; };

// 0x00000001412A5FD0
bool sub_00000001412A5FD0(Obj_1412A5FD0* p)
{
    return sub_0000000140AAB600(p->m8) != 0;
}
