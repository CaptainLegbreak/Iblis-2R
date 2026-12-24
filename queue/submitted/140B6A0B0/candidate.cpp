extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
int sub_00000001400649E0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400649E0
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct File_140B6A0B0
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};
struct FileRef_140B6A0B0
{
    File_140B6A0B0* p;                      // 0x00
    __forceinline FileRef_140B6A0B0() {}
    __forceinline FileRef_140B6A0B0(FileRef_140B6A0B0&& t) : p(t.p) { t.p = nullptr; }
    __forceinline FileRef_140B6A0B0& operator=(FileRef_140B6A0B0&& t)
    {
        File_140B6A0B0* pNew = t.p;
        p = pNew;
        t.p = nullptr;
        return *this;
    }
    __forceinline FileRef_140B6A0B0* Slot() { return this; }
    __forceinline File_140B6A0B0* Detach() { File_140B6A0B0* pFile = p; p = nullptr; return pFile; }
    __forceinline ~FileRef_140B6A0B0()
    {
        File_140B6A0B0* pFile = p;
        if (pFile && _InterlockedExchangeAdd(&pFile->nRefs, -1) == 1)
            pFile->Destroy();
    }
};
struct ValueRef_140B69440 { File_140B6A0B0* pValue; };
struct Lock_140B6A0B0
{
    _RTL_SRWLOCK* pLock;
    __forceinline Lock_140B6A0B0(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~Lock_140B6A0B0() { ReleaseSRWLockExclusive(pLock); }
};
struct Container_140B6A0B0;
// Returns its result through the second argument, and that pointer in rax, as a function that returns a FileRef does.
FileRef_140B6A0B0* sub_0000000140B695E0(Container_140B6A0B0* pContainer, FileRef_140B6A0B0* pResult, unsigned long long nIndex, const char* szPath, int nMode, bool bWrite, void* pContext, void* pUnused, int* pError);   // 0x0000000140B695E0

struct Container_140B6A0B0
{
    char unk00[0x50];
    _RTL_SRWLOCK tLock;                     // 0x50

    ValueRef_140B69440 sub_0000000140B69440(unsigned long long nIndex, bool bWrite);   // 0x0000000140B69440
    ValueRef_140B69440 sub_0000000140B6A0B0(unsigned long long nIndex, const char* szFolder, int nMode, int* pError, bool bWrite, void* pContext);
};

__forceinline void Take(ValueRef_140B69440& tTo, FileRef_140B6A0B0& tFrom)
{
    tTo.pValue = tFrom.p;
    tFrom.p = nullptr;
}

// Returns the data file at an index, opening it first when it is not open yet.
// 0x0000000140B6A0B0
ValueRef_140B69440 Container_140B6A0B0::sub_0000000140B6A0B0(unsigned long long nIndex, const char* szFolder, int nMode, int* pError, bool bWrite, void* pContext)
{
    *pError = 0;
    Lock_140B6A0B0 tScope(&tLock);
    ValueRef_140B69440 tFile = sub_0000000140B69440(nIndex, bWrite);
    if (!tFile.pValue)
    {
        char szPath[0x30C];
        memset(szPath, 0, sizeof(szPath));
        int nLength;
        if (szFolder)
            nLength = sub_00000001400649E0(szPath, (void*)sizeof(szPath), "%s/data.%03d", szFolder, (int)nIndex);
        else
            nLength = sub_00000001400649E0(szPath, (void*)sizeof(szPath), "data.%03d", (int)nIndex);
        if ((unsigned long long)nLength >= sizeof(szPath))
        {
            sub_0000000140BD1C10("casc", 4, "<>", 0, "Unsupported path length '%zu' requested. Max: '%d'", (unsigned long long)nLength, 0x30C);
            *pError = 10;
            return ValueRef_140B69440{ nullptr };
        }
        // the eighth argument is unused: the callee never reads it, so its value isn't known
        Take(tFile, *sub_0000000140B695E0(this, FileRef_140B6A0B0().Slot(), nIndex, szPath, nMode, bWrite, pContext, nullptr, pError));
    }
    return tFile;
}
