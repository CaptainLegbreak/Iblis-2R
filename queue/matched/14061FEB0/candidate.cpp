struct Widget;
struct UI;
struct Array_1402811F0;
struct Entry_140280AE0;

// The panel manager: hands out panels by name, making them on first use.
struct Owner_14061FEB0
{
    unsigned char aUnknown00[0x88];
    unsigned char tList[8];                 // 0x88

    Widget* FindOrCreate(const char* szName);
};

Widget* sub_0000000140620140(UI* pManager, const char* szName);   // 0x0000000140620140
Widget* sub_000000014061F4E0(UI* pManager, const char* szName);   // 0x000000014061F4E0
void sub_00000001402811F0(Array_1402811F0* pArray, void* const& pValue);   // 0x00000001402811F0

static __forceinline void AddPanel(unsigned char* pList, Widget** ppPanel)
{
    sub_00000001402811F0(reinterpret_cast<Array_1402811F0*>(pList), *(void*const*)(reinterpret_cast<Entry_140280AE0* const*>(ppPanel)));
}

// Finds the panel with the name, or creates one and adds it to the list at +0x88.
// 0x000000014061FEB0
Widget* Owner_14061FEB0::FindOrCreate(const char* szName)
{
    Widget* pResult = nullptr;
    if (szName)
    {
        pResult = sub_0000000140620140(reinterpret_cast<UI*>(this), szName);
        if (!pResult)
        {
            Widget* pCreated = sub_000000014061F4E0(reinterpret_cast<UI*>(this), szName);
            if (pCreated)
                AddPanel(tList, &pCreated);
            pResult = pCreated;
        }
    }
    return pResult;
}
