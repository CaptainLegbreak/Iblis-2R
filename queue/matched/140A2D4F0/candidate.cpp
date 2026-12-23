class Iface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void Set(void* p, int n);
};
struct Arg { void* p0; void* p8; };
struct Obj { char pad[0x10]; Iface* target; char pad2[0x18]; bool b30; char pad3[7]; void* p38; };
struct Handle_0000000140A1EB40;
long sub_0000000140A1EB40(Handle_0000000140A1EB40* pThis);   // 0x0000000140A1EB40

// 0x0000000140A2D4F0
void sub_0000000140A2D4F0(Obj* o, const Arg* a)
{
    o->target->Set(a->p8, 0);
    o->b30 = true;
    sub_0000000140A1EB40((Handle_0000000140A1EB40*)o->p38);
}
