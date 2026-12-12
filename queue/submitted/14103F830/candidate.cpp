struct sub_000000014103F830_Value
{
    char aBytes[8];

    sub_000000014103F830_Value(int nUnused);
};

typedef sub_000000014103F830_Value (*sub_000000014103F830_Getter)(void* pSource);

// 0x000000014103F830
void sub_000000014103F830(void** ppSource, void* pUnused, sub_000000014103F830_Getter pfnGet, sub_000000014103F830_Value* pOut)
{
    *pOut = pfnGet(*ppSource);
}
