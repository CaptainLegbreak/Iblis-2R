struct Object_14143ADD0;
void* sub_000000014143AC00(void* p0, void* p1, void* p2, bool b3);   // 0x000000014143AC00
bool sub_000000014143E200(void* p0, void* hItem, void* p1, void* p2);   // 0x000000014143E200
bool sub_000000014143E4C0(void* p0, void* hItem, void* p1);   // 0x000000014143E4C0
extern "C" __declspec(dllimport) void __stdcall CloseHandle(void* hObject);

struct Source_14143ADD0
{
    void* p00;
    void* p08;   // 0x08
};

// Opens the item, tries the first handler when the source has data, falls back to the second when allowed, then
// closes the item.
// 0x000000014143ADD0
bool sub_000000014143ADD0(void* p0, void* p1, Source_14143ADD0* pSource, bool bFallback)
{
    void* hItem = sub_000000014143AC00(p0, p1, pSource, bFallback);
    if (!hItem)
        return false;
    bool bResult = false;
    if (pSource->p08)
        bResult = sub_000000014143E200(p0, hItem, p1, pSource);
    if (!bResult && bFallback)
        bResult = sub_000000014143E4C0(p0, hItem, p1);
    CloseHandle(hItem);
    return bResult;
}
