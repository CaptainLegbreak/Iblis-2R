#include <memory>

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Target_1407CC450;

// A lock, the reference count that keeps it alive, and the target it guards.
struct Handle_1407CC450
{
    _RTL_CRITICAL_SECTION* pLock;   // 0x00
    std::_Ref_count_base* pRep;     // 0x08
    Target_1407CC450* pTarget;      // 0x10

    ~Handle_1407CC450()
    {
        if (pRep)
            pRep->_Decref();
    }
};

// What the settings callback sees: the value to store and the locked handle.
struct SettingsArgs_1407CC450
{
    int* pValue;
    Handle_1407CC450* pHandle;
};

extern char g_0000000141EF7037;   // 0x0000000141EF7037

void* sub_00000001407CA910();   // 0x00000001407CA910
Handle_1407CC450* sub_00000001407CB8B0(void* pObject, Handle_1407CC450* pResult, int nIndex, const char* szName);   // 0x00000001407CB8B0
void sub_0000000140090F10(Handle_1407CC450* pUnused, Handle_1407CC450* pHandle);   // 0x0000000140090F10
void sub_00000001407CC510(SettingsArgs_1407CC450* pArgs, Target_1407CC450* pTarget);   // 0x00000001407CC510

// Stores a value in the "Settings" section under its lock; false when the settings are not available.
// 0x00000001407CC450
bool sub_00000001407CC450(int nValue)
{
    if (!g_0000000141EF7037)
        return false;

    Handle_1407CC450 tHandle;
    sub_00000001407CB8B0(sub_00000001407CA910(), &tHandle, 0, "Settings");
    SettingsArgs_1407CC450 tArgs = { &nValue, &tHandle };
    sub_0000000140090F10(&tHandle, &tHandle);
    sub_00000001407CC510(&tArgs, tHandle.pTarget);
    LeaveCriticalSection(tHandle.pLock);
    return true;
}
