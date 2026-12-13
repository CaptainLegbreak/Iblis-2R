// Sets up an empty entry: no flags set, an empty name, no index, nothing attached.
struct Flag_00000001407B7370
{
    bool bSet; char nValue; Flag_00000001407B7370() { bSet = false; }
};

struct Entry_00000001407B7370
{
    Flag_00000001407B7370 aFlags[6];   // 0x00
    bool bLocked = false;   // 0x0C
    char aName[0x80] = {};   // 0x0D
    long long nIndex = -1;   // 0x90
    int nCount = 0;   // 0x98
    void* pAttached = 0;   // 0xA0

    Entry_00000001407B7370();
};

// 0x00000001407B7370
Entry_00000001407B7370::Entry_00000001407B7370()
{
}
