struct Iface_1406562F0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };

struct TipWidget_140603F60;
void sub_00000001405FDD00(TipWidget_140603F60* pPanel);   // 0x00000001405FDD00

// 0x00000001406562F0
void sub_00000001406562F0(char* p)
{
    reinterpret_cast<Iface_1406562F0*>(p + 0xa88)->v3();
    sub_00000001405FDD00((TipWidget_140603F60*)p);
}
