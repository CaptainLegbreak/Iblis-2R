// Handles a cursor press: while the UI (or, before it exists, a positive global timer) blocks input, queues a
// mode-2 request; otherwise takes the cursor position, optionally records a click effect at it, and hands the
// position to the renderer's device.
struct UI
{
    char pad000[0xB9];
    bool bBlocking;                         // 0x0B9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern bool g_0000000141EDE58B;   // 0x0000000141EDE58B

struct Gap_140256C20
{
    int* pFirst;
    int* pSecond;
    int* p10;
    int* p18;
};
struct IntArray_140250D70
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08

    int* InsertRange(int* pPosition, const int* pBegin, const int* pEnd);   // 0x00000001405287B0
};
struct Instance_1415BB0D0
{
    char pad0[0x25FB0];
    IntArray_140250D70 tRequests;           // 0x25FB0
};
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

struct CursorPos_1405EA420
{
    float fX;
    float fY;
};
CursorPos_1405EA420 sub_00000001405252F0();   // 0x00000001405252F0

struct Value16_1401F2220
{
    int aValues[4];
};
extern Value16_1401F2220 g_00000001419966E8;   // 0x00000001419966E8

struct __declspec(align(16)) Click_1405EA420
{
    long long nId;                          // 0x00
    unsigned int nX;                        // 0x08
    unsigned int nY;                        // 0x0C
};

#pragma pack(push, 4)
struct Item_1405EA960
{
    int nKind;                              // 0x00
    Click_1405EA420 tClick;                 // 0x04
    Value16_1401F2220 aColors[4];           // 0x14
    int nCount;                             // 0x54
    bool b58;                               // 0x58
    long long n5C;                          // 0x5C
    int n64;                                // 0x64
    Value16_1401F2220 t68;                  // 0x68
};
#pragma pack(pop)
void sub_00000001405EA960(void* pThis, const Item_1405EA960& tValue);   // 0x00000001405EA960

struct DeviceVtbl_1405EA420;
struct Device_1405EA420
{
    DeviceVtbl_1405EA420* pVtbl;
};
struct DeviceVtbl_1405EA420
{
    void* aSlots[88];
    void (*pfnClick)(Device_1405EA420* pDevice, Click_1405EA420* pClick);   // 0x2C0
};
struct DeviceHolder
{
    char prefix[0x20];
    Device_1405EA420 device;
};
struct Renderer
{
    void* prefix;
    DeviceHolder* holder;
};
Renderer* sub_0000000140520050();   // 0x0000000140520050

// 0x00000001405EA420
void sub_00000001405EA420()
{
    bool bBlocked;
    if (g_0000000141EF6910)
        bBlocked = g_0000000141EF6910->bBlocking;
    else
        bBlocked = g_0000000141EDE590 > 0.0f;
    if (bBlocked)
    {
        IntArray_140250D70& tRequests = sub_000000014085BA30()->tRequests;
        int nRequest = 2;
        tRequests.InsertRange(tRequests.pData + tRequests.nCount, &nRequest, &nRequest + 1);
        return;
    }
    CursorPos_1405EA420 tPos = sub_00000001405252F0();
    Click_1405EA420 tClick;
    tClick.nId = 0;
    tClick.nX = (unsigned int)tPos.fX;
    tClick.nY = (unsigned int)tPos.fY;
    if (g_0000000141EDE58B)
    {
        Item_1405EA960 tItem;
        tItem.nKind = 2;
        tItem.tClick = tClick;
        tItem.aColors[0] = g_00000001419966E8;
        tItem.aColors[1] = g_00000001419966E8;
        tItem.aColors[2] = g_00000001419966E8;
        tItem.aColors[3] = g_00000001419966E8;
        tItem.nCount = 3;
        tItem.b58 = false;
        tItem.n5C = 0;
        tItem.n64 = 0;
        tItem.t68 = {};
        sub_00000001405EA960(nullptr, tItem);
    }
    Device_1405EA420* pDevice = &sub_0000000140520050()->holder->device;
    pDevice->pVtbl->pfnClick(pDevice, &tClick);
}
