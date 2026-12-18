// iblis: std:c++17
bool sub_0000000140AB6CB0(void* pObject);   // 0x0000000140AB6CB0
bool sub_0000000140A7A0C0(void* pObject);   // 0x0000000140A7A0C0
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)

// 0x0000000140AB3800
bool sub_0000000140AB3800(void* pObject)
{
    if (!sub_0000000140AB6CB0(pObject))
    {
        return false;
    }

    return sub_0000000140A7A0C0(pObject);
}
