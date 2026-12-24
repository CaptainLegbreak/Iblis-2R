bool sub_00000001414BF4FC(void* p); // 0x00000001414BF4FC

struct Obj_1414B9FD0 { void* vtbl; char m8[8]; };

// 0x00000001414B9FD0
bool sub_00000001414B9FD0(Obj_1414B9FD0* p)
{
    return sub_00000001414BF4FC(p->m8) != 0;
}
