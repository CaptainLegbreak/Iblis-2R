struct Size_14058DDA0 { int nA; int nB; };
struct Obj_14058DDA0 { char pad[0xF080]; int nB; int nA; };
Obj_14058DDA0* sub_00000001407EA880(void* p); // 0x00000001407EA880
// iblis: differs the other unit's declaration is an autogen stub with no parameters; this caller passes its first argument through

// 0x000000014058DDA0
void sub_000000014058DDA0(void* p, const Size_14058DDA0* pSize)
{
    Obj_14058DDA0* pObj = sub_00000001407EA880(p);
    int nA = pSize->nA;
    int nB = pSize->nB;
    pObj->nA = nA;
    pObj->nB = nB;
}
