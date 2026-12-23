struct Iface_1406D09D0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4();
};
struct Storage_1406D09D0 { void* vtbl; };
extern Storage_1406D09D0 g_0000000141A87F18;   // 0x0000000141A87F18
// iblis: differs legacy source spelling; ABI-identical to the verified type

// 0x00000001406D09D0
void sub_00000001406D09D0()
{
    reinterpret_cast<Iface_1406D09D0*>(&g_0000000141A87F18)->v4();
}
