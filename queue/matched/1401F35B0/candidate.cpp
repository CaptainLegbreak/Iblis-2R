class Iface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void Release(int n);
};
extern Iface* g_0000000141DEBFA0;   // 0x0000000141DEBFA0

// 0x00000001401F35B0
void sub_00000001401F35B0()
{
    if (g_0000000141DEBFA0)
        g_0000000141DEBFA0->Release(1);
    g_0000000141DEBFA0 = 0;
}
