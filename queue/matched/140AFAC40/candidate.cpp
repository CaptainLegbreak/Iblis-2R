// Closes a held handle if it is valid and marks it invalid.
extern "C" __declspec(dllimport) int CloseHandle(void* hObject);

// 0x0000000140AFAC40
void sub_0000000140AFAC40(void** phHandle)
{
    if (*phHandle != (void*)-1)
    {
        CloseHandle(*phHandle);
        *phHandle = (void*)-1;
    }
}
