void sub_0000000140A49150(void* pString, const wchar_t* pszText, int nStart, int nLength);   // 0x0000000140A49150

inline void sub_0000000140A71C20_AppendChar(void* pString, wchar_t wChar)
{
    sub_0000000140A49150(pString, &wChar, 0, 1);
}

class sub_0000000140A71C20_Writer
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Finish(void* pString);     // +0x20
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void Begin(void* pString);      // +0x40

    void WriteSeparated(void* pString);
};

// 0x0000000140A71C20
void sub_0000000140A71C20_Writer::WriteSeparated(void* pString)
{
    Begin(pString);
    sub_0000000140A71C20_AppendChar(pString, L'/');
    Finish(pString);
}
