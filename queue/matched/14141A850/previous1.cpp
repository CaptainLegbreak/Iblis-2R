// Ported by tools/clone_port.py from the verified 0x00000001413F0250 (sub_00000001413F0250): the same code once relocations are masked.
struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E109D0;          // 0x0000000141E109D0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// 0x000000014141A850
void sub_000000014141A850()
{
    delete g_0000000141E109D0;
}
