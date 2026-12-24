// iblis: tls:exe
#include "D2Assert.h"
// Frees a level's set of lights: tells the watchers of each light, frees its shadow and gives it back to the pool,
// then the set itself.
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Light_140087830;
void sub_0000000140087A40(Light_140087830* pLight);   // 0x0000000140087A40
struct Room_1400C9960
{
    char pad00[0x40];
    Light_140087830* pLight;                // 0x40
    char pad48[0xB0 - 0x48];
    Room_1400C9960* pNext;                  // 0xB0
};
struct Rooms_1400C9960
{
    char pad00[0x28];
    void* pData;                            // 0x28
    unsigned long long nSize;               // 0x30
    long long nCapacity;                    // 0x38
    char pad40[0x440 - 0x40];
    Room_1400C9960* pFirst;                 // 0x440
};
struct Level_1400C9960
{
    char pad00[0x78];
    Rooms_1400C9960* pRooms;                // 0x78
};
struct Event_1400C9960
{
    Level_1400C9960* pLevel;                // 0x00
    Room_1400C9960* pRoom;                  // 0x08
};
struct Table_1402444F0;
Table_1402444F0* sub_00000001402444F0();   // 0x00000001402444F0
void sub_0000000141524770();   // 0x0000000141524770
struct Initializer_1400C9960
{
    Initializer_1400C9960()
    {
        sub_00000001402444F0();
        atexit(sub_0000000141524770);
    }
};
extern char g_0000000141E9E148[];   // 0x0000000141E9E148
void Notify(char* pTarget, const void* pEvent);   // 0x000000014006E4A0
inline char* GetWatchers_1400C9960()
{
    static Initializer_1400C9960 s_tInit;
    return g_0000000141E9E148;
}
struct sub_0000000140B4D810_Object;
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D22C70;   // 0x0000000141D22C70
extern _RTL_SRWLOCK g_0000000141D22D08;   // 0x0000000141D22D08
// iblis: differs the same type, named here once for the three locks
extern sub_0000000140B4D810_Object g_0000000141D22D10;   // 0x0000000141D22D10
extern _RTL_SRWLOCK g_0000000141D22DA8;   // 0x0000000141D22DA8

// 0x00000001400C9960
void sub_00000001400C9960(Level_1400C9960* pLevel)
{
    D2_ASSERT(pLevel && pLevel->pRooms);
    Rooms_1400C9960* pRooms = pLevel->pRooms;
    pRooms->nSize = 0;
    for (Room_1400C9960* pRoom = pRooms->pFirst; pRoom;)
    {
        Room_1400C9960* pNext = pRoom->pNext;
        char* pWatchers = GetWatchers_1400C9960();
        Event_1400C9960 tEvent = { pLevel, pRoom };
        Notify(pWatchers, &tEvent);
        if (pRoom->pLight)
            sub_0000000140087A40(pRoom->pLight);
        AcquireSRWLockExclusive(&g_0000000141D22D08);
        sub_0000000140B4DDE0(&g_0000000141D22C70, reinterpret_cast<char*>(pRoom));
        ReleaseSRWLockExclusive(&g_0000000141D22D08);
        pRoom = pNext;
    }
    if (pRooms->nCapacity >= 0)
    {
        void* p = pRooms->pData;
        sub_0000000140B3AC60()->Free(p);
        pRooms->pData = nullptr;
    }
    AcquireSRWLockExclusive(&g_0000000141D22DA8);
    sub_0000000140B4DDE0(&g_0000000141D22D10, reinterpret_cast<char*>(pRooms));
    ReleaseSRWLockExclusive(&g_0000000141D22DA8);
}
