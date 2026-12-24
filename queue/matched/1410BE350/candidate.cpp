struct _iobuf;
extern "C" int __cdecl fflush(_iobuf* pFile);
int sub_00000001414F44D4(_iobuf* pFile, int nOffset, int nOrigin);   // 0x00000001414F44D4
// iblis: differs the verified declaration is the two-argument forwarder void(void*, int); this call site passes the origin as a third argument and tests the result as fseek does

// A stream buffer over a C file with a one-character putback area.
struct StreamBuffer_1410BE350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual int Overflow(int nChar);   // +0x58

    char* pBack;          // 0x08
    char* pGet;           // 0x10
    char* pGetEnd;        // 0x18
    char* pPutBase;       // 0x20
    char* pPut;           // 0x28
    char pad30[8];
    _iobuf* pFile;        // 0x38
    char pad40[8];
    char* pSavedBack;     // 0x48
    char pad50[0x5a - 0x50];
    char chPutback;       // 0x5a
    char pad5b[0x60 - 0x5b];
    char* pSavedGet;      // 0x60
    char* pSavedGetEnd;   // 0x68

    int Sync();
};

// Flushes pending output, restores the get area if the putback character is in use, and seeks the file
// back over the characters read ahead but not yet consumed. Returns 0, or -1 on failure.
// 0x00000001410BE350
int StreamBuffer_1410BE350::Sync()
{
    if (pPut - pPutBase != 0)
    {
        if (Overflow(-1) == -1 || fflush(pFile) != 0)
            return -1;
    }
    if (pBack == &chPutback)
    {
        pBack = pSavedBack;
        pGet = pSavedGet;
        pGetEnd = pSavedGetEnd;
    }
    long long nAhead = pGetEnd - pGet;
    if (nAhead != 0)
    {
        if (sub_00000001414F44D4(pFile, -static_cast<int>(nAhead), 1) != 0)
            return -1;
        pBack = nullptr;
        pGet = nullptr;
        pGetEnd = nullptr;
    }
    return 0;
}
