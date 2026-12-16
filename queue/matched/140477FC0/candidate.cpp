// Clears flags 1 to 3 in the object's state word at 0x124, when there is an object; always reports success.
struct Object_140477FC0
{
    char unk0x000[0x124];
    unsigned int nFlags;   // 0x124
};

// 0x0000000140477FC0
int sub_0000000140477FC0(void* pUnused, Object_140477FC0* pObject)
{
    if (pObject)
        pObject->nFlags &= ~0xEu;
    return 1;
}
