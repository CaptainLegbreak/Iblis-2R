// iblis: eh:sc
struct SRWLOCK_Win { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_Win* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_Win* pLock);

struct File_140AAF6C0;
struct Stream_140AAF6C0
{
    char unk0x000[0x10];
    SRWLOCK_Win tLock;                      // 0x010
    char unk0x018[0x128 - 0x18];
    File_140AAF6C0* pFile;                  // 0x128
    char unk0x130[0x144 - 0x130];
    int nSize;                              // 0x144
    char unk0x148[0x17C - 0x148];
    int nPosition;                          // 0x17C
    char unk0x180[0x1A0 - 0x180];
    long long nBuffered;                    // 0x1A0
};
long long sub_0000000140AAF260(File_140AAF6C0* pFile, long long nOffset, int nOrigin);   // 0x0000000140AAF260
void sub_0000000140AA3E40(Stream_140AAF6C0* pStream);   // 0x0000000140AA3E40
struct StreamPtr_140AAF6C0
{
    Stream_140AAF6C0* p;

    StreamPtr_140AAF6C0();
};
StreamPtr_140AAF6C0 sub_0000000140AA2050(void* pHandle);   // 0x0000000140AA2050
// Holds a reference to the stream.
struct StreamRef_140AAF6C0
{
    Stream_140AAF6C0* p;

    __forceinline StreamRef_140AAF6C0(const StreamPtr_140AAF6C0& tStream) : p(tStream.p) {}
    __forceinline ~StreamRef_140AAF6C0()
    {
        if (p)
            sub_0000000140AA3E40(p);
    }
};
struct StreamLock_140AAF6C0
{
    Stream_140AAF6C0* p;

    __forceinline StreamLock_140AAF6C0(Stream_140AAF6C0* pStream) : p(pStream)
    {
        if (p)
            AcquireSRWLockExclusive(&p->tLock);
    }
    __forceinline ~StreamLock_140AAF6C0()
    {
        if (p)
            ReleaseSRWLockExclusive(&p->tLock);
    }
};
struct Owner_140AAF6C0
{
    char unk0x000[0x138];
    void* hStream;                          // 0x138

    bool SeekEnd();
};

// Moves the read position of the owner's stream to its end.
// 0x0000000140AAF6C0
bool Owner_140AAF6C0::SeekEnd()
{
    StreamRef_140AAF6C0 tStream(sub_0000000140AA2050(hStream));
    StreamLock_140AAF6C0 tLock(tStream.p);
    if (!tStream.p)
        return true;
    if (tStream.p->pFile)
    {
        sub_0000000140AAF260(tStream.p->pFile, 0, 2);
        return true;
    }
    int nOld = tStream.p->nPosition;
    tStream.p->nPosition = tStream.p->nSize;
    if (nOld != tStream.p->nPosition)
        tStream.p->nBuffered = 0;
    return true;
}
