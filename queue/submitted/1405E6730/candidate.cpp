// iblis: std:c++17
void sub_0000000140135760();   // 0x0000000140135760
struct Element_14006EFD0
{
    ~Element_14006EFD0();   // 0x0000000140135B60
    char pad[0x1C8];
};
struct Member_14006EFD0
{
    ~Member_14006EFD0();   // 0x0000000140077120
    __declspec(align(16)) char pad[0x10];
};
struct Object_14006EFD0
{
    Object_14006EFD0() { sub_0000000140135760(); }
    Element_14006EFD0 aElements[8];         // 0x000
    char _unk0xE40[0x10];                   // 0xE40
    Member_14006EFD0 tMember;               // 0xE50
};

void sub_000000014007AB40(int nId, bool (*pfnCallback)());   // 0x000000014007AB40

// One registration: an id and its handler.
struct Handler_1405E6730
{
    int nId;
    bool (*pfnCallback)();
};

extern const char g_0000000141577310[];   // 0x0000000141577310
extern char g_00000001418A2990[];   // 0x00000001418A2990

// Registers the first table's 22 handlers, makes sure the shared object exists, then registers the second table's 9.
// 0x00000001405E6730
void sub_00000001405E6730()
{
    const Handler_1405E6730* pHandler = (const Handler_1405E6730*)g_0000000141577310;
    for (int i = 0; i < 0x16; ++i, ++pHandler)
        sub_000000014007AB40(pHandler->nId, pHandler->pfnCallback);

    static Object_14006EFD0 s_tObject;

    pHandler = (const Handler_1405E6730*)g_00000001418A2990;
    for (int i = 0; i < 9; ++i, ++pHandler)
        sub_000000014007AB40(pHandler->nId, pHandler->pfnCallback);
}
