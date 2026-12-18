extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

struct sub_000000014107D0F0_Self
{
    void* pVTable;                                   // +0x00
    void* pHandle;                                   // +0x08
};

bool sub_000000014107D2D0(bool* pValue);   // 0x000000014107D2D0

// 0x000000014107D0F0
void sub_000000014107D0F0(sub_000000014107D0F0_Self* pSelf)
{
    if (pSelf->pHandle)
    {
        bool bValue = false;
        if (sub_000000014107D2D0(&bValue))
        {
            __debugbreak();
        }
    }
}
