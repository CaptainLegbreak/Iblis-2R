struct Member_140FA6570 { char c; };
struct Obj_140FA6570 { char pad[0x140]; Member_140FA6570 tMember; char pad141[0x216 - 0x141]; bool bBusy; bool Update(); };
void sub_000000014104E780(Member_140FA6570* p); // 0x000000014104E780

// 0x0000000140FA6570
bool Obj_140FA6570::Update()
{
    bBusy = true;
    sub_000000014104E780(&tMember);
    bBusy = false;
    return true;
}
