extern "C" __declspec(dllimport) int __stdcall TryEnterCriticalSection(void*);
// 0x00000001415485F8
bool sub_00000001415485F8(void* p)
{
    return TryEnterCriticalSection(reinterpret_cast<char*>(p) + 8) != 0;
}
