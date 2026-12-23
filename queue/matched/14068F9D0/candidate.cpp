struct Widget;
struct UI;
struct Array_1402CA6E0;
struct Entry_1402C9FC0;

// The panel manager: hands out panels by name, making them on first use.
struct Owner_14068F9D0
{
    unsigned char aUnknown00[0x88];
    unsigned char tList[8];                 // 0x88

    Widget* FindOrCreate(const char* szName);
};

Widget* sub_000000014068FC60(UI* pManager, const char* szName);   // 0x000000014068FC60
Widget* sub_000000014068EFF0(UI* pManager, const char* szName);   // 0x000000014068EFF0
void sub_00000001402CA6E0(Array_1402CA6E0* pArray, void* const& pValue);   // 0x00000001402CA6E0

static __forceinline void AddPanel(unsigned char* pList, Widget** ppPanel)
{
    sub_00000001402CA6E0(reinterpret_cast<Array_1402CA6E0*>(pList), *(void*const*)(reinterpret_cast<Entry_1402C9FC0* const*>(ppPanel)));
}

// Finds the panel with the name, or creates one and adds it to the list at +0x88.
// 0x000000014068F9D0
Widget* Owner_14068F9D0::FindOrCreate(const char* szName)
{
    Widget* pResult = nullptr;
    if (szName)
    {
        pResult = sub_000000014068FC60(reinterpret_cast<UI*>(this), szName);
        if (!pResult)
        {
            Widget* pCreated = sub_000000014068EFF0(reinterpret_cast<UI*>(this), szName);
            if (pCreated)
                AddPanel(tList, &pCreated);
            pResult = pCreated;
        }
    }
    return pResult;
}
