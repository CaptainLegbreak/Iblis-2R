class UI {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Submit(void* p);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Obj { char pad[0x558]; void* p558; void* p560; };

// 0x00000001405FDB20
void sub_00000001405FDB20(Obj* o)
{
    if (o->p558 && o->p560 && g_0000000141E076A8)
        g_0000000141E076A8->Submit(&o->p558);
}
