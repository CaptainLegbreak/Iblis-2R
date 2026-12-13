struct Object_14051F5D0;
struct Interface_141D0B640;

struct Interface_141D0B640_VTable
{
    void* unk0x000[0xE8 / 8];
    void (*Slot0E8)(Interface_141D0B640* pThis, void* pOut, void* pKey, Object_14051F5D0** ppResult);                     // 0xE8
    void* unk0x0F0[(0x128 - 0xF0) / 8];
    void (*Slot128)(Interface_141D0B640* pThis, Object_14051F5D0* pObject, void* a3, void* a4, int a5, void* pValue);    // 0x128
};

struct Interface_141D0B640
{
    Interface_141D0B640_VTable* vtbl;       // 0x00
};

extern Interface_141D0B640* g_0000000141D0B640;     // 0x0000000141D0B640
extern char g_0000000141E16058[];                   // 0x0000000141E16058

// Calls slot 0xE8 of the interface at g_141D0B640 with key g_141E16058 to get an object, passes it with &pValue to slot 0x128, and returns it.
// 0x000000014051F5D0
Object_14051F5D0* sub_000000014051F5D0(void* pValue)
{
    void* pFound;
    Object_14051F5D0* pResult = nullptr;
    g_0000000141D0B640->vtbl->Slot0E8(g_0000000141D0B640, &pFound, g_0000000141E16058, &pResult);
    g_0000000141D0B640->vtbl->Slot128(g_0000000141D0B640, pResult, nullptr, nullptr, 1, &pValue);
    return pResult;
}
