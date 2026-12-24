struct Transform_140FCA4B0 { 
    bool SetAngles();   // 0x0000000140FCA4B0
char c; };
struct Obj_140F22240 { char pad[0x140]; Transform_140FCA4B0 tMember; char pad141[0x216 - 0x141]; bool bBusy; bool Update(); };

// 0x0000000140F22240
bool Obj_140F22240::Update()
{
    bBusy = true;
    (&tMember)->SetAngles();
    bBusy = false;
    return true;
}
