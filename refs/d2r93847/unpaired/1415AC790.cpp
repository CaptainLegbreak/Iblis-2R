// Closes the handle and returns 0.

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

// 0x00000001415AC790
int sub_00000001415AC790(void* hObject)
{
    CloseHandle(hObject);
    return 0;
}
