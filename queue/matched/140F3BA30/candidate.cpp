// Waits, yielding the thread, until another thread has published the pointer, then returns it.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// 0x0000000140F3BA30
void* sub_0000000140F3BA30(void* pUnused1, void* pUnused2, void* volatile* ppPublished)
{
    while (!*ppPublished)
    {
        Sleep(0);
    }

    return *ppPublished;
}
