struct sub_00000001415D2BF0_Object
{
    char _unk0x000[0x328];
    void* pChild;                                    // +0x328
};

int sub_00000001415AC680(void* pChild);   // 0x00000001415AC680

// 0x00000001415D2BF0
int sub_00000001415D2BF0(sub_00000001415D2BF0_Object* pObject)
{
    if (pObject->pChild)
    {
        const int nResult = sub_00000001415AC680(pObject->pChild);
        if (nResult)
        {
            return nResult;
        }
    }

    return 0;
}
