struct Obj1408B8070
{
    void* p0;
    void (* volatile pfn8)(void* p1, void* p2, float f3);
    void* p10;
    void* volatile p18;
};

// __restrict: the link saw the callers and knew that the pointers do not overlap
// 0x00000001408B8070
void sub_00000001408B8070(Obj1408B8070* pThis, void* p2, const float* __restrict pValue)
{
    pThis->pfn8(pThis->p18, p2, *pValue);
}
