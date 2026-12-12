void sub_0000000141109240(void* pOwner, void* pPart10, void* pPart38, void* pPart60, bool bFlag, void* pPart90);   // 0x0000000141109240

struct sub_000000014110D660_Object
{
    void* pUnknown00;
    void* pOwner;
    unsigned char aPart10[0x28];
    unsigned char aPart38[0x28];
    unsigned char aPart60[0x28];
    bool bFlag;
    unsigned char aPad89[7];
    unsigned char aPart90[8];
};

// 0x000000014110D660
void sub_000000014110D660(sub_000000014110D660_Object* pObject)
{
    sub_0000000141109240(pObject->pOwner, pObject->aPart10, pObject->aPart38, pObject->aPart60, pObject->bFlag, pObject->aPart90);
}
