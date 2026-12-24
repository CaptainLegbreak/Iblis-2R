struct List_14005EB90;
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_14151EBD0(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Buffer_14151EBD0
{
    void* pData;                // 0x00
    long long nSize;            // 0x08
    long long nCapacity;        // 0x10
    ~Buffer_14151EBD0()
    {
        if (nCapacity >= 0)
            FreeMemory_14151EBD0(pData);
    }
};

struct Member_14151EBD0
{
    char aData[0x28];
};
void sub_000000014005EB90(List_14005EB90* pList);   // 0x000000014005EB90

struct Handle_14151EBD0
{
    HANDLE hHandle;
    ~Handle_14151EBD0()
    {
        if (hHandle != (HANDLE)-1)
        {
            CloseHandle(hHandle);
            hHandle = (HANDLE)-1;
        }
    }
};

struct Object_14151EBD0;
void sub_000000014005D510(Object_14151EBD0* pObject);   // 0x000000014005D510

struct Object_14151EBD0
{
    Buffer_14151EBD0 tBuffer;            // 0x000
    char unk0x018[0x310];
    struct MemberHolder
    {
        Member_14151EBD0 tMember;
        ~MemberHolder() { sub_000000014005EB90(reinterpret_cast<List_14005EB90*>(&tMember)); }
    } tMember;                           // 0x328
    Handle_14151EBD0 tHandle;            // 0x350
    ~Object_14151EBD0() { sub_000000014005D510(this); }
};
extern Object_14151EBD0 g_0000000141C78C40;   // 0x0000000141C78C40

// 0x000000014151EBD0
void sub_000000014151EBD0()
{
    g_0000000141C78C40.~Object_14151EBD0();
}
