// Writes an int into the given block at the offset the object keeps at +0x28, unless that offset is -1 (unset).

struct sub_0000000140853EA0_Object
{
    char _unk0x00[0x28];
    long long nOffset;                               // +0x28
};

// 0x0000000140853EA0
void sub_0000000140853EA0(const sub_0000000140853EA0_Object* pObject, char* pBlock, int nValue)
{
    if (pObject->nOffset != -1)
    {
        *reinterpret_cast<int*>(pBlock + pObject->nOffset) = nValue;
    }
}
