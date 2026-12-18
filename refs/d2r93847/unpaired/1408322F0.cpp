// Sort predicate: true when the first entry's name (+0x10) orders before the second's.

struct D2WidgetNameStrc;

struct sub_00000001408322F0_Entry
{
    char _unk0x00[0x10];
    char szName[0x10];                               // +0x10
};

int sub_00000001412277A0(D2WidgetNameStrc* pName, const char* szName);   // 0x00000001412277A0

// 0x00000001408322F0
bool sub_00000001408322F0(void* pContext, sub_00000001408322F0_Entry* pLeft, sub_00000001408322F0_Entry* pRight)
{
    return sub_00000001412277A0((D2WidgetNameStrc*)pLeft->szName, pRight->szName) < 0;
}
