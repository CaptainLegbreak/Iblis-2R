// Move assignment of an owning pointer: takes the source's object (clearing it) and deletes the old one. Written
// from the disassembly.

struct sub_000000014140CA90_Object
{
    virtual void Delete(unsigned int nFlags);
};

struct sub_000000014140CA90_Owner
{
    sub_000000014140CA90_Object* pObject;            // +0x00

    sub_000000014140CA90_Owner& operator=(sub_000000014140CA90_Owner&& tOther);
};

// 0x000000014140CA90
sub_000000014140CA90_Owner& sub_000000014140CA90_Owner::operator=(sub_000000014140CA90_Owner&& tOther)
{
    sub_000000014140CA90_Object* pNew = tOther.pObject;
    tOther.pObject = nullptr;
    sub_000000014140CA90_Object* pOld = pObject;
    pObject = pNew;
    if (pOld)
        pOld->Delete(1);
    return *this;
}
