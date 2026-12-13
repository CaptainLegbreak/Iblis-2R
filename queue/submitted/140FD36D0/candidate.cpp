// The first of a family of thunks (0x140FD36D0 onward), passing the caller's flags and a count of 0, that hand 0x140FC9CC0 a copy of a {pointer, int, int} source with
// type 0x21 and a 16-byte {function, 0} callback built by value (the by-value return gives the movaps/movdqa copy).

struct Source_140FD36D0
{
    void* pObject;
    int nFirst;
    int nSecond;
};

struct Args_140FD36D0
{
    void* pObject;
    int nFirst;
    int nSecond;
    int nType;
};

struct Callback_140FD36D0
{
    void (*pfn)(void*, void*);
    int nAdjust;
};

void sub_0000000140FCAE10(void* pThis, void* pData);   // 0x0000000140FCAE10
void sub_0000000140FC9CC0(void* pTarget, long long nFlags, Args_140FD36D0* pArgs, Callback_140FD36D0* pCallback, int nCount);   // 0x0000000140FC9CC0

inline Callback_140FD36D0 MakeCallback_140FD36D0(void (*pfn)(void*, void*))
{
    Callback_140FD36D0 callback = { pfn, 0 };
    return callback;
}

// 0x0000000140FD36D0
void sub_0000000140FD36D0(Source_140FD36D0* pSource, void* pTarget, long long nFlags)
{
    Args_140FD36D0 args;
    args.pObject = pSource->pObject;
    args.nFirst = pSource->nFirst;
    args.nSecond = pSource->nSecond;
    Callback_140FD36D0 callback = MakeCallback_140FD36D0(sub_0000000140FCAE10);
    args.nType = 0x21;
    sub_0000000140FC9CC0(pTarget, nFlags, &args, &callback, 0);
}
