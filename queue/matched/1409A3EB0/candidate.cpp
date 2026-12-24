struct Member_1409A3EB0 { char c; };
struct Obj_1409A3EB0 { char pad[0x278]; void* pCurrent; char pad2[0x18]; Member_1409A3EB0 tMember; void Clear(); };
void sub_00000001409A6AA0(Member_1409A3EB0* p); // 0x00000001409A6AA0

// 0x00000001409A3EB0
void Obj_1409A3EB0::Clear()
{
    sub_00000001409A6AA0(&tMember);
    pCurrent = nullptr;
}
