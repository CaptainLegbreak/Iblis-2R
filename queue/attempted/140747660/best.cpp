// Sets up an empty entry: no flags set, an empty name, no index, nothing attached.
struct Flag_0000000140747660
{
    bool bSet; char nValue; Flag_0000000140747660() { bSet = false; }
};

struct Entry_0000000140747660
{
    Flag_0000000140747660 aFlags[6];   // 0x00
    bool bLocked = false;   // 0x0C
    char aName[0x80] = {};   // 0x0D
    long long nIndex = -1;   // 0x90
    int nCount = 0;   // 0x98
    void* pAttached = 0;   // 0xA0

    Entry_0000000140747660();
};

// 0x0000000140747660
Entry_0000000140747660::Entry_0000000140747660()
{
}
