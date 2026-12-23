typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);

extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268

void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70

struct Object_140F73420
{
	char pData[0x80];

	Object_140F73420* Object_140F73710();   // 0x0000000140F73710
};

// Allocates through the installed hook, or the default allocator, then constructs.
inline void* Allocate_140F73420(unsigned long long nSize, unsigned long long nAlignment)
{
	if (g_0000000141DE7268)
		return g_0000000141DE7268(nSize, nAlignment, 0);
	return sub_00000001407E2F70(nSize, nAlignment, 0);
}

// 0x0000000140F73420
Object_140F73420* sub_0000000140F73420()
{
	Object_140F73420* pObject = static_cast<Object_140F73420*>(Allocate_140F73420(sizeof(Object_140F73420), 8));
	if (pObject)
		return pObject->Object_140F73710();
	return nullptr;
}
