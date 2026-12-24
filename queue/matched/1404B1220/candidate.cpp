struct Object_1404B1220;
struct Interface_141C1C470;

struct Interface_141C1C470_VTable
{
    void* unk0x000[0xE8 / 8];
    void (*Slot0E8)(Interface_141C1C470* pThis, void* pOut, void* pKey, Object_1404B1220** ppResult);                     // 0xE8
    void* unk0x0F0[(0x100 - 0xF0) / 8];
    void (*Slot100)(Interface_141C1C470* pThis, Object_1404B1220* pObject, void* a3, void* a4, int a5, void* pValue);    // 0x100
};

struct Interface_141C1C470
{
    Interface_141C1C470_VTable* vtbl;       // 0x00
};

struct D2GlobalStateStrc;

extern Interface_141C1C470* g_0000000141C1C470;     // 0x0000000141C1C470
extern char g_0000000141D26D40[];                   // 0x0000000141D26D40
D2GlobalStateStrc* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs the return value is used here (state + 0x278 is the lookup key); many units declare it with a struct return

// 0x00000001404B1220
Object_1404B1220* sub_00000001404B1220(void* pValue, bool bFromState)
{
    void* pFound;
    Object_1404B1220* pResult = nullptr;
    void* pKey = bFromState ? (void*)((char*)sub_00000001407EA880() + 0x260) : (void*)g_0000000141D26D40;
    g_0000000141C1C470->vtbl->Slot0E8(g_0000000141C1C470, &pFound, pKey, &pResult);
    g_0000000141C1C470->vtbl->Slot100(g_0000000141C1C470, pResult, nullptr, nullptr, 1, &pValue);
    return pResult;
}
