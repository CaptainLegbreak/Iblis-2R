struct Object_1402F48C0
{
    int nUnknown0;                          // 0x0
    unsigned int nKind;                     // 0x4
};

// Whether the object is of kind 4 or 5.
// 0x00000001402F48C0
bool sub_00000001402F48C0(const Object_1402F48C0* pObject)
{
    if (!pObject)
        return false;
    if (pObject->nKind != 4 && pObject->nKind != 5)
        return false;
    return true;
}
