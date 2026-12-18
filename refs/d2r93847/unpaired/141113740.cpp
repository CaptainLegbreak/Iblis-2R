// Passes its second argument to 0x14110D610 and widens the bool result to int.

bool sub_000000014110D610(int nValue);   // 0x000000014110D610

// 0x0000000141113740
int sub_0000000141113740(void* pObject, int nValue)
{
    return sub_000000014110D610(nValue);
}
