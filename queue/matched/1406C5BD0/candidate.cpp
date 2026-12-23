struct Iface_1406C5BD0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };

struct TipWidget_140673810;
void sub_000000014066D640(TipWidget_140673810* pPanel);   // 0x000000014066D640

// 0x00000001406C5BD0
void sub_00000001406C5BD0(char* p)
{
    reinterpret_cast<Iface_1406C5BD0*>(p + 0xa88)->v3();
    sub_000000014066D640((TipWidget_140673810*)p);
}
