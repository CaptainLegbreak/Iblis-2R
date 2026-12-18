extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void* hFile, long lDistanceToMove, long* lpDistanceToMoveHigh, unsigned long dwMoveMethod);

// 0x00000001415AC4D0
int sub_00000001415AC4D0(void* hFile, long nOffset)
{
    return SetFilePointer(hFile, nOffset, nullptr, 0) == 0xFFFFFFFF ? 19 : 0;
}
