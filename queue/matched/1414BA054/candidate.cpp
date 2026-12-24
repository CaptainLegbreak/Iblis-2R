extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
// 0x00000001414BA054
void sub_00000001414BA054(void* p)
{
    unsigned long id = GetCurrentThreadId();
    ++*reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x4c);
    *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x48) = static_cast<int>(id);
}
