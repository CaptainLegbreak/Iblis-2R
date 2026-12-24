// Clears flags 1 to 3 in the object's state word at 0x124, when there is an object; always reports success.
struct Object_14042C910
{
    char unk0x000[0x124];
    unsigned int nFlags;   // 0x124
};

// 0x000000014042C910
int sub_000000014042C910(void* pUnused, Object_14042C910* pObject)
{
    if (pObject)
        pObject->nFlags &= ~0xEu;
    return 1;
}
