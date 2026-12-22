#include <new>

struct Allocator_1409C1430
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern Allocator_1409C1430* g_0000000141F25B80;   // 0x0000000141F25B80

void sub_000000014092C080(void* p);   // 0x000000014092C080

struct FormatInfo_140F6B630
{
    char pad00[0x10];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern const FormatInfo_140F6B630 g_000000014165B130[];   // 0x000000014165B130

// One recorded command: its free function and its data.
struct Command_1409C1430
{
    void (*pfnFree)(void* p);               // 0x00
    void* pData;                            // 0x08
};

struct CommandList_1409C1430
{
    Command_1409C1430* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    bool Grow(unsigned long long nRequired, int nSlack);   // 0x00000001409C5280
    Command_1409C1430& Back() { return pData[nSize - 1]; }
    void Push(void (*pfnFree)(void*), void* pItem)
    {
        if (nSize == nCapacity && !Grow(nCapacity + 1, 10) && !Grow(nCapacity + 1, 1))
        {
            pfnFree(pItem);
            return;
        }
        Command_1409C1430& tCommand = pData[nSize];
        tCommand.pfnFree = pfnFree;
        tCommand.pData = pItem;
        ++nSize;
    }
};

// The data of a texture-update command.
struct UpdateTexture_1409C1430
{
    int nMip;                               // 0x00
    int nFormat;                            // 0x04
    unsigned int nRank;                     // 0x08
    unsigned int nRowDwords;                // 0x0C
    unsigned long long n10;                 // 0x10
    int n18;                                // 0x18
    int nPitch;                             // 0x1C
    void* pSource;                          // 0x20

    UpdateTexture_1409C1430() : nMip(0), nRank(0), nRowDwords(0), n10(0), n18(0), nPitch(0), pSource(nullptr) {}
};

struct Recorder_1409C1430
{
    char pad00[0x80];
    CommandList_1409C1430 tCommands;        // 0x80
};

// Records a texture update command: allocates its data from the renderer's allocator, queues it (freeing it when the
// queue cannot grow) and fills it in once it is queued.
// 0x00000001409C1430
void sub_00000001409C1430(Recorder_1409C1430* pRecorder, void* pUnused, void* pSource, int nMip, int nFormat, int nPitch)
{
    void* pMemory = g_0000000141F25B80->Alloc(sizeof(UpdateTexture_1409C1430), 8);
    if (!pMemory)
        return;
    UpdateTexture_1409C1430* pCommand = new (pMemory) UpdateTexture_1409C1430();
    CommandList_1409C1430& tCommands = pRecorder->tCommands;
    unsigned long long nOld = tCommands.nSize;
    tCommands.Push(sub_000000014092C080, pCommand);
    if (tCommands.nSize > nOld)
    {
        Command_1409C1430& tBack = tCommands.Back();
        ((UpdateTexture_1409C1430*)tBack.pData)->nMip = nMip;
        ((UpdateTexture_1409C1430*)tBack.pData)->nFormat = nFormat;
        ((UpdateTexture_1409C1430*)tBack.pData)->nRank = g_000000014165B130[nFormat + 1].nRank;
        ((UpdateTexture_1409C1430*)tBack.pData)->nRowDwords = g_000000014165B130[nFormat + 1].nRowDwords;
        ((UpdateTexture_1409C1430*)tBack.pData)->pSource = pSource;
        ((UpdateTexture_1409C1430*)tBack.pData)->nPitch = nPitch;
    }
}
