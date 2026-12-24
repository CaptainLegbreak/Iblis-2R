// Ported by tools/clone_port.py from the verified 0x0000000141361410 (sub_0000000141361410): the same code once relocations are masked.
struct IProvider
{
    virtual ~IProvider();
};

extern IProvider* g_0000000141D217C0;          // 0x0000000141D217C0

// 0x000000014138BA30
void sub_000000014138BA30()
{
    delete g_0000000141D217C0;
}
