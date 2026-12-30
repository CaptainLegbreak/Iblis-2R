// iblis: eh:sc
// The engine's SetFilePointer: moves an open file's position by the method given and says where it is now, -1 for a handle that
// isn't open. A file held in memory keeps its own position and forgets its read-ahead when that changes.
#include <new>
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock) noexcept(false);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock) noexcept(false);

struct Object_14351AAC0_1;
namespace IOCursorUnit { void* Seek(Object_14351AAC0_1* pArg1, long long distanceToMove, int seekMethod); }   // 0x0000000140AAF260

struct File_140AA7E10
{
    char pad000[0x10];
    void* tLock;                            // 0x010
    char pad018[0x110];
    Object_14351AAC0_1* pCursor;            // 0x128
    char pad130[0x14];
    unsigned int nSize;                     // 0x144
    char pad148[0x34];
    unsigned int nPosition;                 // 0x17C
    char pad180[0x20];
    unsigned long long nReadAhead;          // 0x1A0
};
void sub_0000000140AA3E40(File_140AA7E10* pObject) noexcept(false);   // 0x0000000140AA3E40
// iblis: differs the same object, seen through the types this unit names
File_140AA7E10** sub_0000000140AA2050(File_140AA7E10** ppResult, void* hObject) noexcept;   // 0x0000000140AA2050
// iblis: differs the same object, seen through the types this unit names

// Non-original: the third argument, which nobody reads, seen as the slot it is spilled to. The file found is written over it.
union Slot_140AA7E10
{
    int* pHigh;
    File_140AA7E10* pFile;
};
struct Found_140AA7E10 { File_140AA7E10* p; __forceinline Found_140AA7E10(File_140AA7E10*& r) : p(r) { } };
struct Release_140AA7E10
{
    File_140AA7E10* pFile;
    __forceinline Release_140AA7E10(File_140AA7E10* p) : pFile(p) { }
    __forceinline ~Release_140AA7E10() { if (pFile) sub_0000000140AA3E40(pFile); }
};
struct Lock_140AA7E10
{
    File_140AA7E10* pFile;
    __forceinline Lock_140AA7E10(File_140AA7E10* p) : pFile(p) { if (pFile) AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&pFile->tLock)); }
    __forceinline ~Lock_140AA7E10() { if (pFile) ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&pFile->tLock)); }
};
struct Unlock_140AA7E10
{
    File_140AA7E10* pFile;
    __forceinline Unlock_140AA7E10(File_140AA7E10* p) : pFile(p) { }
    __forceinline ~Unlock_140AA7E10() { if (pFile) ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&pFile->tLock)); }
};

static __forceinline unsigned int Position(const File_140AA7E10* p) { return p->nPosition; }
static __forceinline unsigned int Move(File_140AA7E10* const pFile, const int nDistance, unsigned int nMethod)
{
    if (!pFile)
        return (unsigned int)-1;
    if (pFile->pCursor)
        return (unsigned int)(unsigned long long)IOCursorUnit::Seek(pFile->pCursor, nDistance, nMethod);
    const unsigned int nOld = pFile->nPosition;
    switch (nMethod)
    {
    case 0:
        pFile->nPosition = nDistance;
        break;
    case 1:
        if (nDistance < 0 && pFile->nPosition < (unsigned int)-nDistance)
            pFile->nPosition = 0;
        else
            pFile->nPosition += nDistance;
        break;
    case 2:
        if (nDistance < 0 && pFile->nSize < (unsigned int)-nDistance)
            pFile->nPosition = 0;
        else
            pFile->nPosition = pFile->nSize + nDistance;
        break;
    }
    if (nOld != pFile->nPosition)
        {
            // non-original: written through a reference, after which the position is read again, as in the original
            unsigned long long* p = &pFile->nReadAhead;
            unsigned long long*& r = p;
            *r = 0;
        } 
    return pFile->nPosition;
}

static __forceinline void LockFile(File_140AA7E10* const p) noexcept
{
    if (p)
        AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&p->tLock));
}
struct Held_140AA7E10
{
    File_140AA7E10* pFile;
    __forceinline Held_140AA7E10(File_140AA7E10* p) noexcept : pFile(p) { if (pFile) AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&pFile->tLock)); }
};

struct Both_140AA7E10 : Release_140AA7E10
{
    __forceinline Both_140AA7E10(File_140AA7E10* p) : Release_140AA7E10(p) { }
    __forceinline ~Both_140AA7E10() { if (pFile) ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&pFile->tLock)); }
};

// 0x0000000140AA7E10
unsigned int sub_0000000140AA7E10(void* hFile, int nDistance, Slot_140AA7E10 tSlot, unsigned int nMethod)
{
    sub_0000000140AA2050(&tSlot.pFile, hFile);
    const Found_140AA7E10 tFound(tSlot.pFile);
    LockFile(tFound.p);
    const unsigned int nResult = Move(tFound.p, nDistance, nMethod);
    const Both_140AA7E10 tBoth(tFound.p);
    // Non-original, no code: each way out of the guards' scope gives the unwind table states without an action.
    if (!tFound.p)
        return nResult;
    if (!tFound.p)
        return nResult;
    if (!tFound.p)
        return nResult;
    return nResult;
}
