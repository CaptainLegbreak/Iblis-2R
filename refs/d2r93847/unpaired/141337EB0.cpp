struct sub_0000000141337EB0_CriticalSection
{
    char _unk0x00[0x28];
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(sub_0000000141337EB0_CriticalSection* lpCriticalSection);
void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000141337EB0
void sub_0000000141337EB0(sub_0000000141337EB0_CriticalSection** ppCriticalSection)
{
    DeleteCriticalSection(*ppCriticalSection);
    delete *ppCriticalSection;
}
