// True unless the int argument 2 points to is 0x5F.
// 0x00000001404EE180
bool sub_00000001404EE180(void* pUnused, const int* pValue)
{
    return *pValue != 0x5F;
}
