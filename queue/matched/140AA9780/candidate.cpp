// iblis: eh:sc
// Creates the owner's object and hands it back as the base type, moving ownership out of the made one.
struct sub_0000000140AA9780_Base
{
    virtual ~sub_0000000140AA9780_Base();
};

struct sub_0000000140AA9780_Made : sub_0000000140AA9780_Base
{
};

template <class T>
struct sub_0000000140AA9780_Owned
{
    T* pObject;

    sub_0000000140AA9780_Owned(sub_0000000140AA9780_Owned&& tOther)
        : pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }

    template <class U>
    sub_0000000140AA9780_Owned(sub_0000000140AA9780_Owned<U>&& tOther)
        : pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }
    ~sub_0000000140AA9780_Owned()
    {
        if (pObject)
            delete pObject;
    }
};

struct sub_0000000140AA9780_Source;

sub_0000000140AA9780_Owned<sub_0000000140AA9780_Made> sub_0000000140AA9B20(sub_0000000140AA9780_Source* pSource); // 0x0000000140AA9B20

struct sub_0000000140AA9780_Source
{
    sub_0000000140AA9780_Owned<sub_0000000140AA9780_Base> Create();
};

// 0x0000000140AA9780
sub_0000000140AA9780_Owned<sub_0000000140AA9780_Base> sub_0000000140AA9780_Source::Create()
{
    return sub_0000000140AA9B20(this);
}
