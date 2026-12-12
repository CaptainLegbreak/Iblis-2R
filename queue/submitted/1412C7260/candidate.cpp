class C {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual bool Test();
};
struct Obj { C c; char pad[0x138]; int n; };

// 0x00000001412C7260
void sub_00000001412C7260(Obj* o)
{
    if (!o->c.Test())
        o->n = 0;
}
