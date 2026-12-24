struct String_14007A040;
// Move-assigns the object: assigns the base part, copies the value and flag, then takes over the other's handle.

void Release(void* pHandle);   // 0x00000001408DD330
// iblis: differs the handle is passed in rcx

struct Handle_0000000140533D10
{
    void* p;
    Handle_0000000140533D10& operator=(Handle_0000000140533D10&& tOther)
    {
        if (p)
            Release(p);
        p = tOther.p;
        tOther.p = nullptr;
        return *this;
    }
};

struct Object_0000000140533D10
{
    unsigned char aBase[0xB8];
    int nValue;       // 0xB8
    unsigned char bFlag;   // 0xBC
    Handle_0000000140533D10 tHandle;   // 0xC0
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
// 0x0000000140533D10
Object_0000000140533D10* sub_0000000140533D10(Object_0000000140533D10* pThis, Object_0000000140533D10* pOther)
{
    (reinterpret_cast<String_14007A040*>(pThis))->MoveFrom(*(String_14007A040*)(reinterpret_cast<String_14007A040*>(pOther)));
    pThis->nValue = pOther->nValue;
    pThis->bFlag = pOther->bFlag;
    pThis->tHandle = static_cast<Handle_0000000140533D10&&>(pOther->tHandle);
    return pThis;
}
