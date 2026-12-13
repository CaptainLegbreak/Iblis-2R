extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct sub_0000000140B72390Strc
{
    void* pUnk0;
    void* hHandle;
};

// 0x0000000140B72390
void sub_0000000140B72390(sub_0000000140B72390Strc* p)
{
    if (p->hHandle != (void*)-1)
    {
        CloseHandle(p->hHandle);
        p->hHandle = (void*)-1;
    }
}
