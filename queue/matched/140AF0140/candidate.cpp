extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
int sub_000000014005FAE0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x000000014005FAE0
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct File_140AF0140
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};
struct FileRef_140AF0140
{
    File_140AF0140* p;                      // 0x00
    __forceinline FileRef_140AF0140() {}
    __forceinline FileRef_140AF0140(FileRef_140AF0140&& t) : p(t.p) { t.p = nullptr; }
    __forceinline FileRef_140AF0140& operator=(FileRef_140AF0140&& t)
    {
        File_140AF0140* pNew = t.p;
        p = pNew;
        t.p = nullptr;
        return *this;
    }
    __forceinline FileRef_140AF0140* Slot() { return this; }
    __forceinline File_140AF0140* Detach() { File_140AF0140* pFile = p; p = nullptr; return pFile; }
    __forceinline ~FileRef_140AF0140()
    {
        File_140AF0140* pFile = p;
        if (pFile && _InterlockedExchangeAdd(&pFile->nRefs, -1) == 1)
            pFile->Destroy();
    }
};
struct ValueRef_140AEF4D0 { File_140AF0140* pValue; };
struct Lock_140AF0140
{
    _RTL_SRWLOCK* pLock;
    __forceinline Lock_140AF0140(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~Lock_140AF0140() { ReleaseSRWLockExclusive(pLock); }
};
struct Container_140AF0140;
// Returns its result through the second argument, and that pointer in rax, as a function that returns a FileRef does.
FileRef_140AF0140* sub_0000000140AEF670(Container_140AF0140* pContainer, FileRef_140AF0140* pResult, unsigned long long nIndex, const char* szPath, int nMode, bool bWrite, void* pContext, void* pUnused, int* pError);   // 0x0000000140AEF670

struct Container_140AF0140
{
    char unk00[0x50];
    _RTL_SRWLOCK tLock;                     // 0x50

    ValueRef_140AEF4D0 sub_0000000140AEF4D0(unsigned long long nIndex, bool bWrite);   // 0x0000000140AEF4D0
    ValueRef_140AEF4D0 sub_0000000140AF0140(unsigned long long nIndex, const char* szFolder, int nMode, int* pError, bool bWrite, void* pContext);
};

__forceinline void Take(ValueRef_140AEF4D0& tTo, FileRef_140AF0140& tFrom)
{
    tTo.pValue = tFrom.p;
    tFrom.p = nullptr;
}

// Returns the data file at an index, opening it first when it is not open yet.
// 0x0000000140AF0140
ValueRef_140AEF4D0 Container_140AF0140::sub_0000000140AF0140(unsigned long long nIndex, const char* szFolder, int nMode, int* pError, bool bWrite, void* pContext)
{
    *pError = 0;
    Lock_140AF0140 tScope(&tLock);
    ValueRef_140AEF4D0 tFile = sub_0000000140AEF4D0(nIndex, bWrite);
    if (!tFile.pValue)
    {
        char szPath[0x30C];
        memset(szPath, 0, sizeof(szPath));
        int nLength;
        if (szFolder)
            nLength = sub_000000014005FAE0(szPath, (void*)sizeof(szPath), "%s/data.%03d", szFolder, (int)nIndex);
        else
            nLength = sub_000000014005FAE0(szPath, (void*)sizeof(szPath), "data.%03d", (int)nIndex);
        if ((unsigned long long)nLength >= sizeof(szPath))
        {
            sub_0000000140B57020("casc", 4, "<>", 0, "Unsupported path length '%zu' requested. Max: '%d'", (unsigned long long)nLength, 0x30C);
            *pError = 10;
            return ValueRef_140AEF4D0{ nullptr };
        }
        // the eighth argument is unused: the callee never reads it, so its value isn't known
        Take(tFile, *sub_0000000140AEF670(this, FileRef_140AF0140().Slot(), nIndex, szPath, nMode, bWrite, pContext, nullptr, pError));
    }
    return tFile;
}
