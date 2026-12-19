struct Inner_1405A26B0;
// Move-assigns the object: assigns the base part, copies the value and flag, then takes over the other's handle.

void sub_000000014094EC60(void* pHandle);   // 0x000000014094EC60
// iblis: differs the handle is passed in rcx

struct Handle_00000001405A2640
{
    void* p;
    Handle_00000001405A2640& operator=(Handle_00000001405A2640&& tOther)
    {
        if (p)
            sub_000000014094EC60(p);
        p = tOther.p;
        tOther.p = nullptr;
        return *this;
    }
};

struct Object_00000001405A2640
{
    unsigned char aBase[0xB8];
    int nValue;       // 0xB8
    unsigned char bFlag;   // 0xBC
    Handle_00000001405A2640 tHandle;   // 0xC0
};

void sub_0000000140088E90(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc);   // 0x0000000140088E90
// 0x00000001405A2640
Object_00000001405A2640* sub_00000001405A2640(Object_00000001405A2640* pThis, Object_00000001405A2640* pOther)
{
    sub_0000000140088E90(reinterpret_cast<Inner_1405A26B0*>(pThis), reinterpret_cast<Inner_1405A26B0*>(pOther));
    pThis->nValue = pOther->nValue;
    pThis->bFlag = pOther->bFlag;
    pThis->tHandle = static_cast<Handle_00000001405A2640&&>(pOther->tHandle);
    return pThis;
}
