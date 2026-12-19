struct List_14005ECB0;
// Exit-time destructor of a global object: shuts it down, then its members in reverse order: a handle, an
// object with an out-of-line destructor, and a buffer freed through the default allocator when it owns memory.
typedef void* HANDLE;
typedef int BOOL;
extern "C" __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE hObject);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_1415AD2C0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Buffer_1415AD2C0
{
    void* pData;                // 0x00
    long long nSize;            // 0x08
    long long nCapacity;        // 0x10
    ~Buffer_1415AD2C0()
    {
        if (nCapacity >= 0)
            FreeMemory_1415AD2C0(pData);
    }
};

struct Member_1415AD2C0
{
    char aData[0x28];
};
void sub_000000014005ECB0(List_14005ECB0* pList);   // 0x000000014005ECB0

struct Handle_1415AD2C0
{
    HANDLE hHandle;
    ~Handle_1415AD2C0()
    {
        if (hHandle != (HANDLE)-1)
        {
            CloseHandle(hHandle);
            hHandle = (HANDLE)-1;
        }
    }
};

struct Object_1415AD2C0;
void sub_000000014005D530(Object_1415AD2C0* pObject);   // 0x000000014005D530

struct Object_1415AD2C0
{
    Buffer_1415AD2C0 tBuffer;            // 0x000
    char unk0x018[0x310];
    struct MemberHolder
    {
        Member_1415AD2C0 tMember;
        ~MemberHolder() { sub_000000014005ECB0(reinterpret_cast<List_14005ECB0*>(&tMember)); }
    } tMember;                           // 0x328
    Handle_1415AD2C0 tHandle;            // 0x350
    ~Object_1415AD2C0() { sub_000000014005D530(this); }
};
extern Object_1415AD2C0 g_0000000141D67E50;   // 0x0000000141D67E50

// 0x00000001415AD2C0
void sub_00000001415AD2C0()
{
    g_0000000141D67E50.~Object_1415AD2C0();
}
