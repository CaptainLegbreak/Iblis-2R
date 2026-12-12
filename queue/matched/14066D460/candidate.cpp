class Iface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Submit(void* p);
};
extern Iface* g_0000000141EF6910;   // 0x0000000141EF6910
struct Obj { char pad[0x558]; void* p558; void* p560; };

// 0x000000014066D460
void sub_000000014066D460(Obj* o)
{
    if (o->p558 && o->p560 && g_0000000141EF6910)
        g_0000000141EF6910->Submit(&o->p558);
}
