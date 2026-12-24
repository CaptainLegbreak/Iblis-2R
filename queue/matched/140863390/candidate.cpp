struct Item_140863390
{
    unsigned int nKey;                      // 0x00
};
struct Less_140863390
{
    bool operator()(const Item_140863390* a, const Item_140863390* b) const { return a->nKey < b->nKey; }
};

template <class T, class Compare>
__forceinline void promote_heap(T* first, long long topPosition, long long position, T value, Compare compare)
{
    for (long long parentPosition = (position - 1) >> 1; (position > topPosition) && compare(*(first + parentPosition), value); parentPosition = (position - 1) >> 1)
    {
        *(first + position) = *(first + parentPosition);
        position = parentPosition;
    }
    *(first + position) = value;
}

template <class T, class Compare>
__forceinline void adjust_heap(T* first, long long topPosition, long long heapSize, long long position, T value, Compare compare)
{
    long long childPosition = (2 * position) + 2;
    for (; childPosition < heapSize; childPosition = (2 * childPosition) + 2)
    {
        if (compare(*(first + childPosition), *(first + (childPosition - 1))))
            --childPosition;
        *(first + position) = *(first + childPosition);
        position = childPosition;
    }
    if (childPosition == heapSize)
    {
        *(first + position) = *(first + (childPosition - 1));
        position = childPosition - 1;
    }
    promote_heap<T, Compare>(first, topPosition, position, value, compare);
}

template <class T, class Compare>
__forceinline void make_heap(T* first, T* last, Compare compare)
{
    const long long heapSize = last - first;
    if (heapSize >= 2)
    {
        long long parentPosition = (heapSize >> 1) - 1;
        while (true)
        {
            T temp(*(first + parentPosition));
            adjust_heap<T, Compare>(first, parentPosition, heapSize, parentPosition, temp, compare);
            if (parentPosition == 0)
                break;
            --parentPosition;
        }
    }
}

template <class T, class Compare>
__forceinline void sort_heap(T* first, T* last, Compare compare)
{
    while ((last - first) > 1)
    {
        --last;
        T tempBottom(*last);
        *last = *first;
        adjust_heap<T, Compare>(first, 0, last - first, 0, tempBottom, compare);
    }
}

// eastl::heap_sort
// 0x0000000140863390
void sub_0000000140863390(Item_140863390** first, Item_140863390** last)
{
    Less_140863390 compare;
    make_heap<Item_140863390*, Less_140863390>(first, last, compare);
    sort_heap<Item_140863390*, Less_140863390>(first, last, compare);
}
