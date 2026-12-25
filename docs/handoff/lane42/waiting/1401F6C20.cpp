void sub_0000000140A9FD20(void* pHandle);   // 0x0000000140A9FD20
void sub_0000000140AFAF20(void* pObject);   // 0x0000000140AFAF20
struct Object_140AA1240;
void sub_0000000140AA1240(void* pContext, Object_140AA1240* pObject);   // 0x0000000140AA1240

extern void* g_0000000141DEBFA8;   // 0x0000000141DEBFA8
extern void* g_0000000141DEBFB0;   // 0x0000000141DEBFB0
extern void* g_0000000141DEBFB8;   // 0x0000000141DEBFB8
extern void* g_0000000141DEBFC0;   // 0x0000000141DEBFC0
extern void* g_0000000141DEBFC8;   // 0x0000000141DEBFC8
extern void* g_0000000141DEBFD0;   // 0x0000000141DEBFD0
extern void* g_0000000141DEBFD8;   // 0x0000000141DEBFD8
extern void* g_0000000141DEBFE0;   // 0x0000000141DEBFE0
extern void* g_0000000141CFBE88;   // 0x0000000141CFBE88
struct Storage_14075E9C0;
extern Storage_14075E9C0* g_0000000141D64398;   // 0x0000000141D64398

struct Text_1418FEF80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
extern Text_1418FEF80 g_00000001418FEF80;   // 0x00000001418FEF80

static __forceinline void Close(void*& pHandle)
{
    if (pHandle)
    {
        sub_0000000140A9FD20(pHandle);
        pHandle = nullptr;
    }
}

// Closes everything the client opened at its start and empties the text beside it.
// 0x00000001401F6C20
void sub_00000001401F6C20()
{
    Close(g_0000000141DEBFD8);
    Close(g_0000000141DEBFD0);
    Close(g_0000000141DEBFC8);
    Close(g_0000000141DEBFA8);
    Close(g_0000000141DEBFC0);
    Close(g_0000000141DEBFB8);
    Close(g_0000000141DEBFB0);
    Close(g_0000000141DEBFE0);
    sub_0000000140AFAF20(g_0000000141CFBE88);
    g_0000000141CFBE88 = nullptr;
    Object_140AA1240* pObject = (Object_140AA1240*)g_0000000141D64398;
    g_0000000141D64398 = nullptr;
    if (pObject)
        sub_0000000140AA1240(nullptr, pObject);
    g_00000001418FEF80.pData[0] = 0;
    g_00000001418FEF80.nSize = 0;
}
