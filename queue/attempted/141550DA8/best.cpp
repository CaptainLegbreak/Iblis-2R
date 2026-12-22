void sub_000000014157AA04(void*); // 0x000000014157AA04
// iblis: differs the verified tree declares this as a no-argument stub; the call passes the pointer as the original does
// 0x0000000141550DA8
void sub_0000000141550DA8(void* p)
{
    void* t = *reinterpret_cast<void**>(p);
    if (t) {
        sub_000000014157AA04(*reinterpret_cast<void**>(reinterpret_cast<char*>(t) + 0x10));
        sub_000000014157AA04(*reinterpret_cast<void**>(reinterpret_cast<char*>(t) + 0x20));
        sub_000000014157AA04(*reinterpret_cast<void**>(reinterpret_cast<char*>(t) + 0x28));
        sub_000000014157AA04(*reinterpret_cast<void**>(reinterpret_cast<char*>(t) + 0x30));
    }
}
