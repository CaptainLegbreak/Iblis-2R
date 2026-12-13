struct Obj_140B92CF0
{
    char pad[0x200]; void* p200;
    char pad2[0x270 - 0x208]; void* p270;
    char pad3[0x1180 - 0x278]; void* p1180; void* p1188;
};

// 0x0000000140B92CF0
void sub_0000000140B92CF0(Obj_140B92CF0* p)
{
    p->p1180 = p->p270;
    p->p1188 = p->p200;
}
