struct Object_140748910
{
	virtual ~Object_140748910();
};

extern void* g_0000000141DDCE50;   // 0x0000000141DDCE50
extern void* UserData_reflection_;   // 0x0000000141EF84E8

// 0x0000000140748910
void sub_0000000140748910()
{
	delete static_cast<Object_140748910*>(g_0000000141DDCE50);
	delete static_cast<Object_140748910*>(UserData_reflection_);
}
