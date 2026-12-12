struct Object_140741620
{
	virtual ~Object_140741620();
};

extern void* g_0000000141DDCE20;   // 0x0000000141DDCE20
extern void* g_0000000141EF8470;   // 0x0000000141EF8470

// 0x0000000140741620
void sub_0000000140741620()
{
	delete static_cast<Object_140741620*>(g_0000000141DDCE20);
	delete static_cast<Object_140741620*>(g_0000000141EF8470);
}
