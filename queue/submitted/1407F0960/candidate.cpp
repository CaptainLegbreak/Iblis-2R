// Closes the handle the argument points to.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

// 0x00000001407F0960
void sub_00000001407F0960(void** phHandle)
{
    CloseHandle(*phHandle);
}
