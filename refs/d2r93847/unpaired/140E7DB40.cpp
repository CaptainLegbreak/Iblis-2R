struct sub_0000000140E7DB40_Object
{
    void* pTarget;                                   // +0x000
    char _unk0x008[0x111];
    bool bEnabled;                                   // +0x119
};

void sub_0000000140E1E920(void* pTarget);   // 0x0000000140E1E920

// 0x0000000140E7DB40
bool sub_0000000140E7DB40(sub_0000000140E7DB40_Object* pObject)
{
    if (pObject->bEnabled)
    {
        sub_0000000140E1E920(pObject->pTarget);
        return true;
    }

    return false;
}
