extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* hLibModule);

// 0x00000001415AC500
int sub_00000001415AC500(void* hModule)
{
    if (hModule && FreeLibrary(hModule))
    {
        return 0;
    }

    return 37;
}
