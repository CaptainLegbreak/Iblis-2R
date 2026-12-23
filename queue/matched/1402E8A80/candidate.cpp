// iblis: tls:exe
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator_140BB4BD0 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x000000014064AC10
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) override;   // 0x0000000140BB4A70
    void Slot2() override;   // 0x0000000140BB4AB0
    void Slot3() override;   // 0x0000000140BB4B20
    void Free(void* pMemory) override;   // 0x0000000140BB4B60
    virtual void Slot5();   // 0x0000000140BB4BA0
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler lays the block behind the guard out at the end, where the retail build's profile kept it in place.
// The footer stands in a namespace here, because under both plain names the compiler takes that block for one that hardly
// ever runs and moves it to the end.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern IAllocator_415AEB00* g_0000000142093220;   // 0x0000000142093220
extern int g_0000000142093228;   // 0x0000000142093228
extern DefaultAllocator_140BB4BD0 g_0000000142093230;   // 0x0000000142093230

// The body of 0x140BB4BD0, which the link built into this function: the process allocator, made on first use.
__forceinline IAllocator_415AEB00* GetAllocator()
{
    if (g_0000000142093228 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142093228);
        if (g_0000000142093228 == -1)
        {
            g_0000000142093220 = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
            crt::_Init_thread_footer(&g_0000000142093228);
        }
    }
    return g_0000000142093220;
}

struct PresetUnit
{
    char unk0x00[0x10];
    PresetUnit* pNext;                // 0x10
};
void sub_00000001402E8EA0(PresetUnit* pPresetUnit);   // 0x00000001402E8EA0

struct D2DrlgFileStrc
{
    char unk0x00[8];
    void* pDS1File;                         // 0x08
    char unk0x10[0x18];
    void* pWallLayer[4];                    // 0x28
    void* pOrientationLayer[4];             // 0x48
    void* pFloorLayer[2];                   // 0x68
    void* pShadowLayer;                     // 0x78
    char unk0x80[0x10];
    void* pSubstGroups;                     // 0x90
    PresetUnit* pPresetUnit;          // 0x98
};

// Frees a level file's layers, its DS1 data, its substitution groups and its preset units, then the file.
// 0x00000001402E8A80
void DRLGPRESET_FreeDrlgFileData(D2DrlgFileStrc* pDrlgFile)
{
    for (void* pLayer : pDrlgFile->pWallLayer)
    {
        if (pLayer)
        {
            GetAllocator()->Free(pLayer);
        }
    }

    for (void* pLayer : pDrlgFile->pOrientationLayer)
    {
        if (pLayer)
        {
            GetAllocator()->Free(pLayer);
        }
    }

    for (void* pLayer : pDrlgFile->pFloorLayer)
    {
        if (pLayer)
        {
            GetAllocator()->Free(pLayer);
        }
    }

    if (pDrlgFile->pShadowLayer)
    {
        GetAllocator()->Free(pDrlgFile->pShadowLayer);
    }

    if (pDrlgFile->pDS1File)
    {
        GetAllocator()->Free(pDrlgFile->pDS1File);
    }

    if (pDrlgFile->pSubstGroups)
    {
        GetAllocator()->Free(pDrlgFile->pSubstGroups);
    }

    PresetUnit* pNext = pDrlgFile->pPresetUnit;
    while (pNext)
    {
        PresetUnit* pPresetUnit = pNext;
        pNext = pPresetUnit->pNext;
        sub_00000001402E8EA0(pPresetUnit);
    }

    GetAllocator()->Free(pDrlgFile);
}
