struct Object_140742950
{
	virtual ~Object_140742950();
};

extern void* g_0000000141DDCE28;   // 0x0000000141DDCE28
extern void* g_0000000141EF8480;   // 0x0000000141EF8480

// 0x0000000140742950
void sub_0000000140742950()
{
	delete static_cast<Object_140742950*>(g_0000000141DDCE28);
	delete static_cast<Object_140742950*>(g_0000000141EF8480);
}
