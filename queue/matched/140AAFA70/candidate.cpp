// The size of the open file (0 when the query fails).
typedef union _LARGE_INTEGER
{
    struct
    {
        unsigned long LowPart;
        long HighPart;
    } u;
    long long QuadPart;
} LARGE_INTEGER;

extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, LARGE_INTEGER* lpFileSize);

struct FileStream_140AAFA70
{
    char unk0x00[0x138];     // 0x00
    void* hFile;            // 0x138
};

// 0x0000000140AAFA70
long long sub_0000000140AAFA70(FileStream_140AAFA70* pStream)
{
    LARGE_INTEGER liSize;
    if (!GetFileSizeEx(pStream->hFile, &liSize))
        return 0;
    return liSize.QuadPart;
}
