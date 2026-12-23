// Constructs the global type descriptor in place: the base constructor, then the derived vtable.
void* EnumType_000000014014D5A0(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001406655A0

struct Object_1406657F0;
extern Object_1406657F0 g_0000000142061730;   // 0x0000000142061730
extern const char g_00000001417441A0[];   // 0x00000001417441A0

// 0x00000001406A2260
void* sub_00000001406A2260()
{
	EnumType_000000014014D5A0(&g_0000000142061730, "EITEMMODTYPE", nullptr, nullptr);
	*reinterpret_cast<const void**>(&g_0000000142061730) = g_00000001417441A0;
	return &g_0000000142061730;
}
