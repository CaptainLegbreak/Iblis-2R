char* sub_0000000140C062C0();   // 0x0000000140C062C0
int sub_0000000140C2ECF0(void* pObject);   // 0x0000000140C2ECF0

// 0x0000000140C34CA0
bool sub_0000000140C34CA0()
{
    int nState = sub_0000000140C2ECF0(sub_0000000140C062C0() + 0x508578);
    if (((nState - 1) & ~3) == 0 && nState != 2)
    {
        return false;
    }
    return true;
}
