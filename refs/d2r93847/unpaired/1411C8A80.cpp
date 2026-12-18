extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, long long* lpFileSize);

// 0x00000001411C8A80
long long sub_00000001411C8A80(void** phFile)
{
    void* hFile = *phFile;
    long long nSize;
    return !GetFileSizeEx(hFile, &nSize) ? 0 : nSize;
}
