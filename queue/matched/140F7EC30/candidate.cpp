struct Object_140F7ED60
{
    char aUnk000[0x158];
    char aFirst[0x80];     // 0x158
    char aSecond[0x80];    // 0x1D8
};

struct Object_140F7F050;
void sub_0000000140F7F050(Object_140F7ED60* pOwner, Object_140F7F050* pObject);   // 0x0000000140F7F050
bool sub_0000000140F7ECD0(Object_140F7ED60* pThis);   // 0x0000000140F7ECD0
bool sub_0000000140F7ED60(Object_140F7ED60* pThis);   // 0x0000000140F7ED60
void sub_00000001407EC940(Object_140F7ED60* pOwner);   // 0x00000001407EC940
// iblis: differs the callee takes the owner in rcx; the void() declarations drop it

// 0x0000000140F7EC30
bool sub_0000000140F7EC30(Object_140F7ED60* pOwner)
{
    sub_0000000140F7F050(pOwner, (Object_140F7F050*)pOwner->aFirst);
    sub_0000000140F7F050(pOwner, (Object_140F7F050*)pOwner->aSecond);
    if (!sub_0000000140F7ECD0(pOwner) || !sub_0000000140F7ED60(pOwner))
        return false;
    sub_00000001407EC940(pOwner);
    return true;
}
