struct sub_140386300_Object
{
    void* pUnk0;
    void* pUnk8;
};

int sub_0000000140386030(void* pFirst, void* pSecond);   // 0x0000000140386030

// 0x0000000140386300
bool sub_0000000140386300(sub_140386300_Object* pObject, short nId, void* pOther)
{
    if (nId == 0x201 && !sub_0000000140386030(pOther, pObject->pUnk8))
    {
        return true;
    }
    return false;
}
