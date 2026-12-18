extern "C" __declspec(dllimport) int __stdcall SetFilePointerEx(void* hFile, long long liDistanceToMove, long long* lpNewFilePointer, unsigned long dwMoveMethod);

// 0x000000014122B8E0
long long sub_000000014122B8E0(void** phFile)
{
    void* hFile = *phFile;
    long long nPosition;
    SetFilePointerEx(hFile, 0, &nPosition, 1);
    return nPosition;
}
