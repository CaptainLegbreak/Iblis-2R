struct Id_1407BC3A0 { int n; };
struct Pair_1407BC3A0 { Id_1407BC3A0 tId; void* pData; };
struct Obj_1407BC3A0 { void* p0; Pair_1407BC3A0 tPair; };
void sub_00000001407BB1A0(Id_1407BC3A0 tId, void* pData); // 0x00000001407BB1A0

// 0x00000001407BC3A0
bool sub_00000001407BC3A0(Obj_1407BC3A0* pObj)
{
    Pair_1407BC3A0 tPair = pObj->tPair;
    sub_00000001407BB1A0(tPair.tId, tPair.pData);
    return true;
}
