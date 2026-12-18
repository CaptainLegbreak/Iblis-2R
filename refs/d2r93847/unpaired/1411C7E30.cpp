extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

// 0x00000001411C7E30
void sub_00000001411C7E30(void** phHandle)
{
    if (*phHandle != (void*)-1)
    {
        CloseHandle(*phHandle);
        *phHandle = (void*)-1;
    }
}
