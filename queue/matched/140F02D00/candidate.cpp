struct CallbackList_140F05FF0
{
    void sub_0000000140F05FF0(void* pArgument);   // 0x0000000140F05FF0
};

// 0x0000000140F02D00
bool sub_0000000140F02D00(char* p)
{
    ((CallbackList_140F05FF0*)(p + 0x100))->sub_0000000140F05FF0(p);
    return true;
}
