extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, long long* pSize);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* pBuffer, unsigned long nToRead, unsigned long* pRead, void* pOverlapped);

extern const int g_000000014165C98C;   // 0x000000014165C98C

struct Buffer;
void sub_00000001400E4020(Buffer* b, int nSize);   // 0x00000001400E4020
int sub_0000000140BC66E0(void** phFile, const char* szPath, int nMode, int nFlags);   // 0x0000000140BC66E0

struct FileBuffer_140B2F2C0
{
    void* p00;
    char* pData;                            // 0x08
    unsigned int nSize;                     // 0x10
};

// Reads a whole file into the buffer; returns 0 (the success code) or an error code.
// 0x0000000140B2F2C0
int sub_0000000140B2F2C0(const char* szPath, FileBuffer_140B2F2C0* pBuffer)
{
    union
    {
        void* hOpened;
        long long nSize;
        unsigned long nRead;
    } tOut;
    tOut.hOpened = (void*)-1;
    int nResult = sub_0000000140BC66E0(&tOut.hOpened, szPath, 2, 0);
    void* hFile = tOut.hOpened;
    if (!nResult) {
        if (!GetFileSizeEx(hFile, &tOut.nSize) || !tOut.nSize) {
            nResult = 0x57;
        } else if ((unsigned long long)tOut.nSize > 0xFFFFFFFF) {
            nResult = 0x7A;
        } else {
            sub_00000001400E4020(reinterpret_cast<Buffer*>(pBuffer), (int)tOut.nSize);
            unsigned int nDone;
            const int nSuccess = g_000000014165C98C;
            if (!ReadFile(hFile, pBuffer->pData, pBuffer->nSize, &tOut.nRead, nullptr)) {
                nResult = GetLastError();
                if (nResult == 0x6D)
                    nResult = nSuccess;
                nDone = 0;
            } else {
                nResult = nSuccess;
                nDone = tOut.nRead;
            }
            if (!nResult)
                nResult = nDone == pBuffer->nSize ? nSuccess : 0x7A;
        }
    }
    if (hFile != (void*)-1)
        CloseHandle(hFile);
    return nResult;
}
