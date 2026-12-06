// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// What the tests of <vlibcpp/type_traits.hpp> share: a matrix of types (the fundamental types, enumerations, classes of
// every kind the traits tell apart, unions, pointers, references, arrays, functions, member pointers, each with its
// cv-qualified and reference forms) and the machinery that checks a trait of vstd against the same trait of std over
// the whole matrix, in a static_assert.  The std traits are the oracle only where the standard defines the answer; the
// tests say so where vstd differs on purpose.

#ifndef VLIBCPP_TEST_TYPE_TRAITS_TYPES_HPP
#define VLIBCPP_TEST_TYPE_TRAITS_TYPES_HPP

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <version>

namespace vlibcpp_test {
namespace tt {

// Lists of types.

template <typename... Ts>
struct list
{
};

template <typename... As, typename... Bs>
constexpr list<As..., Bs...> cat2(list<As...>, list<Bs...>)
{
    return {};
}

template <typename... Ls>
struct cat_impl;

template <>
struct cat_impl<>
{
    using type = list<>;
};

template <typename L>
struct cat_impl<L>
{
    using type = L;
};

template <typename L1, typename L2, typename... Ls>
struct cat_impl<L1, L2, Ls...>
{
    using type = typename cat_impl<decltype(cat2(L1 {}, L2 {})), Ls...>::type;
};

template <typename... Ls>
using cat = typename cat_impl<Ls...>::type;

// T, T& and T&& for each T (a type that cannot be referred to, void, stays alone).
template <typename L>
struct with_refs_impl;

template <typename... Ts>
struct with_refs_impl<list<Ts...>>
{
    using type = list<Ts..., std::add_lvalue_reference_t<Ts>..., std::add_rvalue_reference_t<Ts>...>;
};

template <typename L>
using with_refs = typename with_refs_impl<L>::type;

// T, const T, volatile T and const volatile T for each T.
template <typename L>
struct with_cv_impl;

template <typename... Ts>
struct with_cv_impl<list<Ts...>>
{
    using type = list<Ts..., const Ts..., volatile Ts..., const volatile Ts...>;
};

template <typename L>
using with_cv = typename with_cv_impl<L>::type;

template <typename T>
using lref = std::add_lvalue_reference_t<T>;

template <typename T>
using rref = std::add_rvalue_reference_t<T>;

template <typename T>
using clref = std::add_lvalue_reference_t<const T>;

// Failing a static_assert that names the type: the call of a function that is not constexpr is the diagnostic.
template <typename... Ts>
void failed_for()
{
    std::abort();
}

template <typename... Ts>
constexpr bool check(bool ok)
{
    if (!ok)
    {
        failed_for<Ts...>();
    }

    return ok;
}

template <typename... Ts, typename F>
constexpr bool all_of(list<Ts...>, F f)
{
    return (f.template operator()<Ts>() && ...);
}

// The fundamental types.

#if defined(__SIZEOF_INT128__)
__extension__ typedef __int128 int128_type;
__extension__ typedef unsigned __int128 uint128_type;
#else
using int128_type = long long;
using uint128_type = unsigned long long;
#endif

// The classes.

struct empty
{
};

struct final_empty final
{
};

struct poly
{
    virtual void f()
    {
    }
};

struct abstract
{
    virtual void f() = 0;
};

struct abstract_vdtor
{
    virtual ~abstract_vdtor()
    {
    }

    virtual void f() = 0;
};

struct concrete : abstract
{
    void f() override
    {
    }
};

struct final_poly final : poly
{
    void f() override
    {
    }
};

struct vdtor
{
    virtual ~vdtor()
    {
    }
};

struct agg
{
    int a;
    double b;
};

struct non_agg
{
    explicit non_agg(int);

    int v;
};

struct tc_not_trivial
{
    int x {0};
};

struct not_trivially_copyable
{
    not_trivially_copyable(const not_trivially_copyable&);

    int x;
};

struct standard_layout
{
    int a;
    int b;
};

struct not_standard_layout
{
    int a;

    int get() const
    {
        return b;
    }

private:
    int b {0};
};

struct del_default
{
    del_default() = delete;
};

struct del_copy
{
    del_copy() = default;
    del_copy(const del_copy&) = delete;
    del_copy& operator=(const del_copy&) = delete;
};

struct move_only
{
    move_only() = default;
    move_only(move_only&&) = default;
    move_only& operator=(move_only&&) = default;
};

struct del_dtor
{
    ~del_dtor() = delete;
};

struct priv_dtor
{
private:
    ~priv_dtor();
};

struct throwing
{
    throwing() noexcept(false);
    throwing(const throwing&) noexcept(false);
    throwing(throwing&&) noexcept(false);
    throwing& operator=(const throwing&) noexcept(false);
    throwing& operator=(throwing&&) noexcept(false);
    ~throwing() noexcept(false);
};

struct nothrow_special
{
    nothrow_special() noexcept;
    nothrow_special(const nothrow_special&) noexcept;
    nothrow_special(nothrow_special&&) noexcept;
    nothrow_special& operator=(const nothrow_special&) noexcept;
    nothrow_special& operator=(nothrow_special&&) noexcept;
    ~nothrow_special() noexcept;
};

struct explicit_int
{
    explicit explicit_int(int);
};

struct implicit_int
{
    implicit_int(int);
};

struct nothrow_from_int
{
    nothrow_from_int(int) noexcept;
};

struct to_int
{
    operator int() const;
};

struct to_int_nothrow
{
    operator int() const noexcept;
};

struct base_a
{
};

struct pub_d : base_a
{
};

struct priv_d : private base_a
{
};

struct prot_d : protected base_a
{
};

struct left_a : base_a
{
};

struct right_a : base_a
{
};

struct ambiguous : left_a, right_a
{
};

struct vleft : virtual base_a
{
};

struct vright : virtual base_a
{
};

struct diamond : vleft, vright
{
};

struct deep : pub_d
{
};

struct with_ref
{
    int& r;
};

struct with_const
{
    const int c;
};

struct with_array
{
    int a[3];
};

struct padded
{
    char c;
    int i;
};

struct unpadded
{
    int a;
    int b;
};

struct with_float
{
    float f;
};

struct with_ptr
{
    int* p;
};

struct with_bitfield
{
    int a : 3;
    int b : 5;
};

struct with_empty_member
{
    empty e;
    int x;
};

struct nested_agg
{
    agg a;
    int x;
};

// A class with members for the pointers to members.
struct mem
{
    int i;
    double d;
    int arr[2];
    void f();
    void fc() const;
    void fv() volatile;
    void fcv() const volatile;
    void fl() &;
    void fr() &&;
    void fcl() const&;
    void fn() noexcept;
    void fcrn() const&& noexcept;
    int fi(int);
    void fva(int, ...);
    virtual void fvirt();
    static void fstatic();
};

// The unions.

union u_plain
{
    int a;
    float f;
};

union u_empty
{
};

struct nontrivial_member
{
    nontrivial_member()
    {
    }

    ~nontrivial_member()
    {
    }
};

union u_nontrivial
{
    nontrivial_member m;
    int i;
};

union u_class
{
    agg a;
    int i;
};

// The enumerations.

enum unscoped_enum
{
    ue_a,
    ue_b
};

enum class scoped_enum
{
    a,
    b
};

enum unscoped_u8 : unsigned char
{
    uu8_a
};

enum class scoped_s8 : signed char
{
    a
};

enum unscoped_i16 : short
{
    ui16_a
};

enum class scoped_u16 : unsigned short
{
    a
};

enum class scoped_u32 : unsigned
{
    a
};

enum class scoped_i64 : long long
{
    a
};

enum class scoped_u64 : unsigned long long
{
    a
};

enum class scoped_bool : bool
{
    a
};

enum class scoped_char : char
{
    a
};

enum unscoped_wchar : wchar_t
{
    uw_a
};

enum class scoped_char8 : char8_t
{
    a
};

enum unscoped_negative
{
    un_a = -1,
    un_b = 1
};

enum unscoped_big
{
    ub_a = 0x7fffffff,
    ub_b = 0x7fffffff + 1LL
};

enum unscoped_empty
{
};

enum class scoped_empty
{
};

// The functions.

using fn_void = void();
using fn_int = int(int);
using fn_two = double(int, double);
using fn_variadic = int(int, ...);
using fn_noexcept = void() noexcept;
using fn_const = void() const;
using fn_volatile = void() volatile;
using fn_const_volatile = void() const volatile;
using fn_lref = void() &;
using fn_rref = void() &&;
using fn_const_lref = void() const&;
using fn_cv_rref_noexcept = void() const volatile&& noexcept;
using fn_returns_fn_ptr = fn_void* (*)(int);
using fn_agg = agg(agg);

// The lists.

using void_types = list<void, const void, volatile void, const volatile void>;

using integer_types = list<bool, char, signed char, unsigned char, wchar_t, char8_t, char16_t, char32_t, short,
                           unsigned short, int, unsigned, long, unsigned long, long long, unsigned long long,
                           int128_type, uint128_type>;

using floating_types = list<float, double, long double>;

using fundamental_types = cat<void_types, list<std::nullptr_t>, integer_types, floating_types>;

using enum_types = list<unscoped_enum, scoped_enum, unscoped_u8, scoped_s8, unscoped_i16, scoped_u16, scoped_u32,
                        scoped_i64, scoped_u64, scoped_bool, scoped_char, unscoped_wchar, scoped_char8,
                        unscoped_negative, unscoped_big, unscoped_empty, scoped_empty>;

using class_types =
    list<empty, final_empty, poly, abstract, abstract_vdtor, concrete, final_poly, vdtor, agg, non_agg, tc_not_trivial,
         not_trivially_copyable, standard_layout, not_standard_layout, del_default, del_copy, move_only, del_dtor,
         priv_dtor, throwing, nothrow_special, explicit_int, implicit_int, nothrow_from_int, to_int, to_int_nothrow,
         base_a, pub_d, priv_d, prot_d, left_a, right_a, ambiguous, vleft, vright, diamond, deep, with_ref, with_const,
         with_array, padded, unpadded, with_float, with_ptr, with_bitfield, with_empty_member, nested_agg, mem,
         std::string, std::unique_ptr<int>, std::pair<int, int>>;

using union_types = list<u_plain, u_empty, u_nontrivial, u_class>;

using array_types = list<int[3], int[], int[2][3], int[][3], char[1], empty[2], poly[2], void* [3], agg[],
                         unscoped_enum[2], int* [2], fn_void* [2], not_trivially_copyable[1], del_default[1]>;

using function_types = list<fn_void, fn_int, fn_two, fn_variadic, fn_noexcept, fn_const, fn_volatile,
                            fn_const_volatile, fn_lref, fn_rref, fn_const_lref, fn_cv_rref_noexcept, fn_agg>;

using pointer_types = list<int*, void*, const void*, const int*, volatile int*, int**, agg*, poly*, abstract*, mem*,
                           int (*)[3], int (*)[], fn_void*, fn_int*, fn_variadic*, fn_noexcept*, fn_returns_fn_ptr,
                           int* const, int* volatile, const volatile char* const volatile>;

using member_pointer_types =
    list<int mem::*, double mem::*, const int mem::*, int (mem::*)[2], int agg::*, void (mem::*)(), void (mem::*)() const,
         void (mem::*)() volatile, void (mem::*)() const volatile, void (mem::*)() &, void (mem::*)() &&,
         void (mem::*)() const&, void (mem::*)() noexcept, void (mem::*)() const&& noexcept, int (mem::*)(int),
         void (mem::*)(int, ...), void (mem::*)() const volatile&& noexcept, int (mem::* const)(int),
         void (mem::*)() const, void (pub_d::*)(), int base_a::*>;

using object_like_types = cat<fundamental_types, enum_types, class_types, union_types, array_types, pointer_types,
                              member_pointer_types, function_types>;

// Every type of the matrix: each type, its const, volatile and const volatile forms; and, of the unqualified types,
// the references to them.  Types are repeated (a reference ignores cv, a function ignores it too); that is harmless.
using unqualified_types = cat<fundamental_types, enum_types, class_types, union_types, array_types, pointer_types,
                              member_pointer_types, function_types>;

#if defined(__EDG__)
// cerastes's front end evaluates these matrices slowly (minutes per file): there, the cv forms are those of the
// fundamental types only, and the references those of a few types.
using all_types =
    cat<unqualified_types, with_cv<fundamental_types>, with_refs<list<int, void, int*, agg, void(), int[3]>>>;
#else
using all_types = cat<with_cv<unqualified_types>, with_refs<unqualified_types>>;
#endif

// The types of the binary matrices (pairs): about fifty, so that the product stays small.  std::string is not among
// them: with void as the argument, libc++ 21's constructor templates of std::string are a hard error.
#if defined(__EDG__)
// Fewer under cerastes's front end, which evaluates the products slowly.
using pair_types = list<void, std::nullptr_t, bool, int, const int, long, double, int&, int&&, int*, const void*,
                        unscoped_enum, scoped_enum, int[3], fn_void*, empty, agg, poly, concrete, pub_d, to_int,
                        implicit_int, explicit_int, move_only, int mem::*, const char*>;
#else
using pair_types =
    list<void, const void, std::nullptr_t, bool, char, signed char, unsigned char, wchar_t, char16_t, short, int,
         const int, volatile int, unsigned, long, unsigned long long, float, double, long double, int&, int&&, const int&,
         const int&&, int*, const int*, void*, const void*, int* const, unscoped_enum, scoped_enum, scoped_u16,
         int[3], int[], int (&)[3], int (*)[3], fn_void, fn_void*, fn_void&, fn_int*, empty, agg, poly, abstract,
         concrete, base_a, pub_d, priv_d, to_int, implicit_int, explicit_int, move_only, del_copy, int mem::*,
         void (mem::*)(), const char*, const char[4], std::unique_ptr<int>>;
#endif

} // namespace tt
} // namespace vlibcpp_test

// The checks.  Each is a static_assert over a list (or two) of types; a failure shows the type in the "call to non-constexpr
// function failed_for<...>" note of the diagnostic.

// A static_assert that EXPR (an expression of T) holds for every T of the list.
#define VLIBCPP_CHECK_FOR_ALL(LIST, ...)                                                          \
    static_assert(::vlibcpp_test::tt::all_of(LIST {}, []<typename T>() constexpr {                  \
        return ::vlibcpp_test::tt::check<T>(__VA_ARGS__);                                         \
    }))

// The same for every pair T, U of the two lists.
#define VLIBCPP_CHECK_FOR_ALL_PAIRS(LIST1, LIST2, ...)                                            \
    static_assert(::vlibcpp_test::tt::all_of(LIST1 {}, []<typename T>() constexpr {                 \
        return ::vlibcpp_test::tt::all_of(LIST2 {}, []<typename U>() constexpr {                    \
            return ::vlibcpp_test::tt::check<T, U>(__VA_ARGS__);                                  \
        });                                                                                       \
    }))

// The same for every triple.
#define VLIBCPP_CHECK_FOR_ALL_TRIPLES(LIST1, LIST2, LIST3, ...)                                   \
    static_assert(::vlibcpp_test::tt::all_of(LIST1 {}, []<typename T>() constexpr {                 \
        return ::vlibcpp_test::tt::all_of(LIST2 {}, []<typename U>() constexpr {                    \
            return ::vlibcpp_test::tt::all_of(LIST3 {}, []<typename V>() constexpr {                \
                return ::vlibcpp_test::tt::check<T, U, V>(__VA_ARGS__);                           \
            });                                                                                   \
        });                                                                                       \
    }))

// A unary trait that answers a bool: vstd::NAME_v and vstd::NAME<T>::value agree with std's, and vstd::NAME<T> derives
// from vstd::bool_constant of the answer.
#define VLIBCPP_CHECK_UNARY(LIST, NAME)                                                           \
    VLIBCPP_CHECK_FOR_ALL(LIST, vstd::NAME##_v<T> == std::NAME##_v<T> &&                         \
                                    vstd::NAME<T>::value == std::NAME<T>::value &&               \
                                    std::is_base_of_v<vstd::bool_constant<std::NAME##_v<T>>, vstd::NAME<T>>)

// A binary trait that answers a bool.
#define VLIBCPP_CHECK_BINARY(LIST1, LIST2, NAME)                                                  \
    VLIBCPP_CHECK_FOR_ALL_PAIRS(LIST1, LIST2, vstd::NAME##_v<T, U> == std::NAME##_v<T, U> &&     \
                                    vstd::NAME<T, U>::value == std::NAME<T, U>::value &&         \
                                    std::is_base_of_v<vstd::bool_constant<std::NAME##_v<T, U>>,  \
                                                      vstd::NAME<T, U>>)

// A transformation with an alias NAME_t and a member type.
#define VLIBCPP_CHECK_TRANSFORM(LIST, NAME)                                                       \
    VLIBCPP_CHECK_FOR_ALL(LIST, std::is_same_v<vstd::NAME##_t<T>, std::NAME##_t<T>> &&           \
                                    std::is_same_v<typename vstd::NAME<T>::type, typename std::NAME<T>::type>)


#endif // VLIBCPP_TEST_TYPE_TRAITS_TYPES_HPP
