// Builds, once, the list of system cursors for the move (size-all) cursor: one handle, loaded from the system, with no current
// entry chosen yet.
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));
struct HINSTANCE__;
struct HICON__;
extern "C" __declspec(dllimport) HICON__* __stdcall LoadCursorW(HINSTANCE__* hInstance, const wchar_t* lpCursorName);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void* (*AllocateFn_140045A90)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140045A90 { void* pSlot0; AllocateFn_140045A90 pfnAllocate; };

void sub_000000014152FC90();   // 0x000000014152FC90
// iblis: differs the list's exit-time destructor; registered by hand as the image does

struct CursorList_140045A90
{
    HICON__** pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    int nCurrent;                           // 0x18

    explicit CursorList_140045A90(HICON__* hCursor) : pData(nullptr), nSize(0), nCapacity(0)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocateFn_140045A90 pfnAllocate = (*(AllocatorVtbl_140045A90**)pAllocator)->pfnAllocate;
        pData = (HICON__**)pfnAllocate(pAllocator, sizeof(HICON__*), 16);
        nCapacity = 1;
        pData[0] = hCursor;
        nSize = 1;
        nCurrent = -1;
        atexit(sub_000000014152FC90);
    }
};

// 0x0000000140045A90
void sub_0000000140045A90()
{
    static CursorList_140045A90 s_tCursors(LoadCursorW(nullptr, (const wchar_t*)(unsigned long long)32646));   // IDC_SIZEALL
}
