typedef void* HANDLE;
typedef int BOOL;
extern "C" __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE hObject);

struct Obj_140793730 { char pad[0x28]; HANDLE hFile; void Close(); };

// 0x0000000140793730
void Obj_140793730::Close()
{
    if (hFile != (HANDLE)-1)
    {
        CloseHandle(hFile);
        hFile = (HANDLE)-1;
    }
}
