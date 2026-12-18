void sub_0000000140D60080(int nValue);   // 0x0000000140D60080
void sub_0000000140D5FBA0(void* pObject, int nValue);   // 0x0000000140D5FBA0

// 0x000000014040A970
int sub_000000014040A970(void* pUnused1, void* pUnused2, void* pObject)
{
    sub_0000000140D60080(1);
    sub_0000000140D5FBA0(pObject, 0);
    return 1;
}
