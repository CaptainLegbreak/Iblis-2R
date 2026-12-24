#include <new>

struct Allocator_14094E7E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern Allocator_14094E7E0* g_0000000141E36910;   // 0x0000000141E36910

void sub_00000001408BAAB0(void* p);   // 0x00000001408BAAB0

struct FormatInfo_140EE7300
{
    char pad00[0x10];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern const FormatInfo_140EE7300 g_0000000141579390[];   // 0x0000000141579390

// One recorded command: its free function and its data.
struct Command_14094E7E0
{
    void (*pfnFree)(void* p);               // 0x00
    void* pData;                            // 0x08
};

struct CommandList_14094E7E0
{
    Command_14094E7E0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    bool Grow(unsigned long long nRequired, int nSlack);   // 0x0000000140952630
    Command_14094E7E0& Back() { return pData[nSize - 1]; }
    void Push(void (*pfnFree)(void*), void* pItem)
    {
        if (nSize == nCapacity && !Grow(nCapacity + 1, 10) && !Grow(nCapacity + 1, 1))
        {
            pfnFree(pItem);
            return;
        }
        Command_14094E7E0& tCommand = pData[nSize];
        tCommand.pfnFree = pfnFree;
        tCommand.pData = pItem;
        ++nSize;
    }
};

// The data of a texture-update command.
struct UpdateTexture_14094E7E0
{
    int nMip;                               // 0x00
    int nFormat;                            // 0x04
    unsigned int nRank;                     // 0x08
    unsigned int nRowDwords;                // 0x0C
    unsigned long long n10;                 // 0x10
    int n18;                                // 0x18
    int nPitch;                             // 0x1C
    void* pSource;                          // 0x20

    UpdateTexture_14094E7E0() : nMip(0), nRank(0), nRowDwords(0), n10(0), n18(0), nPitch(0), pSource(nullptr) {}
};

struct Recorder_14094E7E0
{
    char pad00[0x80];
    CommandList_14094E7E0 tCommands;        // 0x80
};

// Records a texture update command: allocates its data from the renderer's allocator, queues it (freeing it when the
// queue cannot grow) and fills it in once it is queued.
// 0x000000014094E7E0
void sub_000000014094E7E0(Recorder_14094E7E0* pRecorder, void* pUnused, void* pSource, int nMip, int nFormat, int nPitch)
{
    void* pMemory = g_0000000141E36910->Alloc(sizeof(UpdateTexture_14094E7E0), 8);
    if (!pMemory)
        return;
    UpdateTexture_14094E7E0* pCommand = new (pMemory) UpdateTexture_14094E7E0();
    CommandList_14094E7E0& tCommands = pRecorder->tCommands;
    unsigned long long nOld = tCommands.nSize;
    tCommands.Push(sub_00000001408BAAB0, pCommand);
    if (tCommands.nSize > nOld)
    {
        Command_14094E7E0& tBack = tCommands.Back();
        ((UpdateTexture_14094E7E0*)tBack.pData)->nMip = nMip;
        ((UpdateTexture_14094E7E0*)tBack.pData)->nFormat = nFormat;
        ((UpdateTexture_14094E7E0*)tBack.pData)->nRank = g_0000000141579390[nFormat + 1].nRank;
        ((UpdateTexture_14094E7E0*)tBack.pData)->nRowDwords = g_0000000141579390[nFormat + 1].nRowDwords;
        ((UpdateTexture_14094E7E0*)tBack.pData)->pSource = pSource;
        ((UpdateTexture_14094E7E0*)tBack.pData)->nPitch = nPitch;
    }
}
