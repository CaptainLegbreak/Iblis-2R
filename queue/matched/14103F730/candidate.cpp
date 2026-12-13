struct sub_000000014103F730_Value
{
    char aBytes[16];

    sub_000000014103F730_Value(int nUnused);
};

typedef sub_000000014103F730_Value (*sub_000000014103F730_Getter)(void* pSource);

// 0x000000014103F730
void sub_000000014103F730(void** ppSource, void* pUnused, sub_000000014103F730_Getter pfnGet, sub_000000014103F730_Value* pOut)
{
    *pOut = pfnGet(*ppSource);
}
