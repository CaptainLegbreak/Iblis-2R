// iblis: eh:sc
// Unlocks one of the file system's locks.
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);
struct FileSystem_140B1EF60;
FileSystem_140B1EF60* sub_0000000140B1EF60();   // 0x0000000140B1EF60
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140B1C050
void sub_0000000140B1C050() noexcept
{
    ReleaseSRWLockExclusive((char*)sub_0000000140B1EF60() + 0x1400);
}
