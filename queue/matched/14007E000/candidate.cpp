struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Path_14007DF70
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10 (top bit: inline buffer)
    char szBuffer[0x108];           // 0x18

    ~Path_14007DF70()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

Path_14007DF70 sub_000000014007DCA0();   // 0x000000014007DCA0
bool sub_000000014007DF70();   // 0x000000014007DF70
bool sub_0000000140B40060(void* pUnused, const char* szPath);   // 0x0000000140B40060
// iblis: differs its result is used here

struct HWND__;
extern HWND__* g_0000000141E37328;   // 0x0000000141E37328
extern "C" __declspec(dllimport) int __stdcall ShowWindow(void* hWnd, int nCmdShow);

// Starts the program at the known path, if there is one, and minimises the game's window when that worked.
// 0x000000014007E000
bool sub_000000014007E000()
{
    if (!sub_000000014007DF70())
        return false;
    Path_14007DF70 tPath = sub_000000014007DCA0();
    bool bStarted = false;
    if (tPath.nSize != 0)
    {
        bStarted = sub_0000000140B40060(nullptr, tPath.pData);
        if (bStarted)
            ShowWindow((void*)g_0000000141E37328, 6);
    }
    return bStarted;
}
