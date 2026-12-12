struct sub_140D0F830_Data
{
    char pad0[0x8];
    int nUnk8;
    char padC[0x14];
    int nUnk20;
    char pad24[0xAC];
    bool bEnabled;
};

struct sub_140D0F830_Object
{
    char pad0[0x208];
    sub_140D0F830_Data* pData;
    int nMode;
};

// 0x0000000140D0F830
int sub_0000000140D0F830(sub_140D0F830_Object* pObject)
{
    sub_140D0F830_Data* pData = pObject->pData;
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
