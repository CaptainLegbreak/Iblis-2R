// 0x000000014073F250  EnTT poly_storage vtable entry: Storage::remove for the tag 3656992298u's storage
// EnTT 3.6 (package_cache\entt\3.6.0.2, MIT, github.com/skypjack/entt): the poly_storage vtable entry for
// Storage::remove, instantiated for sigh_storage_mixin<storage_adapter_mixin<basic_storage<entity, std::integral_constant<unsigned int, 3656992298u>>>>.
// poly's fill_vtable_entry lambda: any_cast<Type &>(instance) (any.hpp 337), then sigh_storage_mixin::remove:
// publish 'destruction' for every entity of [first, last) (delegate.hpp 291) and remove them from the storage.
// The lambda's operator() is written as a free function; its first parameter is the (unused) closure.
// No standard headers are available: std::string_view and std::vector are minimal stand-ins with MSVC's layout.
// Differs from EnTT v3.6.0 as published, to match D2R's bytes (3.6.0.2 package): any_cast compares
// type_id<Type>() == data->type(), any reads its vtable pointer into a local before each call, and type_info's
// constructor assigns its members in the body (that keeps the original's dead store of the name's size).
#include "D2Assert.h"

extern "C" unsigned long _tls_index;   // 0x00000001435B44C8

namespace std {

using size_t = unsigned long long;

class string_view   // MSVC STL basic_string_view<char>: _Mydata, _Mysize
{
public:
    static constexpr size_t npos = ~0ull;

    constexpr string_view() noexcept : _Mydata(nullptr), _Mysize(0) {}
    constexpr string_view(const string_view&) noexcept = default;
    constexpr string_view& operator=(const string_view&) noexcept = default;
    constexpr string_view(const char* const _Ntcts) noexcept : _Mydata(_Ntcts), _Mysize(_Length(_Ntcts)) {}
    constexpr string_view(const char* const _Cts, const size_t _Count) noexcept : _Mydata(_Cts), _Mysize(_Count) {}

    constexpr const char* data() const noexcept { return _Mydata; }
    constexpr size_t size() const noexcept { return _Mysize; }
    constexpr bool empty() const noexcept { return _Mysize == 0; }

    constexpr size_t find_first_of(const char _Ch, const size_t _Off = 0) const noexcept
    {
        for (size_t i = _Off; i < _Mysize; ++i)
            if (_Mydata[i] == _Ch)
                return i;
        return npos;
    }

    constexpr size_t find_first_not_of(const char _Ch, const size_t _Off = 0) const noexcept
    {
        for (size_t i = _Off; i < _Mysize; ++i)
            if (_Mydata[i] != _Ch)
                return i;
        return npos;
    }

    constexpr size_t find_last_of(const char _Ch, size_t _Off = npos) const noexcept
    {
        if (_Mysize == 0)
            return npos;
        size_t i = _Off < _Mysize ? _Off : _Mysize - 1;
        for (;; --i)
        {
            if (_Mydata[i] == _Ch)
                return i;
            if (i == 0)
                return npos;
        }
    }

    constexpr string_view substr(const size_t _Off = 0, size_t _Count = npos) const
    {
        if (_Count > _Mysize - _Off)
            _Count = _Mysize - _Off;
        return string_view(_Mydata + _Off, _Count);
    }

private:
    static constexpr size_t _Length(const char* s)
    {
        size_t n = 0;
        while (s[n])
            ++n;
        return n;
    }

    const char* _Mydata;
    size_t _Mysize;
};

template<typename T, T v>
struct integral_constant   // an EnTT tag: entt::tag<"..."_hs>
{
    static constexpr T value = v;
};

template<typename T> struct remove_reference { using type = T; };
template<typename T> struct remove_reference<T&> { using type = T; };
template<typename T> struct remove_reference<T&&> { using type = T; };
template<typename T> using remove_reference_t = typename remove_reference<T>::type;
template<typename T> struct remove_cv { using type = T; };
template<typename T> struct remove_cv<const T> { using type = T; };
template<typename T> using remove_cv_t = typename remove_cv<T>::type;

template<typename T> constexpr T&& forward(remove_reference_t<T>& t) noexcept { return static_cast<T&&>(t); }
template<typename T> constexpr const T& as_const(T& t) noexcept { return t; }

template<typename T>
class vector   // MSVC STL vector: _Myfirst, _Mylast, _Myend
{
public:
    const T* begin() const noexcept { return _Myfirst; }
    const T* end() const noexcept { return _Mylast; }
    bool empty() const noexcept { return _Myfirst == _Mylast; }

private:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};

}

namespace entt {

using id_type = unsigned int;
enum class entity : unsigned int {};

struct hashed_string
{
    static constexpr id_type value(const char* str, std::size_t size) noexcept
    {
        id_type partial{ 2166136261u };
        for (; size; --size, ++str)
            partial = (partial ^ (*str)) * 16777619u;
        return partial;
    }
};

namespace internal {

struct type_seq final
{
    static id_type next() noexcept
    {
        static id_type value{};
        return value++;
    }
};

template<typename Type>
constexpr auto stripped_type_name() noexcept
{
    std::string_view pretty_function{ __FUNCSIG__ };
    auto first = pretty_function.find_first_not_of(' ', pretty_function.find_first_of('<') + 1);
    auto value = pretty_function.substr(first, pretty_function.find_last_of('>') - first);
    return value;
}

template<typename Type, std::size_t = stripped_type_name<Type>().find_first_of('.')>
static constexpr std::string_view type_name(int) noexcept
{
    constexpr auto value = stripped_type_name<Type>();
    return value;
}

template<typename Type, std::size_t = stripped_type_name<Type>().find_first_of('.')>
static constexpr id_type type_hash(int) noexcept
{
    constexpr auto stripped = stripped_type_name<Type>();
    constexpr auto value = hashed_string::value(stripped.data(), stripped.size());
    return value;
}

}

template<typename Type, typename = void>
struct type_seq final
{
    static id_type value() noexcept
    {
        static const id_type value = internal::type_seq::next();
        return value;
    }
};

template<typename Type, typename = void>
struct type_hash final
{
    static constexpr id_type value() noexcept { return internal::type_hash<Type>(0); }
};

template<typename Type, typename = void>
struct type_name final
{
    static constexpr std::string_view value() noexcept { return internal::type_name<Type>(0); }
};

class type_info final
{
    template<typename>
    friend type_info type_id() noexcept;

    type_info(id_type seq_v, id_type hash_v, std::string_view name_v) noexcept
    {
        seq_value = seq_v;
        hash_value = hash_v;
        name_value = name_v;
    }

public:
    type_info() noexcept
        : type_info({}, {}, {})
    {}

    type_info(const type_info&) noexcept = default;
    type_info(type_info&&) noexcept = default;
    type_info& operator=(const type_info&) noexcept = default;
    type_info& operator=(type_info&&) noexcept = default;

    bool operator==(const type_info& other) const noexcept { return hash_value == other.hash_value; }

private:
    id_type seq_value;
    id_type hash_value;
    std::string_view name_value;
};

template<typename Type>
type_info type_id() noexcept
{
    return type_info{
        type_seq<std::remove_cv_t<std::remove_reference_t<Type>>>::value(),
        type_hash<std::remove_cv_t<std::remove_reference_t<Type>>>::value(),
        type_name<std::remove_cv_t<std::remove_reference_t<Type>>>::value()
    };
}

class any
{
    enum class operation { COPY, MOVE, DTOR, COMP, ADDR, CADDR, REF, CREF, TYPE };
    struct storage_type { alignas(double) unsigned char data[sizeof(double[2])]; };   // aligned_storage_t
    using vtable_type = const void*(const operation, const any&, const void*);

public:
    type_info type() const noexcept
    {
        type_info info;
        vtable_type* fn = vtable;
        fn(operation::TYPE, *this, &info);
        return info;
    }

    const void* data() const noexcept
    {
        return vtable(operation::CADDR, *this, nullptr);
    }

    void* data() noexcept
    {
        vtable_type* fn = vtable;
        return const_cast<void*>(fn(operation::ADDR, *this, nullptr));
    }

private:
    vtable_type* vtable;
    union { const void* instance; storage_type storage; };
};

template<typename Type>
Type* any_cast(any* data) noexcept
{
    return (type_id<Type>() == data->type() ? static_cast<Type*>(data->data()) : nullptr);
}

template<typename Type>
Type any_cast(any& data) noexcept
{
    auto* const instance = any_cast<std::remove_reference_t<Type>>(&data);
#line 337 "package_cache\\entt\\3.6.0.2\\src\\entt\\core\\any.hpp"
    D2_ASSERT(instance);
    return static_cast<Type>(*instance);
}

template<typename Entity>
class basic_registry;

template<typename>
class delegate;

template<typename Ret, typename... Args>
class delegate<Ret(Args...)>
{
    using function_type = Ret(const void*, Args...);

public:
    Ret operator()(Args... args) const
    {
#line 291 "package_cache\\entt\\3.6.0.2\\src\\entt\\signal\\delegate.hpp"
        D2_ASSERT(fn);
        return fn(data, std::forward<Args>(args)...);
    }

private:
    function_type* fn;
    const void* data;
};

template<typename>
class sigh;

template<typename Ret, typename... Args>
class sigh<Ret(Args...)>
{
public:
    bool empty() const noexcept { return calls.empty(); }

    void publish(Args... args) const
    {
        for (auto&& call : std::as_const(calls))
            call(args...);
    }

private:
    std::vector<delegate<Ret(Args...)>> calls;
};

template<typename Entity, typename Type, typename = void>
class basic_storage
{
public:
    using entity_type = Entity;

    void remove(const entity_type* first, const entity_type* last);   // 0x00000001401CED80

private:
    unsigned long long aUnknown[7];
};

template<typename Type>
struct storage_adapter_mixin : Type
{
    using entity_type = typename Type::entity_type;

    template<typename It>
    void remove(basic_registry<entity_type>&, It first, It last)
    {
        Type::remove(first, last);
    }
};

template<typename Type>
struct sigh_storage_mixin : Type
{
    using entity_type = typename Type::entity_type;

    template<typename It>
    void remove(basic_registry<entity_type>& owner, It first, It last)
    {
        if (!destruction.empty())
        {
            for (auto it = first; it != last; ++it)
                destruction.publish(owner, *it);
        }

        Type::remove(owner, first, last);
    }

private:
    sigh<void(basic_registry<entity_type>&, const entity_type)> construction;
    sigh<void(basic_registry<entity_type>&, const entity_type)> destruction;
    sigh<void(basic_registry<entity_type>&, const entity_type)> update;
};

}

using StorageType = entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, std::integral_constant<unsigned int, 3656992298u>>>>;

// 0x000000014073F250
void sub_000000014073F250_PolyRemove(const void* pClosure, entt::any& any, entt::basic_registry<entt::entity>& owner, const entt::entity* first, const entt::entity* last)
{
    entt::any_cast<StorageType&>(any).remove(owner, first, last);
}
