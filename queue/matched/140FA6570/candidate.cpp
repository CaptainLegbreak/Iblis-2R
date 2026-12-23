struct Transform_14104E780 { 
    bool SetAngles();   // 0x000000014104E780
char c; };
struct Obj_140FA6570 { char pad[0x140]; Transform_14104E780 tMember; char pad141[0x216 - 0x141]; bool bBusy; bool Update(); };

// 0x0000000140FA6570
bool Obj_140FA6570::Update()
{
    bBusy = true;
    (&tMember)->SetAngles();
    bBusy = false;
    return true;
}
