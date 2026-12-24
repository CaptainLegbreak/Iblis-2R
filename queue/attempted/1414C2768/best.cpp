void sub_00000001414E8158(void*); // 0x00000001414E8158
// iblis: differs the verified tree declares this as a no-argument stub; the call passes the pointer as the original does
// 0x00000001414C2768
void sub_00000001414C2768(void* p)
{
    void* t = *reinterpret_cast<void**>(p);
    if (t) {
        sub_00000001414E8158(*reinterpret_cast<void**>(reinterpret_cast<char*>(t) + 0x10));
        sub_00000001414E8158(*reinterpret_cast<void**>(reinterpret_cast<char*>(t) + 0x20));
        sub_00000001414E8158(*reinterpret_cast<void**>(reinterpret_cast<char*>(t) + 0x28));
        sub_00000001414E8158(*reinterpret_cast<void**>(reinterpret_cast<char*>(t) + 0x30));
    }
}
