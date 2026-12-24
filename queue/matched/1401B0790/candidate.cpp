struct sub_00000001401B0790_Object
{
    char _000[0x458];
    bool b458;
};

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
bool sub_00000001401D87B0(sub_00000001401B0790_Object* pObject);   // 0x00000001401D87B0

// 0x00000001401B0790
bool sub_00000001401B0790(sub_00000001401B0790_Object* pObject)
{
    if (!g_0000000141DCF25F)
    {
        return pObject->b458;
    }

    if (!pObject->b458 || sub_00000001401D87B0(pObject))
    {
        return false;
    }

    return true;
}
