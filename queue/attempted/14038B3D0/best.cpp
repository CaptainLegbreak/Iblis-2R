extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

void sub_000000014038A590();   // 0x000000014038A590
void sub_000000014038A6A0();   // 0x000000014038A6A0
void sub_000000014038A250();   // 0x000000014038A250
void sub_0000000140389110();   // 0x0000000140389110
void sub_0000000140389A60();   // 0x0000000140389A60
void sub_000000014038AC50();   // 0x000000014038AC50
void sub_000000014038AF60();   // 0x000000014038AF60
void sub_000000014038B250();   // 0x000000014038B250
void sub_000000014038A880();   // 0x000000014038A880
void sub_00000001403893F0();   // 0x00000001403893F0
extern char g_00000001419F1B60[];   // 0x00000001419F1B60

typedef void (*Callback_14038B3D0)();

struct Block_14038B3D0
{
    char aData[0x120];
};

struct Handlers_14038B3D0
{
    Callback_14038B3D0 aSlots[14];
};

struct Object_14038B3D0
{
    char unk000[0x12];
    unsigned char b12;                      // 0x012
    char unk013;
    unsigned char b14;                      // 0x014
    unsigned char b15;                      // 0x015
    char unk016[2];
    int n18;                                // 0x018
    char unk01C[4];
    Block_14038B3D0 tBlock;                 // 0x020
    char unk140[0x270 - 0x140];
    Handlers_14038B3D0 tHandlers;           // 0x270
    Callback_14038B3D0 pfn2E0;              // 0x2E0
    void* p2E8;                             // 0x2E8
    int n2F0;                               // 0x2F0
    char unk2F4[4];
    Callback_14038B3D0 pfn2F8;              // 0x2F8
    Callback_14038B3D0 pfn300;              // 0x300
    Callback_14038B3D0 pfn308;              // 0x308
};

// 0x000000014038B3D0
void sub_000000014038B3D0(Object_14038B3D0* pThis)
{
    pThis->tHandlers = Handlers_14038B3D0();
    pThis->tHandlers.aSlots[10] = sub_000000014038A590;
    pThis->tHandlers.aSlots[3] = sub_000000014038A6A0;
    pThis->tHandlers.aSlots[0] = sub_000000014038A250;
    pThis->tHandlers.aSlots[2] = sub_0000000140389110;
    pThis->tHandlers.aSlots[11] = sub_0000000140389A60;
    pThis->tHandlers.aSlots[13] = sub_000000014038AC50;
    pThis->pfn2E0 = sub_000000014038AF60;
    pThis->p2E8 = g_00000001419F1B60;
    pThis->tBlock = Block_14038B3D0();
    pThis->b12 = 1;
    pThis->b14 = 0;
    pThis->n2F0 = 0x25;
    pThis->b15 = 5;
    pThis->pfn2F8 = sub_000000014038B250;
    pThis->pfn300 = sub_000000014038A880;
    pThis->pfn308 = sub_00000001403893F0;
    *(short*)((char*)pThis + 0xA0) = 0;
    *(long long*)((char*)pThis + 0xA4) = 0;
    pThis->n18 = 0x22;
}
