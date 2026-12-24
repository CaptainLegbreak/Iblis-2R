
struct Registry_1409A3300;
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818

struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis,int nId,void* pPayload);   // 0x00000001409A3300

struct Object_140921D70
{
    char unk0x00[0x40];
    void* p40;                          // 0x40
    void* p48;                          // 0x48
    void* p50;                          // 0x50
    void* p58;                          // 0x58
    void* p60;                          // 0x60
};

// 0x0000000140921D70
void sub_0000000140921D70(Object_140921D70* pObject)
{
    sub_00000001409A3300(&g_0000000141C1D818, 0xB, pObject->p60);
    sub_00000001409A3300(&g_0000000141C1D818, 0x15, pObject->p40);
    sub_00000001409A3300(&g_0000000141C1D818, 0x15, pObject->p48);
    sub_00000001409A3300(&g_0000000141C1D818, 0x15, pObject->p50);
    sub_00000001409A3300(&g_0000000141C1D818, 0x15, pObject->p58);
}
