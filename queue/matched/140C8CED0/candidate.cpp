struct sub_140C8CED0_Data
{
    char pad0[0x8];
    int nUnk8;
    char padC[0x14];
    int nUnk20;
    char pad24[0xAC];
    bool bEnabled;
};

struct sub_140C8CED0_Object
{
    char pad0[0x200];
    sub_140C8CED0_Data* pData;
    int nMode;
};

// 0x0000000140C8CED0
int sub_0000000140C8CED0(sub_140C8CED0_Object* pObject)
{
    sub_140C8CED0_Data* pData = pObject->pData;
    if (pData && pData->bEnabled)
    {
        switch (pObject->nMode)
        {
        case 0:
            return pData->nUnk20;
        case 1:
            return pData->nUnk8;
        }
    }
    return 0;
}
