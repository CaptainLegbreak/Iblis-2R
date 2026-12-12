struct Object_140743AC0
{
	virtual ~Object_140743AC0();
};

extern void* g_0000000141DDCE30;   // 0x0000000141DDCE30
extern void* g_0000000141EF84A0;   // 0x0000000141EF84A0

// 0x0000000140743AC0
void sub_0000000140743AC0()
{
	delete static_cast<Object_140743AC0*>(g_0000000141DDCE30);
	delete static_cast<Object_140743AC0*>(g_0000000141EF84A0);
}
