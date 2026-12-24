struct Widget;
struct WidgetEvent { unsigned long long id; };
struct D2Object140CB0CD0Strc;
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x14005FAB0
void sub_00000001405F7FA0(Widget*, void*); // 0x1405F7FA0
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
void sub_0000000140164550(Widget* pPanel, WidgetEvent* pEvent, Widget* pTarget, bool bAttached); // 0x0000000140164550

// Monster health panel: on the health event, updates the target-attached and screen-anchored parts (or the panel
// itself when it has neither); other events go to the default handler.
// 0x0000000140164480
void sub_0000000140164480(Widget* pPanel, WidgetEvent* pEvent)
{
    if (pEvent->id == sub_000000014005FAB0("onsterHealth", 0xaf64004c860229b8ull))
    {
        Widget* pAttached = (Widget*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)((D2Object140CB0CD0Strc*)pPanel), "TargetAttached"));
        if (pAttached)
            sub_0000000140164550(pPanel, pEvent, pAttached, true);
        Widget* pAnchored = (Widget*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)((D2Object140CB0CD0Strc*)pPanel), "ScreenAnchored"));
        if (pAnchored)
            sub_0000000140164550(pPanel, pEvent, pAnchored, false);
        if (!pAttached && !pAnchored)
            sub_0000000140164550(pPanel, pEvent, pPanel, true);
        return;
    }
    sub_00000001405F7FA0(pPanel, pEvent);
}
