// Reads a block from the object's file and returns the byte count; a failed read fetches the last error as a shared error object and drops it.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _OVERLAPPED;
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* lpBuffer, unsigned long nNumberOfBytesToRead,
                                                        unsigned long* lpNumberOfBytesRead, _OVERLAPPED* lpOverlapped);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_0000000140808E10(SharedRef_0000000140614050* pError);   // 0x0000000140808E10

struct FileReader_140804670
{
    char unk0x00[0x28];
    void* hFile;                            // 0x28
};

// 0x0000000140804670
unsigned long sub_0000000140804670(FileReader_140804670* pReader, void* pBuffer, unsigned long nSize)
{
    unsigned long nRead = 0;
    if (!ReadFile(pReader->hFile, pBuffer, nSize, &nRead, nullptr))
    {
        SharedRef_0000000140614050 error;
        sub_0000000140808E10(&error);
        if (error.pShared && _InterlockedExchangeAdd(&error.pShared->nRefs, -1) == 1)
        {
            Shared_0000000140614050* pShared = error.pShared;
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
    return nRead;
}
