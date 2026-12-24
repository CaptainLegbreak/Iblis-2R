struct Object_140EFAA30
{
    char aUnk000[0x158];
    char aFirst[0x80];     // 0x158
    char aSecond[0x80];    // 0x1D8
};

struct Object_140EFAD20;
void sub_0000000140EFAD20(Object_140EFAA30* pOwner, Object_140EFAD20* pObject);   // 0x0000000140EFAD20
bool sub_0000000140EFA9A0(Object_140EFAA30* pThis);   // 0x0000000140EFA9A0
bool sub_0000000140EFAA30(Object_140EFAA30* pThis);   // 0x0000000140EFAA30
void sub_000000014077B820(Object_140EFAA30* pOwner);   // 0x000000014077B820
// iblis: differs the callee takes the owner in rcx; the void() declarations drop it

// 0x0000000140EFA900
bool sub_0000000140EFA900(Object_140EFAA30* pOwner)
{
    sub_0000000140EFAD20(pOwner, (Object_140EFAD20*)pOwner->aFirst);
    sub_0000000140EFAD20(pOwner, (Object_140EFAD20*)pOwner->aSecond);
    if (!sub_0000000140EFA9A0(pOwner) || !sub_0000000140EFAA30(pOwner))
        return false;
    sub_000000014077B820(pOwner);
    return true;
}
