// Deletes the critical section at the start of the object, then runs 0x140A3FEA0 (tail call, no argument).

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* pCriticalSection);
void sub_0000000140A3FEA0();   // 0x0000000140A3FEA0

// 0x0000000140A3F250
void sub_0000000140A3F250(void* pCriticalSection)
{
    DeleteCriticalSection(pCriticalSection);
    sub_0000000140A3FEA0();
}
