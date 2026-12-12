struct Member_140A16AC0 { char c; };
struct Obj_140A16AC0 { char pad[0x278]; void* pCurrent; char pad2[0x18]; Member_140A16AC0 tMember; void Clear(); };
void sub_0000000140A196B0(Member_140A16AC0* p); // 0x0000000140A196B0

// 0x0000000140A16AC0
void Obj_140A16AC0::Clear()
{
    sub_0000000140A196B0(&tMember);
    pCurrent = nullptr;
}
