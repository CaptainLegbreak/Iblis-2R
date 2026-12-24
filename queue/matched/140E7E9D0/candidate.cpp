struct CallbackList_140E81CC0
{
    void sub_0000000140E81CC0(void* pArgument);   // 0x0000000140E81CC0
};

// 0x0000000140E7E9D0
bool sub_0000000140E7E9D0(char* p)
{
    ((CallbackList_140E81CC0*)(p + 0x100))->sub_0000000140E81CC0(p);
    return true;
}
