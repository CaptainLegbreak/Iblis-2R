struct sub_000000014068B2C0_Part
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void Update();
};

void sub_0000000140684070(char* pObject);   // 0x0000000140684070

// 0x000000014068B2C0
void sub_000000014068B2C0(char* pObject)
{
    reinterpret_cast<sub_000000014068B2C0_Part*>(pObject + 0x1300)->Update();
    reinterpret_cast<sub_000000014068B2C0_Part*>(pObject + 0x1D90)->Update();
    sub_0000000140684070(pObject);
}
