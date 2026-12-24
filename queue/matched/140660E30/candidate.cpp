struct Iface_140660E30
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4();
};
struct Storage_140660E30 { void* vtbl; };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// 0x0000000140660E30
void sub_0000000140660E30()
{
    reinterpret_cast<Iface_140660E30*>((Storage_140660E30*)((char*)&g_0000000141998D18))->v4();
}
