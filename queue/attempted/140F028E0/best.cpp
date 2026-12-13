typedef void (*sub_0000000140F028E0_Free)(void* p, void* pContext);
extern sub_0000000140F028E0_Free g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* p, void* pContext);   // 0x00000001407E3030

struct sub_0000000140F028E0_Object
{
    char pad0x00[0x70];
    void* pBuffer;                          // 0x70
};

// 0x0000000140F028E0
void sub_0000000140F028E0(sub_0000000140F028E0_Object* pThis)
{
    if (pThis->pBuffer != nullptr)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pThis->pBuffer, nullptr);
        else
            sub_00000001407E3030(pThis->pBuffer, nullptr);
        pThis->pBuffer = nullptr;
    }
}
