// Closes the handle the argument points to.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

// 0x000000014077F840
void sub_000000014077F840(void** phHandle)
{
    CloseHandle(*phHandle);
}
