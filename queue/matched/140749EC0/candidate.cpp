struct Object_140749EC0
{
	virtual ~Object_140749EC0();
};

extern void* g_0000000141DDCE58;   // 0x0000000141DDCE58
extern void* g_0000000141EF8508;   // 0x0000000141EF8508

// 0x0000000140749EC0
void sub_0000000140749EC0()
{
	delete static_cast<Object_140749EC0*>(g_0000000141DDCE58);
	delete static_cast<Object_140749EC0*>(g_0000000141EF8508);
}
