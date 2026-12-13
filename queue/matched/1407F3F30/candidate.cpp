class Source_1407F3F30
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void* GetFirst(unsigned int nIndex);
    virtual void* GetSecond(unsigned int nIndex);

    void* aFirst[3];                // 0x08
    void* aSecond[3];               // 0x20
};

// 0x00000001407F3F30
void sub_00000001407F3F30(Source_1407F3F30* pSource)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        pSource->aFirst[i] = pSource->GetFirst(i);
        pSource->aSecond[i] = pSource->GetSecond(i);
    }
}
