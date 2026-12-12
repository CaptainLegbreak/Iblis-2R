// The size in bytes between the begin pointer at +0x18 and the end pointer at +0x20.

struct sub_000000014145FB20_Object
{
    char unk0x00[0x18];
    char* pBegin;                   // +0x18
    char* pEnd;                     // +0x20
};

// 0x000000014145FB20
long long sub_000000014145FB20(sub_000000014145FB20_Object* pObject)
{
    return pObject->pEnd - pObject->pBegin;
}
