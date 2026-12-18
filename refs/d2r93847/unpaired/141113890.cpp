// Passes its second argument to 0x14110D660 and widens the bool result to int.

bool sub_000000014110D660(int nValue);   // 0x000000014110D660

// 0x0000000141113890
int sub_0000000141113890(void* pObject, int nValue)
{
    return sub_000000014110D660(nValue);
}
