class Iface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void Release(int n);
};
extern Iface* g_0000000141EDB208;   // 0x0000000141EDB208

// 0x0000000140238260
void sub_0000000140238260()
{
    if (g_0000000141EDB208)
        g_0000000141EDB208->Release(1);
    g_0000000141EDB208 = 0;
}
