typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060

void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50

struct Object_140EEEC90
{
	char pData[0x68];

	Object_140EEEC90* Object_140EEEF60();   // 0x0000000140EEEF60
};

// Allocates through the installed hook, or the default allocator, then constructs.
inline void* Allocate_140EEEC90(unsigned long long nSize, unsigned long long nAlignment)
{
	if (g_0000000141CF8060)
		return g_0000000141CF8060(nSize, nAlignment, 0);
	return sub_0000000140771E50(nSize, nAlignment, 0);
}

// 0x0000000140EEEC90
Object_140EEEC90* sub_0000000140EEEC90()
{
	Object_140EEEC90* pObject = static_cast<Object_140EEEC90*>(Allocate_140EEEC90(sizeof(Object_140EEEC90), 8));
	if (pObject)
		return pObject->Object_140EEEF60();
	return nullptr;
}
