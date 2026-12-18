// Unloads the held module (FreeLibrary) and clears it; true when there was none or the unload succeeded.
// Written from the disassembly.

extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* hModule);

struct sub_0000000140B40810_Object
{
    void* hModule;                                   // +0x00
};

// 0x0000000140B40810
bool sub_0000000140B40810(sub_0000000140B40810_Object* pObject)
{
    if (!pObject->hModule)
        return true;
    const int bResult = FreeLibrary(pObject->hModule);
    pObject->hModule = nullptr;
    return bResult != 0;
}
