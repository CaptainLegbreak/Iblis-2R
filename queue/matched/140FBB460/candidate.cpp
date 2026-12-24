struct sub_0000000140FBB460_Value
{
    char aBytes[16];

    sub_0000000140FBB460_Value(int nUnused);
};

typedef sub_0000000140FBB460_Value (*sub_0000000140FBB460_Getter)(void* pSource);

// 0x0000000140FBB460
void sub_0000000140FBB460(void** ppSource, void* pUnused, sub_0000000140FBB460_Getter pfnGet, sub_0000000140FBB460_Value* pOut)
{
    *pOut = pfnGet(*ppSource);
}
