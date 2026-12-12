// Writes a block to the object's file; a failed write only fetches the error code.

struct _OVERLAPPED;
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* lpBuffer, unsigned long nNumberOfBytesToWrite,
                                                         unsigned long* lpNumberOfBytesWritten, _OVERLAPPED* lpOverlapped);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

struct FileWriter
{
    void* hFile;
};

// 0x00000001406CE480
void sub_00000001406CE480(FileWriter* pWriter, const void* pData, unsigned long nSize)
{
    unsigned long nWritten;
    if (!WriteFile(pWriter->hFile, pData, nSize, &nWritten, nullptr))
    {
        GetLastError();
    }
}
