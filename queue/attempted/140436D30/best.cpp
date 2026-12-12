struct sub_140436D30_Object
{
    void* pUnk0;
    void* pUnk8;
};

int sub_0000000140386030(void* pFirst, void* pSecond);   // 0x0000000140386030

// 0x0000000140436D30
bool sub_0000000140436D30(sub_140436D30_Object* pObject, short nId, void* pOther)
{
    if (nId == 0xF5 && !sub_0000000140386030(pOther, pObject->pUnk8))
    {
        return true;
    }
    return false;
}
