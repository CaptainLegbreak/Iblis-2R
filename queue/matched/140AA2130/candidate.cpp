// iblis: eh:sc
// Unlocks one of the file system's locks.
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);
struct FileSystem_140AA5090;
FileSystem_140AA5090* sub_0000000140AA5090();   // 0x0000000140AA5090
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140AA2130
void sub_0000000140AA2130() noexcept
{
    ReleaseSRWLockExclusive((char*)sub_0000000140AA5090() + 0x1428);
}
