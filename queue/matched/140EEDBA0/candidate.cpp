typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060

void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50

struct Object_140EEDBA0
{
	char pData[0x70];

	Object_140EEDBA0* Object_140EEE8A0();   // 0x0000000140EEE8A0
};

// Allocates through the installed hook, or the default allocator, then constructs.
inline void* Allocate_140EEDBA0(unsigned long long nSize, unsigned long long nAlignment)
{
	if (g_0000000141CF8060)
		return g_0000000141CF8060(nSize, nAlignment, 0);
	return sub_0000000140771E50(nSize, nAlignment, 0);
}

// 0x0000000140EEDBA0
Object_140EEDBA0* sub_0000000140EEDBA0()
{
	Object_140EEDBA0* pObject = static_cast<Object_140EEDBA0*>(Allocate_140EEDBA0(sizeof(Object_140EEDBA0), 8));
	if (pObject)
		return pObject->Object_140EEE8A0();
	return nullptr;
}
