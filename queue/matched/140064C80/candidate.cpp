class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Obj { char pad[0x10]; void* p; };

// 0x0000000140064C80
void sub_0000000140064C80(Obj* o)
{
    if (o->p)
        ((Heap*)((char*)&g_0000000141A87F18))->free(o->p);
}
