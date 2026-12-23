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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Light_140097E80;
void sub_0000000140098090(Light_140097E80* pLight);   // 0x0000000140098090
struct Room_1400E1090
{
    char pad00[0x40];
    Light_140097E80* pLight;                // 0x40
    char pad48[0xB0 - 0x48];
    Room_1400E1090* pNext;                  // 0xB0
};
struct Rooms_1400E1090
{
    char pad00[0x28];
    void* pData;                            // 0x28
    unsigned long long nSize;               // 0x30
    long long nCapacity;                    // 0x38
    char pad40[0x440 - 0x40];
    Room_1400E1090* pFirst;                 // 0x440
};
struct Level_1400E1090
{
    char pad00[0x78];
    Rooms_1400E1090* pRooms;                // 0x78
};
struct Event_1400E1090
{
    Level_1400E1090* pLevel;                // 0x00
    Room_1400E1090* pRoom;                  // 0x08
};
struct Table_14028B520;
Table_14028B520* sub_000000014028B520();   // 0x000000014028B520
void sub_00000001415B2EF0();   // 0x00000001415B2EF0
struct Initializer_1400E1090
{
    Initializer_1400E1090()
    {
        sub_000000014028B520();
        atexit(sub_00000001415B2EF0);
    }
};
extern char g_0000000141F8D558[];   // 0x0000000141F8D558
void Notify(char* pTarget, const void* pEvent);   // 0x00000001400780C0
inline char* GetWatchers_1400E1090()
{
    static Initializer_1400E1090 s_tInit;
    return g_0000000141F8D558;
}
struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E11EB0;   // 0x0000000141E11EB0
extern _RTL_SRWLOCK g_0000000141E11F48;   // 0x0000000141E11F48
// iblis: differs the same type, named here once for the three locks
extern sub_0000000140BC7BB0_Object g_0000000141E11F50;   // 0x0000000141E11F50
extern _RTL_SRWLOCK g_0000000141E11FE8;   // 0x0000000141E11FE8

// 0x00000001400E1090
void sub_00000001400E1090(Level_1400E1090* pLevel)
{
    D2_ASSERT(pLevel && pLevel->pRooms);
    Rooms_1400E1090* pRooms = pLevel->pRooms;
    pRooms->nSize = 0;
    for (Room_1400E1090* pRoom = pRooms->pFirst; pRoom;)
    {
        Room_1400E1090* pNext = pRoom->pNext;
        char* pWatchers = GetWatchers_1400E1090();
        Event_1400E1090 tEvent = { pLevel, pRoom };
        Notify(pWatchers, &tEvent);
        if (pRoom->pLight)
            sub_0000000140098090(pRoom->pLight);
        AcquireSRWLockExclusive(&g_0000000141E11F48);
        sub_0000000140BC8180(&g_0000000141E11EB0, reinterpret_cast<char*>(pRoom));
        ReleaseSRWLockExclusive(&g_0000000141E11F48);
        pRoom = pNext;
    }
    if (pRooms->nCapacity >= 0)
    {
        void* p = pRooms->pData;
        sub_0000000140BB4BD0()->Free(p);
        pRooms->pData = nullptr;
    }
    AcquireSRWLockExclusive(&g_0000000141E11FE8);
    sub_0000000140BC8180(&g_0000000141E11F50, reinterpret_cast<char*>(pRooms));
    ReleaseSRWLockExclusive(&g_0000000141E11FE8);
}
