#include <atomic>
// The end of a key's reallocation: checks that the whole of it was written, moves its span in the storage, and hands the
// result to whoever waits for it.
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
struct Handle_140AEA310
{
    unsigned long long nValue;              // 0x00
};
// noalias: the link had this function's body and knew what it can touch
__declspec(noalias) unsigned int sub_0000000140AE7770(void* pTable, Handle_140AEA310 hWrite, int* pValue, bool* pbDone);   // 0x0000000140AE7770
// iblis: differs the same object under the type this unit uses
struct Files_140AECB60;
struct Key_140AD3F10
{
    unsigned long long aWords[2];
};
struct Span_140AD3F10
{
    unsigned long long nOffset;
    unsigned int nSize;
};
int sub_0000000140AECB60(Files_140AECB60* pFiles, const Key_140AD3F10* pKey, unsigned long long nOffset, const Span_140AD3F10* pSpan, bool bFlag);   // 0x0000000140AECB60
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Writer_140AEA310
{
    char _unk0x00[0x8];
    char aTable[1];                         // 0x08

    unsigned int Finish(Handle_140AEA310 pEvent, int* pWritten, bool* nMode)
    {
        return sub_0000000140AE7770(aTable, pEvent, pWritten, nMode);
    }
};

struct Storage_140AEA310
{
    char _unk0x00[0x58];
    char tFiles[0x9D0];                     // 0x58
    Writer_140AEA310* pWriter;              // 0xA28
};

typedef void (*Callback_140AEA310)(void* pContext, Storage_140AEA310* pStorage, void* pToken);

struct Result_140AEA310
{
    char _unk0x00[0x10];
    Span_140AD3F10 tSpan;                   // 0x10
    std::atomic<Callback_140AEA310> pfnDone;    // 0x20
    std::atomic<void*> pContext;            // 0x28
    void* hDone;                            // 0x30
    unsigned int nError;                    // 0x38
    unsigned int nWritten;                  // 0x3C
};

struct Reallocation_140AEA310
{
    Storage_140AEA310* pStorage;            // 0x00
    Key_140AD3F10 tKey;                     // 0x08
    char _unk0x18[0x30];
    int nSize;                              // 0x48
    void* pToken;                           // 0x50
    Result_140AEA310* pResult;              // 0x58

    void Finish(unsigned int nError)
    {
        pResult->nError = nError;
        const Callback_140AEA310 pfnDone = pResult->pfnDone.load();
        void* pContext = pResult->pContext.load();
        SetEvent(pResult->hDone);
        if (pfnDone)
            pfnDone(pContext, pStorage, pToken);
    }
};

// 0x0000000140AEA310
void sub_0000000140AEA310(Reallocation_140AEA310* pThis, void* pUnused, Handle_140AEA310 pEvent)
{
    int nWritten = 0;
    unsigned int nError = pThis->pStorage->pWriter->Finish(pEvent, &nWritten, nullptr);
    if (nWritten != pThis->nSize)
    {
        nError = 8;
        sub_0000000140B57020("casc", 4, "<>", 0, "Truncated write during key reallocation.");
        pThis->pResult->nWritten = 0;
    }
    else if (nError == 0)
    {
        Files_140AECB60* pFiles = (Files_140AECB60*)pThis->pStorage->tFiles;
        // the third argument is never read and the link removed it, so its value here is not known
        nError = sub_0000000140AECB60(pFiles, &pThis->tKey, 0, &pThis->pResult->tSpan, true);
        pThis->pResult->nWritten = pThis->pResult->tSpan.nSize;
    }
    pThis->Finish(nError);
}
