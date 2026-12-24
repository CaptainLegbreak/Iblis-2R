struct Handle_140B446D0
{
    char pad0[0x10];
    int nId;          // 0x10
};

void sub_0000000140B3B830(void* pSystem, int nType, int nEvent, int nFlags, void* pData);   // 0x0000000140B3B830

struct HWND__;
extern HWND__* g_0000000141E37328;   // 0x0000000141E37328

// 0x0000000140B446D0
int sub_0000000140B446D0(Handle_140B446D0* pHandle, int nId)
{
    if (nId == pHandle->nId)
    {
        pHandle->nId = -1;
        sub_0000000140B3B830((void*)g_0000000141E37328, 3, 5, 0, nullptr);
    }
    return 0;
}
