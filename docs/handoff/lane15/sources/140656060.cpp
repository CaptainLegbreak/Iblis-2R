// iblis: std:c++17
void sub_00000001401619A0();   // 0x00000001401619A0
struct Element_140079D20
{
    ~Element_140079D20();   // 0x0000000140161DA0
    char pad[0x1C8];
};
struct Member_140079D20
{
    ~Member_140079D20();   // 0x0000000140085E30
    __declspec(align(16)) char pad[0x10];
};
struct Object_140079D20
{
    Object_140079D20() { sub_00000001401619A0(); }
    Element_140079D20 aElements[8];         // 0x000
    char _unk0xE40[0x10];                   // 0xE40
    Member_140079D20 tMember;               // 0xE50
};

void sub_0000000140089CE0(int nId, bool (*pfnCallback)());   // 0x0000000140089CE0

// One registration: an id and its handler.
struct Handler_140656060
{
    int nId;
    bool (*pfnCallback)();
};

extern const char g_00000001416590B0[];   // 0x00000001416590B0
extern char g_0000000141991970[];   // 0x0000000141991970

// Registers the first table's 22 handlers, makes sure the shared object exists, then registers the second table's 9.
// 0x0000000140656060
void sub_0000000140656060()
{
    const Handler_140656060* pHandler = (const Handler_140656060*)g_00000001416590B0;
    for (int i = 0; i < 0x16; ++i, ++pHandler)
        sub_0000000140089CE0(pHandler->nId, pHandler->pfnCallback);

    static Object_140079D20 s_tObject;

    pHandler = (const Handler_140656060*)g_0000000141991970;
    for (int i = 0; i < 9; ++i, ++pHandler)
        sub_0000000140089CE0(pHandler->nId, pHandler->pfnCallback);
}
