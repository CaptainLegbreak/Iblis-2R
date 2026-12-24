// Handles a cursor press: while the UI (or, before it exists, a positive global timer) blocks input, queues a
// mode-2 request; otherwise takes the cursor position, optionally records a click effect at it, and hands the
// position to the renderer's device.
struct UI
{
    char pad000[0xB9];
    bool bBlocking;                         // 0x0B9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern bool g_0000000141DEF323;   // 0x0000000141DEF323

struct Gap_140210350
{
    int* pFirst;
    int* pSecond;
    int* p10;
    int* p18;
};
struct IntArray_14020B9D0
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08

    int* InsertRange(int* pPosition, const int* pBegin, const int* pEnd);   // 0x00000001404B9ED0
};
struct Instance_14152C930
{
    char pad0[0x25FB0];
    IntArray_14020B9D0 tRequests;           // 0x25FB0
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct CursorPos_14057B880
{
    float fX;
    float fY;
};
CursorPos_14057B880 sub_00000001404B6A20();   // 0x00000001404B6A20

struct Value16_1401AFB00
{
    int aValues[4];
};
extern Value16_1401AFB00 g_00000001418A7488;   // 0x00000001418A7488

struct __declspec(align(16)) Click_14057B880
{
    long long nId;                          // 0x00
    unsigned int nX;                        // 0x08
    unsigned int nY;                        // 0x0C
};

#pragma pack(push, 4)
struct Item_14057BDC0
{
    int nKind;                              // 0x00
    Click_14057B880 tClick;                 // 0x04
    Value16_1401AFB00 aColors[4];           // 0x14
    int nCount;                             // 0x54
    bool b58;                               // 0x58
    long long n5C;                          // 0x5C
    int n64;                                // 0x64
    Value16_1401AFB00 t68;                  // 0x68
};
#pragma pack(pop)
void sub_000000014057BDC0(void* pThis, const Item_14057BDC0& tValue);   // 0x000000014057BDC0

struct DeviceVtbl_14057B880;
struct Device_14057B880
{
    DeviceVtbl_14057B880* pVtbl;
};
struct DeviceVtbl_14057B880
{
    void* aSlots[88];
    void (*pfnClick)(Device_14057B880* pDevice, Click_14057B880* pClick);   // 0x2C0
};
struct DeviceHolder
{
    char prefix[0x20];
    Device_14057B880 device;
};
struct Renderer
{
    void* prefix;
    DeviceHolder* holder;
};
Renderer* sub_00000001404B1D20();   // 0x00000001404B1D20

// 0x000000014057B880
void sub_000000014057B880()
{
    bool bBlocked;
    if (g_0000000141E076A8)
        bBlocked = g_0000000141E076A8->bBlocking;
    else
        bBlocked = g_0000000141DEF328 > 0.0f;
    if (bBlocked)
    {
        IntArray_14020B9D0& tRequests = sub_00000001407EA880()->tRequests;
        int nRequest = 2;
        tRequests.InsertRange(tRequests.pData + tRequests.nCount, &nRequest, &nRequest + 1);
        return;
    }
    CursorPos_14057B880 tPos = sub_00000001404B6A20();
    Click_14057B880 tClick;
    tClick.nId = 0;
    tClick.nX = (unsigned int)tPos.fX;
    tClick.nY = (unsigned int)tPos.fY;
    if (g_0000000141DEF323)
    {
        Item_14057BDC0 tItem;
        tItem.nKind = 2;
        tItem.tClick = tClick;
        tItem.aColors[0] = g_00000001418A7488;
        tItem.aColors[1] = g_00000001418A7488;
        tItem.aColors[2] = g_00000001418A7488;
        tItem.aColors[3] = g_00000001418A7488;
        tItem.nCount = 3;
        tItem.b58 = false;
        tItem.n5C = 0;
        tItem.n64 = 0;
        tItem.t68 = {};
        sub_000000014057BDC0(nullptr, tItem);
    }
    Device_14057B880* pDevice = &sub_00000001404B1D20()->holder->device;
    pDevice->pVtbl->pfnClick(pDevice, &tClick);
}
