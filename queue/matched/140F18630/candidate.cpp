extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long nMilliseconds, int bAlertable);

struct D2Handle140F18630Strc
{
    void* hHandle;                      // 0x00
};

struct D2Object140F18630Strc
{
    void* p0;                           // 0x00
    D2Handle140F18630Strc* pHandle;     // 0x08
};

// 0x0000000140F18630
unsigned long sub_0000000140F18630(D2Object140F18630Strc* pObject)
{
    return WaitForSingleObjectEx(pObject->pHandle->hHandle, 0xFFFFFFFF, 0);
}
