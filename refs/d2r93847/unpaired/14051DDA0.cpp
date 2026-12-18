// True when 0x140438660 reports false for the int the second argument points to.

bool sub_0000000140438660(int nValue);   // 0x0000000140438660

// 0x000000014051DDA0
bool sub_000000014051DDA0(void* pContext, const int* pValue)
{
    return !sub_0000000140438660(*pValue);
}
