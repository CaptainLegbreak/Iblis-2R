// Constructs the global type descriptor in place: the base constructor, then the derived vtable.
void* EnumType_0000000140122310(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001405F5C60

struct Object_1405F5EB0;
extern Object_1405F5EB0 g_0000000141F73130;   // 0x0000000141F73130
extern const char g_0000000141657598[];   // 0x0000000141657598

// 0x00000001406327A0
void* sub_00000001406327A0()
{
	EnumType_0000000140122310(&g_0000000141F73130, "EITEMMODTYPE", nullptr, nullptr);
	*reinterpret_cast<const void**>(&g_0000000141F73130) = g_0000000141657598;
	return &g_0000000141F73130;
}
