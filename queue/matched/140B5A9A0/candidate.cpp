// The Debug build's source for this function (Iblis-2R-Debug 0x1437EE150) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

extern "C" __declspec(dllimport) int __stdcall ReadProcessMemory(void*, void*, void*, void*, void*);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
struct Object_1437EE150;
struct Object_1437EE150_1;
struct Object_1437EE150_2;
struct Object_1437EE150
{
    unsigned char n00;                  // 0x00
};
struct Object_1437EE150_1
{
    int n00;                            // 0x00
    int _unk0x04;
};
struct Object_1437EE150_2
{
    int n00;                            // 0x00
};

// 0x0000000140B5A9A0
int sub_0000000140B5A9A0(void* pArg2, void* qwBaseAddress, void* lpBuffer, unsigned int nSize, Object_1437EE150_2* lpNumberOfBytesRead)
{
    Object_1437EE150_1 bytesRead;
    if (!ReadProcessMemory(GetCurrentProcess(), qwBaseAddress, lpBuffer, &((Object_1437EE150*)((unsigned long long)nSize))->n00, &bytesRead))
    {
        return 0;
    }
    lpNumberOfBytesRead->n00 = bytesRead.n00;
    return 1;
}
