struct Object_140D7AF40
{
	virtual ~Object_140D7AF40();
};

extern void* g_0000000141DEB8F8;   // 0x0000000141DEB8F8
extern void* g_0000000141F64DE8;   // 0x0000000141F64DE8

// 0x0000000140D7AF40
void sub_0000000140D7AF40()
{
	delete static_cast<Object_140D7AF40*>(g_0000000141DEB8F8);
	delete static_cast<Object_140D7AF40*>(g_0000000141F64DE8);
}
