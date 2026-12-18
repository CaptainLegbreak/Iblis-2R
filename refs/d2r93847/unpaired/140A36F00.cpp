// Sets the text through 0x140A379E0 when it is not empty; returns the object.

struct sub_0000000140A36F00_Object
{
    void* pValue;                                    // +0x00

    sub_0000000140A36F00_Object* Assign(const wchar_t* szText);
    void Set(const wchar_t* szText);   // 0x0000000140A379E0
};

// 0x0000000140A36F00
sub_0000000140A36F00_Object* sub_0000000140A36F00_Object::Assign(const wchar_t* szText)
{
    if (szText && *szText)
    {
        Set(szText);
    }

    return this;
}
