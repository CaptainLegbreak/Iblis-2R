// Counts one more item in the counter the context points to, and keeps going.
struct Context_1403624A0
{
    char unk0x00[0x18];
    int* pCount;   // 0x18
};

// 0x00000001403624A0
int sub_00000001403624A0(Context_1403624A0* pContext)
{
    ++*pContext->pCount;
    return 1;
}
