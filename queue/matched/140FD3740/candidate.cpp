// One of a family of thunks (0x140FD3700 onward) that hand 0x140FC9CC0 a copy of a {pointer, int, int} source with
// type 0x21 and a 16-byte {function, 0} callback built by value (the by-value return gives the movaps/movdqa copy).

struct Source_140FD3740
{
    void* pObject;
    int nFirst;
    int nSecond;
};

struct Args_140FD3740
{
    void* pObject;
    int nFirst;
    int nSecond;
    int nType;
};

struct Callback_140FD3740
{
    void (*pfn)(void*, void*);
    int nAdjust;
};

void sub_0000000140FCAE10(void* pThis, void* pData);   // 0x0000000140FCAE10
void sub_0000000140FC9CC0(void* pTarget, int nFlags, Args_140FD3740* pArgs, Callback_140FD3740* pCallback, int nCount);   // 0x0000000140FC9CC0
// iblis: differs this unit's own view of the types; same registers and sizes

inline Callback_140FD3740 MakeCallback_140FD3740(void (*pfn)(void*, void*))
{
    Callback_140FD3740 callback = { pfn, 0 };
    return callback;
}

// 0x0000000140FD3740
void sub_0000000140FD3740(Source_140FD3740* pSource, void* pTarget)
{
    Args_140FD3740 args;
    args.pObject = pSource->pObject;
    args.nFirst = pSource->nFirst;
    args.nSecond = pSource->nSecond;
    Callback_140FD3740 callback = MakeCallback_140FD3740(sub_0000000140FCAE10);
    args.nType = 0x21;
    sub_0000000140FC9CC0(pTarget, 0, &args, &callback, 0);
}
