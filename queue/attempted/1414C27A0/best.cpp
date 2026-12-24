void sub_00000001414E8158(void*); // 0x00000001414E8158
// iblis: differs x
// 0x00000001414C27A0
int sub_00000001414C27A0(void* p)
{
    void* t = *reinterpret_cast<void**>(p);
    if (t) {
        sub_00000001414E8158(*reinterpret_cast<void**>(reinterpret_cast<char*>(t) + 0x10));
        sub_00000001414E8158(*reinterpret_cast<void**>(reinterpret_cast<char*>(t) + 0x20));
        sub_00000001414E8158(*reinterpret_cast<void**>(reinterpret_cast<char*>(t) + 0x28));
    }
    return 0;
}
