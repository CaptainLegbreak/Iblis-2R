class C {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual bool Ready();
};
struct Obj { C c; char pad[0x360]; int n; };

// 0x00000001413646A0
int sub_00000001413646A0(Obj* o)
{
    int r = 30;
    if (!o->c.Ready())
        return r;
    return o->n;
}
