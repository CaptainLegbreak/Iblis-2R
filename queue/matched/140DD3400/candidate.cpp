void sub_0000000140DB6C40(void* pTarget, int nFirst, int nKind, int nValue);   // 0x0000000140DB6C40

struct Primary_140DD3400
{
    char aData[0x38];
};

struct Interface_140DD3400
{
    char aData[0x08];
};

// The object behind the interface pointer: the interface sits 0x38 bytes in.
struct Object_140DD3400 : Primary_140DD3400, Interface_140DD3400
{
    char pad40[0x1B0];
    bool bBound;                            // 0x1F0
    char pad1F1[0x46B];
    int nSize;                              // 0x65C
};

inline Object_140DD3400* Self_140DD3400(Interface_140DD3400* pInterface)
{
    return static_cast<Object_140DD3400*>(pInterface);
}

// Binds the object to a target (once), or unbinds it when the target is null. Always returns 0.
// 0x0000000140DD3400
int sub_0000000140DD3400(Interface_140DD3400* pInterface, void* pTarget)
{
    if (pTarget)
    {
        Object_140DD3400* pObject = static_cast<Object_140DD3400*>(pInterface);
        if (!pObject->bBound)
        {
            sub_0000000140DB6C40(pTarget, 0, 0x80, pObject->nSize);
            pObject->bBound = true;
        }
        return 0;
    }
    Object_140DD3400* pObject = static_cast<Object_140DD3400*>(pInterface);
    sub_0000000140DB6C40(nullptr, 0, 0x80, pObject->nSize);
    pObject->bBound = false;
    return 0;
}
