extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

// 0x000000014122B110
void sub_000000014122B110(void** phHandle)
{
    if (*phHandle)
    {
        CloseHandle(*phHandle);
        *phHandle = nullptr;
    }
}
