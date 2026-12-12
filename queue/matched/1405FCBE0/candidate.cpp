struct Size_1405FCBE0 { int nA; int nB; };
struct Obj_1405FCBE0 { char pad[0xF080]; int nB; int nA; };
Obj_1405FCBE0* sub_000000014085BA30(void* p); // 0x000000014085BA30
// iblis: differs the other unit's declaration is an autogen stub with no parameters; this caller passes its first argument through

// 0x00000001405FCBE0
void sub_00000001405FCBE0(void* p, const Size_1405FCBE0* pSize)
{
    Obj_1405FCBE0* pObj = sub_000000014085BA30(p);
    int nA = pSize->nA;
    int nB = pSize->nB;
    pObj->nA = nA;
    pObj->nB = nB;
}
