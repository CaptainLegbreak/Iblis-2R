struct Object_14073D3C0
{
	virtual ~Object_14073D3C0();
};

extern void* g_0000000141DDCE08;   // 0x0000000141DDCE08
extern void* CharacterDetails_reflection_;   // 0x0000000141EF8428

// 0x000000014073D3C0
void sub_000000014073D3C0()
{
	delete static_cast<Object_14073D3C0*>(g_0000000141DDCE08);
	delete static_cast<Object_14073D3C0*>(CharacterDetails_reflection_);
}
