struct sub_00000001401F2EB0_Object
{
    char _000[0x458];
    bool b458;
};

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
bool sub_000000014021BED0(sub_00000001401F2EB0_Object* pObject);   // 0x000000014021BED0

// 0x00000001401F2EB0
bool sub_00000001401F2EB0(sub_00000001401F2EB0_Object* pObject)
{
    if (!g_0000000141EBE4B7)
    {
        return pObject->b458;
    }

    if (!pObject->b458 || sub_000000014021BED0(pObject))
    {
        return false;
    }

    return true;
}
