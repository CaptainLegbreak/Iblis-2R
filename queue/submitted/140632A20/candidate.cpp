// An enum type's static descriptor: construct it with its name, then set its vtable.
struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};
void EnumType_0000000140122310(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001405F5C60
extern Object_1405F5EB0 g_0000000141F719C8;   // 0x0000000141F719C8
extern const void* const g_00000001416574F0[];   // 0x00000001416574F0

// 0x0000000140632A20
Object_1405F5EB0* sub_0000000140632A20()
{
    EnumType_0000000140122310(&g_0000000141F719C8, "LootFilterRuleType", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(&g_0000000141F719C8) = g_00000001416574F0;
    return &g_0000000141F719C8;
}
