extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* hLibModule);

// 0x0000000141236660
void sub_0000000141236660(void** phModule)
{
    if (*phModule)
    {
        FreeLibrary(*phModule);
    }

    *phModule = nullptr;
}
