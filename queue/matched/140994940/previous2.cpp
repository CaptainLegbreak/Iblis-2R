
extern char g_0000000141D0C9E8[];   // 0x0000000141D0C9E8

struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis,int nId,void* pPayload);   // 0x0000000140A15F10

struct Object_140994940
{
    char unk0x00[0x40];
    void* p40;                          // 0x40
    void* p48;                          // 0x48
    void* p50;                          // 0x50
    void* p58;                          // 0x58
    void* p60;                          // 0x60
};

// 0x0000000140994940
void sub_0000000140994940(Object_140994940* pObject)
{
    sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0xB, pObject->p60);
    sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0x15, pObject->p40);
    sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0x15, pObject->p48);
    sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0x15, pObject->p50);
    sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0x15, pObject->p58);
}
