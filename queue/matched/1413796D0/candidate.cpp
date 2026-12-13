class Iface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void Call(void* a, void* b, void* c);
};
struct Owner { char pad[0x210]; Iface iface; };
struct Obj { void* p0; Owner* owner; void* p10; void* p18; };

// 0x00000001413796D0
int sub_00000001413796D0(Obj* o, void* a, void* b)
{
    o->owner->iface.Call(o->p18, a, b);
    return 0;
}
