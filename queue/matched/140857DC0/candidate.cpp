// The elements sort by their key alone.
struct Payload_140857DC0
{
    int aWords[4];
};
struct Item_140857DC0
{
    int nKey;                               // 0x00
    Payload_140857DC0 tPayload;             // 0x04

    Item_140857DC0(const Item_140857DC0&) = default;
    Item_140857DC0& operator=(const Item_140857DC0& t) { nKey = t.nKey; tPayload = t.tPayload; return *this; }
};
struct Greater_140857DC0
{
    bool operator()(const Item_140857DC0& a, const Item_140857DC0& b) const { return a.nKey < b.nKey; }
};

template <class T, class Compare>
inline void promote_heap(T* first, long long topPosition, long long position, const T& value, Compare compare)
{
    for (long long parentPosition = (position - 1) >> 1; (position > topPosition) && compare(*(first + parentPosition), value); parentPosition = (position - 1) >> 1)
    {
        *(first + position) = *(first + parentPosition);
        position = parentPosition;
    }
    *(first + position) = value;
}

template <class T, class Compare>
inline void adjust_heap(T* first, long long topPosition, long long heapSize, long long position, const T& value, Compare compare)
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

// eastl::make_heap
// 0x0000000140857DC0
void sub_0000000140857DC0(Item_140857DC0* first, Item_140857DC0* last)
{
    Greater_140857DC0 compare;
    const long long heapSize = last - first;
    if (heapSize >= 2)
    {
        long long parentPosition = (heapSize >> 1) - 1;
        while (true)
        {
            Item_140857DC0 temp(*(first + parentPosition));
            adjust_heap<Item_140857DC0, Greater_140857DC0>(first, parentPosition, heapSize, parentPosition, temp, compare);
            if (parentPosition == 0)
                return;
            --parentPosition;
        }
    }
}
