// The Debug build's source for this function (Iblis-2R-Debug 0x1437D9550) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1437D9430 {
extern "C" __declspec(dllimport) int __stdcall GetModuleHandleExW(unsigned long dwFlags, const wchar_t* szModuleName, void** phModule);
extern wchar_t g_00000001416873AC[];   // 0x00000001416873AC

static __forceinline void* sub_00000001437D9430()
{
    void* hModule = nullptr;
    GetModuleHandleExW(6, reinterpret_cast<const wchar_t*>(((unsigned char*)g_00000001416873AC)), &hModule);
    return hModule;
}

}
struct MSGSRC;
struct Object_1437D9550_1;
struct Object_1437D9550_1
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};
struct MSGSRC
{
    unsigned short facility;                // 0x00
    char _unk0x02[0x6];
    void* module;                           // 0x08
    void* next;                             // 0x10
};

static __forceinline void* sub_00000001437D9430() { return (void*)dbg_1437D9430::sub_00000001437D9430(); }
class SErrStatic
{
public:
    static void* Get();   // 0x0000000140B578A0
};
extern "C" __declspec(dllimport) void* GetProcessHeap();
extern "C" __declspec(dllimport) void* HeapAlloc(void*, int, int);

// 0x0000000140B57A30
void sub_0000000140B57A30(unsigned short facility)
{
    MSGSRC** nextptr = (MSGSRC**)(&((Object_1437D9550_1*)SErrStatic::Get())->n08);
    while (*nextptr)
    {
        nextptr = (MSGSRC**)(&(*nextptr)->next);
    }
    *nextptr = (MSGSRC*)HeapAlloc(GetProcessHeap(), 4, 24);
    (*nextptr)->facility = facility;
    void* pLocal2 = sub_00000001437D9430();
    (*nextptr)->module = pLocal2;
    (*nextptr)->next = nullptr;
}
