class Iface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual bool IsReady();
};
struct Mgr { char pad[0x508780]; Iface iface; };
struct Obj { void* p0; int n8; };
Mgr* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140BBE6E0
void sub_0000000140BBE6E0(Obj* o)
{
    o->n8 = !sub_0000000140B8B7B0()->iface.IsReady();
}
