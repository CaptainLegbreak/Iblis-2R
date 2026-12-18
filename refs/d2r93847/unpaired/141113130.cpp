// Passes what 0x141A66D70 returns for the object and the int argument to 0x141A66F80 (tail call).

void* sub_0000000141A66D70(void* pObject);   // 0x0000000141A66D70
int sub_0000000141A66F80(void* pValue, int nValue);   // 0x0000000141A66F80

// 0x0000000141113130
int sub_0000000141113130(void* pObject, int nValue)
{
    return sub_0000000141A66F80(sub_0000000141A66D70(pObject), nValue);
}
