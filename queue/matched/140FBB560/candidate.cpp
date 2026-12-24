struct sub_0000000140FBB560_Value
{
    char aBytes[8];

    sub_0000000140FBB560_Value(int nUnused);
};

typedef sub_0000000140FBB560_Value (*sub_0000000140FBB560_Getter)(void* pSource);

// 0x0000000140FBB560
void sub_0000000140FBB560(void** ppSource, void* pUnused, sub_0000000140FBB560_Getter pfnGet, sub_0000000140FBB560_Value* pOut)
{
    *pOut = pfnGet(*ppSource);
}
