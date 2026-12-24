// The first of a family of thunks (0x140F4F400 onward), passing the caller's flags and a count of 0, that hand 0x140F459F0 a copy of a {pointer, int, int} source with
// type 0x21 and a 16-byte {function, 0} callback built by value (the by-value return gives the movaps/movdqa copy).

struct Source_140F4F400
{
    void* pObject;
    int nFirst;
    int nSecond;
};

struct Args_140F4F400
{
    void* pObject;
    int nFirst;
    int nSecond;
    int nType;
};

struct Callback_140F4F400
{
    void (*pfn)(void*, void*);
    int nAdjust;
};

void sub_0000000140F46B40(void* pThis, void* pData);   // 0x0000000140F46B40
void sub_0000000140F459F0(void* pTarget, long long nFlags, Args_140F4F400* pArgs, Callback_140F4F400* pCallback, int nCount);   // 0x0000000140F459F0

inline Callback_140F4F400 MakeCallback_140F4F400(void (*pfn)(void*, void*))
{
    Callback_140F4F400 callback = { pfn, 0 };
    return callback;
}

// 0x0000000140F4F400
void sub_0000000140F4F400(Source_140F4F400* pSource, void* pTarget, long long nFlags)
{
    Args_140F4F400 args;
    args.pObject = pSource->pObject;
    args.nFirst = pSource->nFirst;
    args.nSecond = pSource->nSecond;
    Callback_140F4F400 callback = MakeCallback_140F4F400(sub_0000000140F46B40);
    args.nType = 0x21;
    sub_0000000140F459F0(pTarget, nFlags, &args, &callback, 0);
}
