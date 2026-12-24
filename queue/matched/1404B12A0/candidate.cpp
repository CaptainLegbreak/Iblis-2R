struct Object_1404B12A0;
struct Interface_141C1C470;

struct Interface_141C1C470_VTable
{
    void* unk0x000[0xE8 / 8];
    void (*Slot0E8)(Interface_141C1C470* pThis, void* pOut, void* pKey, Object_1404B12A0** ppResult);                     // 0xE8
    void* unk0x0F0[(0x128 - 0xF0) / 8];
    void (*Slot128)(Interface_141C1C470* pThis, Object_1404B12A0* pObject, void* a3, void* a4, int a5, void* pValue);    // 0x128
};

struct Interface_141C1C470
{
    Interface_141C1C470_VTable* vtbl;       // 0x00
};

extern Interface_141C1C470* g_0000000141C1C470;     // 0x0000000141C1C470
extern char g_0000000141D26DD8[];                   // 0x0000000141D26DD8

// Calls slot 0xE8 of the interface at g_141C1C470 with key g_141D26DD8 to get an object, passes it with &pValue to slot 0x128, and returns it.
// 0x00000001404B12A0
Object_1404B12A0* sub_00000001404B12A0(void* pValue)
{
    void* pFound;
    Object_1404B12A0* pResult = nullptr;
    g_0000000141C1C470->vtbl->Slot0E8(g_0000000141C1C470, &pFound, g_0000000141D26DD8, &pResult);
    g_0000000141C1C470->vtbl->Slot128(g_0000000141C1C470, pResult, nullptr, nullptr, 1, &pValue);
    return pResult;
}
