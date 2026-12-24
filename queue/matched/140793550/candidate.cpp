// Reads a block from the object's file and returns the byte count; a failed read fetches the last error as a shared error object and drops it.

#include <intrin.h>

struct _OVERLAPPED;
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* lpBuffer, unsigned long nNumberOfBytesToRead,
                                                        unsigned long* lpNumberOfBytesRead, _OVERLAPPED* lpOverlapped);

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

struct FileReader_140793550
{
    char unk0x00[0x28];
    void* hFile;                            // 0x28
};

// 0x0000000140793550
unsigned long sub_0000000140793550(FileReader_140793550* pReader, void* pBuffer, unsigned long nSize)
{
    unsigned long nRead = 0;
    if (!ReadFile(pReader->hFile, pBuffer, nSize, &nRead, nullptr))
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
    return nRead;
}
