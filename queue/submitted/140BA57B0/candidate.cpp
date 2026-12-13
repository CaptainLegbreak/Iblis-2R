// Hands back the object's pointer at 0x1F0 and returns 0x10001.
struct Object_140BA57B0
{
    char unk0x000[0x1F0];
    void* pValue;   // 0x1F0
};

// 0x0000000140BA57B0
int sub_0000000140BA57B0(void* pUnused, Object_140BA57B0* pObject, void** ppValue)
{
    *ppValue = pObject->pValue;
    return 0x10001;
}
