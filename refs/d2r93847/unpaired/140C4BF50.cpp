extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* lpSemaphoreAttributes, long lInitialCount, long lMaximumCount, const char* lpName);

// Constructor written as a plain function.
// 0x0000000140C4BF50
void** sub_0000000140C4BF50(void** phSemaphore)
{
    *phSemaphore = CreateSemaphoreA(nullptr, 0, 0x7FFFFFFF, nullptr);
    return phSemaphore;
}
