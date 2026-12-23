typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);

extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268

void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70

struct Object_140F71ED0
{
	char pData[0x70];

	Object_140F71ED0* Object_140F72BD0();   // 0x0000000140F72BD0
};

// Allocates through the installed hook, or the default allocator, then constructs.
inline void* Allocate_140F71ED0(unsigned long long nSize, unsigned long long nAlignment)
{
	if (g_0000000141DE7268)
		return g_0000000141DE7268(nSize, nAlignment, 0);
	return sub_00000001407E2F70(nSize, nAlignment, 0);
}

// 0x0000000140F71ED0
Object_140F71ED0* sub_0000000140F71ED0()
{
	Object_140F71ED0* pObject = static_cast<Object_140F71ED0*>(Allocate_140F71ED0(sizeof(Object_140F71ED0), 8));
	if (pObject)
		return pObject->Object_140F72BD0();
	return nullptr;
}
