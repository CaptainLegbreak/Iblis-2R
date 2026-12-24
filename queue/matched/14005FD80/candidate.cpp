class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Obj { char pad[0x10]; void* p; };

// 0x000000014005FD80
void sub_000000014005FD80(Obj* o)
{
    if (o->p)
        ((Heap*)((char*)&g_0000000141998D18))->free(o->p);
}
