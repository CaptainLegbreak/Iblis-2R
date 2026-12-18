// Closes the log file 0x142A9AEB0 when open, deletes its lock 0x142A9AEB8 and clears it. Written from the
// disassembly.

struct _iobuf;
struct D2LogLockStrc;
extern "C" int __cdecl fclose(_iobuf* pFile);
extern _iobuf* gpLogFile;   // 0x0000000142A9AEB0
extern D2LogLockStrc gLogLock;   // 0x0000000142A9AEB8
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

// 0x000000014035E730
void sub_000000014035E730()
{
    if (gpLogFile)
    {
        fclose(gpLogFile);
        sub_0000000140078D20_DeleteLock(&gLogLock);
        gpLogFile = nullptr;
    }
}
