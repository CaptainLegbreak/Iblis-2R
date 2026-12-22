struct Widget;
struct WidgetEvent { unsigned long long id; };
struct D2Object140D33A80Strc;
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x1400649B0
void sub_00000001406678E0(Widget*, void*); // 0x1406678E0
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
void sub_000000014019FA50(Widget* pPanel, WidgetEvent* pEvent, Widget* pTarget, bool bAttached); // 0x000000014019FA50

// Monster health panel: on the health event, updates the target-attached and screen-anchored parts (or the panel
// itself when it has neither); other events go to the default handler.
// 0x000000014019F980
void sub_000000014019F980(Widget* pPanel, WidgetEvent* pEvent)
{
    if (pEvent->id == sub_00000001400649B0("onsterHealth", 0xaf64004c860229b8ull))
    {
        Widget* pAttached = (Widget*)((void*)UI_FindDescendantByName((Object_0000000140667550*)((D2Object140D33A80Strc*)pPanel), "TargetAttached"));
        if (pAttached)
            sub_000000014019FA50(pPanel, pEvent, pAttached, true);
        Widget* pAnchored = (Widget*)((void*)UI_FindDescendantByName((Object_0000000140667550*)((D2Object140D33A80Strc*)pPanel), "ScreenAnchored"));
        if (pAnchored)
            sub_000000014019FA50(pPanel, pEvent, pAnchored, false);
        if (!pAttached && !pAnchored)
            sub_000000014019FA50(pPanel, pEvent, pPanel, true);
        return;
    }
    sub_00000001406678E0(pPanel, pEvent);
}
