// 0x0000000140855760  D2UI\src\Widget.cpp
// D2R-only (widget UI): Widget::DeleteChildren (named by its profiler site, Widget.cpp line 207): clears the
// children (the blz::vector of blz::unique_ptr at +0x58, as in 0x140854DE0): destroys the range through
// 0x1408546A0 and sets the size to 0. Profiler scope as in 0x14073E560.
extern "C" unsigned __int64 __rdtsc();
#pragma intrinsic(__rdtsc)


struct ProfilerSite
{
    const char* szSignature;                         // +0x00
    const char* szFunction;                          // +0x08
    const char* szFile;                              // +0x10
    int nLine;                                       // +0x18
};

#pragma pack(push, 1)
struct ProfilerEvent
{
    unsigned char nType;                             // +0x00
    unsigned long long nTicks;                       // +0x01
    const ProfilerSite* pSite;                       // +0x09
    char _unk0x11[0xF];
};
#pragma pack(pop)

struct ProfilerBuffer
{
    char _unk0x00[0x28];
    unsigned long long nCount;                       // +0x28
    char _unk0x30[0x18];
    ProfilerEvent* pEvents;                          // +0x48
};

extern "C" char __iso_volatile_load8(const volatile char*);
extern "C" __int64 __iso_volatile_load64(const volatile __int64*);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(__iso_volatile_load8)
#pragma intrinsic(__iso_volatile_load64)
#pragma intrinsic(_ReadWriteBarrier)

struct AtomicBool
{
    bool bValue;

    bool load() const
    {
        char nByte = __iso_volatile_load8(reinterpret_cast<const volatile char*>(&bValue));
        _ReadWriteBarrier();
        return reinterpret_cast<bool&>(nByte);
    }
};

struct AtomicU64
{
    unsigned long long nValue;

    unsigned long long load() const
    {
        unsigned long long nResult = __iso_volatile_load64(reinterpret_cast<const volatile __int64*>(&nValue));
        _ReadWriteBarrier();
        return nResult;
    }
};

struct ProfilerContext
{
    char _unk0x000[0x118];
    AtomicBool bEnabled;                             // +0x118
    char _unk0x119[0x7];
    AtomicU64 nFrame;                                // +0x120
};

void sub_0000000140078490(ProfilerBuffer* pBuffer, unsigned long long nCount);   // 0x0000000140078490
ProfilerContext* sub_00000001412A5A20();   // 0x00000001412A5A20
ProfilerBuffer* sub_00000001412A5D30();   // 0x00000001412A5D30

struct ProfilerScope
{
    bool bActive;
    unsigned long long nFrame;

    ProfilerScope(const ProfilerSite* pSite)
    {
        if (sub_00000001412A5A20()->bEnabled.load())
        {
            bActive = true;
            nFrame = sub_00000001412A5A20()->nFrame.load();
            ProfilerBuffer* pBuffer = sub_00000001412A5D30();
            const unsigned long long nCount = pBuffer->nCount;
            const unsigned long long nIndex = nCount & 0x7F;
            if (!nIndex)
            {
                sub_0000000140078490(pBuffer, nCount);
            }

            ProfilerEvent* pEvent = &pBuffer->pEvents[nIndex];
            pEvent->nType = 0xD;
            pEvent->nTicks = __rdtsc();
            pEvent->pSite = pSite;
            pBuffer->nCount = nCount + 1;
        }
        else
        {
            bActive = false;
        }
    }

    ~ProfilerScope()
    {
        if (bActive && sub_00000001412A5A20()->nFrame.load() == nFrame)
        {
            ProfilerBuffer* pBuffer = sub_00000001412A5D30();
            const unsigned long long nCount = pBuffer->nCount;
            const unsigned long long nIndex = nCount & 0x7F;
            if (!nIndex)
            {
                sub_0000000140078490(pBuffer, nCount);
            }

            ProfilerEvent* pEvent = &pBuffer->pEvents[nIndex];
            pEvent->nType = 0xF;
            pEvent->nTicks = __rdtsc();
            pBuffer->nCount = nCount + 1;
        }
    }
};

typedef unsigned long long Size;

struct D2WidgetStrc;

template <typename T>
struct WidgetUniquePtr
{
    T* pObject;
};

struct BlzAllocatorTag
{
};

void sub_00000001408546A0(WidgetUniquePtr<D2WidgetStrc>* pBegin, WidgetUniquePtr<D2WidgetStrc>* pEnd, BlzAllocatorTag tTag);   // 0x00000001408546A0

struct D2WidgetVectorStrc
{
    WidgetUniquePtr<D2WidgetStrc>* pData;            // +0x00
    Size nSize;                                      // +0x08

    void clear()
    {
        BlzAllocatorTag tAllocator;
        sub_00000001408546A0(pData, pData + nSize, tAllocator);
        nSize = 0;
    }
};

struct Widget
{
    void* pVTable;                                   // +0x00
    char _unk0x08[0x50];
    D2WidgetVectorStrc tChildren;                    // +0x58

    void DeleteChildren();
};

// 0x0000000140855760
void Widget::DeleteChildren()
{
    static const ProfilerSite tSite = { "void __cdecl Widget::DeleteChildren(void)", "Widget::DeleteChildren", "D2UI\\src\\Widget.cpp", 207 };
    ProfilerScope tScope(&tSite);

    tChildren.clear();
}
