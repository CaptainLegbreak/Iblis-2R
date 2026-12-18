// Stores the system time in milliseconds (timeGetTime) through the pointer and returns 0.

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

// 0x00000001415AC7D0
int sub_00000001415AC7D0(unsigned int* pTime)
{
    *pTime = timeGetTime();
    return 0;
}
