struct Object_1413ABFA0;
void* sub_00000001413ABDD0(void* p0, void* p1, void* p2, bool b3);   // 0x00000001413ABDD0
bool sub_00000001413AF370(void* p0, void* hItem, void* p1, void* p2);   // 0x00000001413AF370
bool sub_00000001413AF630(void* p0, void* hItem, void* p1);   // 0x00000001413AF630
extern "C" __declspec(dllimport) void __stdcall CloseHandle(void* hObject);

struct Source_1413ABFA0
{
    void* p00;
    void* p08;   // 0x08
};

// Opens the item, tries the first handler when the source has data, falls back to the second when allowed, then
// closes the item.
// 0x00000001413ABFA0
bool sub_00000001413ABFA0(void* p0, void* p1, Source_1413ABFA0* pSource, bool bFallback)
{
    void* hItem = sub_00000001413ABDD0(p0, p1, pSource, bFallback);
    if (!hItem)
        return false;
    bool bResult = false;
    if (pSource->p08)
        bResult = sub_00000001413AF370(p0, hItem, p1, pSource);
    if (!bResult && bFallback)
        bResult = sub_00000001413AF630(p0, hItem, p1);
    CloseHandle(hItem);
    return bResult;
}
