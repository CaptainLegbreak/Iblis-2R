// FMOD (fmod4) OS wrapper: closes the handle; 19 for an invalid handle, else 0 (FMOD_OK).

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

// 0x00000001415AC3B0
int sub_00000001415AC3B0(void* hObject)
{
    if (hObject == (void*)-1)
    {
        return 19;
    }

    CloseHandle(hObject);
    return 0;
}
