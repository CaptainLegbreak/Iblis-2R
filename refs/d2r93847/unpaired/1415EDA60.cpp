int sub_00000001415D5B40(void* pObject);   // 0x00000001415D5B40
int sub_00000001415ED450(void* pObject);   // 0x00000001415ED450

// 0x00000001415EDA60
int sub_00000001415EDA60(void* pObject)
{
    int nResult = sub_00000001415D5B40(pObject);
    if (nResult)
    {
        return nResult;
    }

    return sub_00000001415ED450(pObject);
}
