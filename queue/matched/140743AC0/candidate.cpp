struct Object_140743AC0
{
	virtual ~Object_140743AC0();
};

extern void* MouseClick_default_instance_;   // 0x0000000141DDCE30
extern void* MouseClick_reflection_;   // 0x0000000141EF84A0

// 0x0000000140743AC0
void sub_0000000140743AC0()
{
	delete static_cast<Object_140743AC0*>(MouseClick_default_instance_);
	delete static_cast<Object_140743AC0*>(MouseClick_reflection_);
}
