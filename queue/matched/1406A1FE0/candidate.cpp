// Constructs the global type descriptor in place: the base constructor, then the derived vtable.
void* EnumType_000000014014D5A0(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001406655A0

struct Object_1406657F0;
extern Object_1406657F0 g_0000000142060320;   // 0x0000000142060320
extern const char g_0000000141744280[];   // 0x0000000141744280

// 0x00000001406A1FE0
void* sub_00000001406A1FE0()
{
	EnumType_000000014014D5A0(&g_0000000142060320, "ItemQualityType", nullptr, nullptr);
	*reinterpret_cast<const void**>(&g_0000000142060320) = g_0000000141744280;
	return &g_0000000142060320;
}
