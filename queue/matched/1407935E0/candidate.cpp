// Source by chat 2r-8hy5 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Writes a block to the object's file and returns the byte count; a short write fetches the last error as a shared error object and drops it.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _OVERLAPPED;
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* lpBuffer, unsigned long nNumberOfBytesToWrite,
                                                         unsigned long* lpNumberOfBytesWritten, _OVERLAPPED* lpOverlapped);

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_0000000140797CF0(SharedRef_00000001405A5060* pError);   // 0x0000000140797CF0

struct FileWriter_1407935E0
{
    char unk0x00[0x28];
    void* hFile;                            // 0x28
};

// 0x00000001407935E0
unsigned long long sub_00000001407935E0(FileWriter_1407935E0* pWriter, const void* pBuffer, unsigned long long nSize)
{
    unsigned long nWritten = 0;
    WriteFile(pWriter->hFile, pBuffer, (unsigned long)nSize, &nWritten, nullptr);
    if (nWritten != nSize)
    {
        SharedRef_00000001405A5060 error;
        sub_0000000140797CF0(&error);
        if (error.pShared && _InterlockedExchangeAdd(&error.pShared->nRefs, -1) == 1)
        {
            Shared_00000001405A5060* pShared = error.pShared;
            pShared->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pShared, 0);
            else
                sub_0000000140771F10(pShared, 0);
        }
    }
    return nWritten;
}
