// Constructs the global type descriptor in place: the base constructor, then the derived vtable.
void* EnumType_0000000140122310(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001405F5C60

struct Object_1405F5EB0;
extern Object_1405F5EB0 g_0000000141F71B50;   // 0x0000000141F71B50
extern const char g_00000001416576B0[];   // 0x00000001416576B0

// 0x0000000140632520
void* sub_0000000140632520()
{
	EnumType_0000000140122310(&g_0000000141F71B50, "ItemQualityType", nullptr, nullptr);
	*reinterpret_cast<const void**>(&g_0000000141F71B50) = g_00000001416576B0;
	return &g_0000000141F71B50;
}
