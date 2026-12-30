extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
typedef void* HANDLE;
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct String_1400357E0;
String_1400357E0* sub_000000014005EE20(String_1400357E0* pString, unsigned long long nAt, const char* pText, unsigned long long nCount);   // 0x000000014005EE20
unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F000
int sub_0000000140B4C790(char* szPath);   // 0x0000000140B4C790
struct SystemError_140B4C340
{
    int nCode;
};
SystemError_140B4C340 sub_0000000140B4C340(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140B4C340
void sub_000000014151EBD0();   // 0x000000014151EBD0

// A path with room for 0x310 characters inside.
struct String_14005EC10
{
    char* pData;                            // 0x000
    unsigned long long nSize;               // 0x008
    long long nCapacity;                    // 0x010
    char aBuffer[0x310];                    // 0x018

    String_14005EC10(const char* pText);   // 0x000000014005EC10
    unsigned long long Find(const char* pNeedle, unsigned long long nStart) const { return sub_000000014005F000(pData, nSize, pNeedle, nStart, strlen(pNeedle)); }
};
struct List_14005EB90
{
    void* pNext;                            // 0x00
    void* pPrevious;                        // 0x08
    unsigned long long nSize;               // 0x10

    List_14005EB90() : nSize(0) { pNext = this; pPrevious = this; }
};
struct Lock_14005D330
{
    _RTL_SRWLOCK tLock;                     // 0x00

    Lock_14005D330() { InitializeSRWLock(&tLock); }
};
struct File_14005D330
{
    HANDLE hFile;                           // 0x00

    File_14005D330() : hFile(reinterpret_cast<HANDLE>(-1)) {}
};
inline char* GetFileNamePart(char* szPath)
{
    char* pLast = nullptr;
    for (char* p = szPath; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            pLast = p;
    }
    return pLast ? pLast + 1 : szPath;
}

// The log file: messages wait in a list until they are written.
struct Log_14005D330
{
    String_14005EC10 tPath;                 // 0x000
    List_14005EB90 tMessages;               // 0x328
    Lock_14005D330 tListLock;               // 0x340
    Lock_14005D330 tFileLock;               // 0x348
    File_14005D330 tFile;                   // 0x350
    int n358;                               // 0x358
    int nLevel;                             // 0x35C

    __forceinline Log_14005D330(const char* szFile, int nMost) : tPath(szFile)
    {
        nLevel = nMost;
        const char* szPath = tPath.pData;
        if (szPath[1] != ':' || tPath.Find("\\", 0) == static_cast<unsigned long long>(-1))
        {
            char szFolder[780];
            if (sub_0000000140B4C790(szFolder) == 0)
            {
                *GetFileNamePart(szFolder) = 0;
                sub_000000014005EE20(reinterpret_cast<String_1400357E0*>(&tPath), 0, szFolder, *szFolder ? strlen(szFolder) : 0);
            }
            szPath = tPath.pData;
        }
        sub_0000000140B4C340(&tFile.hFile, szPath, 4, 0);
    }
};
struct Object_14151EBD0;
extern Object_14151EBD0 g_0000000141C78C40;   // 0x0000000141C78C40
inline void* operator new(unsigned long long, void* p) { return p; }
struct Initializer_14005D330
{
    Initializer_14005D330()
    {
        reinterpret_cast<Log_14005D330*>(&g_0000000141C78C40)->Log_14005D330::Log_14005D330("blz-log.txt", 5);
        atexit(sub_000000014151EBD0);
    }
};

// The game's log file, opened on first use beside the program.
// 0x000000014005D330
void* sub_000000014005D330()
{
    static Initializer_14005D330 s_tInit;
    return &g_0000000141C78C40;
}
