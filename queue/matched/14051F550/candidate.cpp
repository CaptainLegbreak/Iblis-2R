struct Object_14051F550;
struct Interface_141D0B640;

struct Interface_141D0B640_VTable
{
    void* unk0x000[0xE8 / 8];
    void (*Slot0E8)(Interface_141D0B640* pThis, void* pOut, void* pKey, Object_14051F550** ppResult);                     // 0xE8
    void* unk0x0F0[(0x100 - 0xF0) / 8];
    void (*Slot100)(Interface_141D0B640* pThis, Object_14051F550* pObject, void* a3, void* a4, int a5, void* pValue);    // 0x100
};

struct Interface_141D0B640
{
    Interface_141D0B640_VTable* vtbl;       // 0x00
};

struct D2GlobalStateStrc;

extern Interface_141D0B640* g_0000000141D0B640;     // 0x0000000141D0B640
extern char g_0000000141E15FC0[];                   // 0x0000000141E15FC0
D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the return value is used here (state + 0x278 is the lookup key); many units declare it with a struct return

// 0x000000014051F550
Object_14051F550* sub_000000014051F550(void* pValue, bool bFromState)
{
    void* pFound;
    Object_14051F550* pResult = nullptr;
    void* pKey = bFromState ? (void*)((char*)sub_000000014085BA30() + 0x278) : (void*)g_0000000141E15FC0;
    g_0000000141D0B640->vtbl->Slot0E8(g_0000000141D0B640, &pFound, pKey, &pResult);
    g_0000000141D0B640->vtbl->Slot100(g_0000000141D0B640, pResult, nullptr, nullptr, 1, &pValue);
    return pResult;
}
