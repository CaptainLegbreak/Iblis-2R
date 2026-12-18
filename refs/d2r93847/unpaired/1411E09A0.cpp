// Writes through the runtime's _write and widens its int result.

extern "C" int __cdecl _write(int nFile, const void* pBuffer, unsigned int nCount);

// 0x00000001411E09A0
long long sub_00000001411E09A0(int nFile, const void* pBuffer, unsigned int nCount)
{
    return _write(nFile, pBuffer, nCount);
}
