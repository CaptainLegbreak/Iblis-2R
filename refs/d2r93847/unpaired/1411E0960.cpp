// Reads through the runtime's _read and widens its int result.

extern "C" int __cdecl _read(int nFile, void* pBuffer, unsigned int nCount);

// 0x00000001411E0960
long long sub_00000001411E0960(int nFile, void* pBuffer, unsigned int nCount)
{
    return _read(nFile, pBuffer, nCount);
}
