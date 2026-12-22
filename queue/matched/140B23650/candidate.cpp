// iblis: eh:sc
// Creates the owner's object and hands it back as the base type, moving ownership out of the made one.
struct sub_0000000140B23650_Base
{
    virtual ~sub_0000000140B23650_Base();
};

struct sub_0000000140B23650_Made : sub_0000000140B23650_Base
{
};

template <class T>
struct sub_0000000140B23650_Owned
{
    T* pObject;

    sub_0000000140B23650_Owned(sub_0000000140B23650_Owned&& tOther)
        : pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }

    template <class U>
    sub_0000000140B23650_Owned(sub_0000000140B23650_Owned<U>&& tOther)
        : pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }
    ~sub_0000000140B23650_Owned()
    {
        if (pObject)
            delete pObject;
    }
};

struct sub_0000000140B23650_Source;

sub_0000000140B23650_Owned<sub_0000000140B23650_Made> sub_0000000140B239F0(sub_0000000140B23650_Source* pSource); // 0x0000000140B239F0

struct sub_0000000140B23650_Source
{
    sub_0000000140B23650_Owned<sub_0000000140B23650_Base> Create();
};

// 0x0000000140B23650
sub_0000000140B23650_Owned<sub_0000000140B23650_Base> sub_0000000140B23650_Source::Create()
{
    return sub_0000000140B239F0(this);
}
