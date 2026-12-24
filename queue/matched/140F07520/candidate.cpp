typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060

void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50

struct Object_140F07520
{
	char pData[0x60];

	Object_140F07520* Object_140F08080();   // 0x0000000140F08080
};

// Allocates through the installed hook, or the default allocator, then constructs.
inline void* Allocate_140F07520(unsigned long long nSize, unsigned long long nAlignment)
{
	if (g_0000000141CF8060)
		return g_0000000141CF8060(nSize, nAlignment, 0);
	return sub_0000000140771E50(nSize, nAlignment, 0);
}

// 0x0000000140F07520
Object_140F07520* sub_0000000140F07520()
{
	Object_140F07520* pObject = static_cast<Object_140F07520*>(Allocate_140F07520(sizeof(Object_140F07520), 8));
	if (pObject)
		return pObject->Object_140F08080();
	return nullptr;
}
