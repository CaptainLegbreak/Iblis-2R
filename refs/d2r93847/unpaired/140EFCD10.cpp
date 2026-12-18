// Sort predicate: true when the first entry's name (+0x2028) orders before the second's.

struct D2WidgetNameStrc;

struct sub_0000000140EFCD10_Entry
{
    char _unk0x0000[0x2028];
    D2WidgetNameStrc* pName;                         // +0x2028
};

int sub_00000001412277A0(D2WidgetNameStrc* pName, const char* szName);   // 0x00000001412277A0

// 0x0000000140EFCD10
bool sub_0000000140EFCD10(sub_0000000140EFCD10_Entry* pLeft, sub_0000000140EFCD10_Entry* pRight)
{
    return sub_00000001412277A0(pLeft->pName, (const char*)pRight->pName) < 0;
}
