struct Handle_140BBE9E0
{
    char pad0[0x10];
    int nId;          // 0x10
};

void sub_0000000140BB57A0(void* pSystem, int nType, int nEvent, int nFlags, void* pData);   // 0x0000000140BB57A0

struct HWND__;
extern HWND__* g_0000000141F26598;   // 0x0000000141F26598

// 0x0000000140BBE9E0
int sub_0000000140BBE9E0(Handle_140BBE9E0* pHandle, int nId)
{
    if (nId == pHandle->nId)
    {
        pHandle->nId = -1;
        sub_0000000140BB57A0((void*)g_0000000141F26598, 3, 5, 0, nullptr);
    }
    return 0;
}
