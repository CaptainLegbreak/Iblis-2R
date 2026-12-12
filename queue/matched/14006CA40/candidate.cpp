typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_14006CA40
{
	int nId;
	Handle_14006CA40(Handle_14006CA40&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_14006CA40();
};

struct Result_14006CA40
{
	void* p;
	~Result_14006CA40();
};

struct Inner_14006CA40
{
	Result_14006CA40 Add(Handle_14006CA40 tHandle);   // 0x00000001400656B0
};

struct Outer_14006CA40
{
	char pad00[8];
	Inner_14006CA40 tInner;   // +0x08
	Result_14006CA40 Add(Handle_14006CA40&& tHandle);
};

// 0x000000014006CA40
Result_14006CA40 Outer_14006CA40::Add(Handle_14006CA40&& tHandle)
{
	return tInner.Add(Move(tHandle));
}
