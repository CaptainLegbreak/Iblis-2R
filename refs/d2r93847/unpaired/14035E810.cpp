// 0x000000014035E810  D2Common\src\Logging\Logging.cpp
// From Iblis-Codex's LOGGING_OpenLog (1.14d 0x00624AC0); D2R takes an on/off flag and closes the log when off.
struct _iobuf;
typedef _iobuf FILE;
extern "C" int __cdecl fclose(FILE* pFile);

struct D2LogLockStrc
{
    void* pLock;
};

extern FILE* gpLogFile;                 // 0x0000000142A9AEB0
extern D2LogLockStrc gLogLock;          // 0x0000000142A9AEB8
extern bool gbLogEnabled;               // 0x0000000142A9AEC0
extern char gszLogFileName[];           // 0x0000000143E2C27F

FILE* sub_00000001412127A0_OpenFile(const char* szFileName, const char* szMode);   // 0x00000001412127A0
bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);                           // 0x000000014122AD70
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);                         // 0x0000000140078D20
void LOG_11100(int nThreadId, int nLogLevel, int nComponent, int nSubsystem, const char* szContext, int nSequence, const char* szFormat, ...);   // 0x000000014035E780

// 0x000000014035E810
void LOGGING_OpenLog(bool bEnable)
{
    gbLogEnabled = bEnable;
    if (bEnable)
    {
        if (!gpLogFile)
        {
            gpLogFile = sub_00000001412127A0_OpenFile(gszLogFileName, "wt");
            if (gpLogFile)
            {
                sub_000000014122AD70_InitLock(&gLogLock);
#line 223 "D2Common\\src\\Logging\\Logging.cpp"
                LOG_11100(1, 8, 2, 0x80000, __FILE__, __LINE__, "Log Started");
            }
        }
    }
    else if (gpLogFile)
    {
        fclose(gpLogFile);
        sub_0000000140078D20_DeleteLock(&gLogLock);
        gpLogFile = nullptr;
    }
}
