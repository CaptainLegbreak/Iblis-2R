struct Object_140747530
{
	virtual ~Object_140747530();
};

extern void* PlayerReport_default_instance_;   // 0x0000000141DDCE48
extern void* PlayerReport_reflection_;   // 0x0000000141EF84D0

// 0x0000000140747530
void sub_0000000140747530()
{
	delete static_cast<Object_140747530*>(PlayerReport_default_instance_);
	delete static_cast<Object_140747530*>(PlayerReport_reflection_);
}
