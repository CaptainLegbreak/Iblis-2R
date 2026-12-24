// iblis: std:c++17

int sub_0000000140AACD40(void* pObject, int* pValue);   // 0x0000000140AACD40

// 0x0000000140AACEE0
int sub_0000000140AACEE0(void* pObject, int* pValue)
{
    struct Box { int v; void* p; };
    Box b;
    b.v = *pValue;
    if (sub_0000000140AACD40(pObject, &b.v))
    {
        return 0;
    }
    *pValue = b.v;
    return 1;
}
