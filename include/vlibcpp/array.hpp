// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// <vlibcpp/array.hpp>: vstd::array, the counterpart of std::array.  Every function carries a cerastes contract.  The
// value postconditions are stated for the element types whose == is built in (see detail/contracts.hpp); for the other
// element types they say nothing.

#ifndef VLIBCPP_ARRAY_HPP
#define VLIBCPP_ARRAY_HPP

#include <vlibcpp/detail/config.hpp>
#include <vlibcpp/detail/contracts.hpp>
#include <vlibcpp/detail/synth_three_way.hpp>

#include <compare>
#include <cstddef>
#include <cstdlib>
#include <initializer_list>
#include <iterator>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace vstd {

template <typename T, std::size_t N>
struct array
{
    using value_type = T;
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using iterator = T*;
    using const_iterator = const T*;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    // Public, so that the class is an aggregate, and declared before every member function, because a contract names
    // only the members declared before it.  Not part of the documented interface.
    T elems_[N];

    constexpr void fill(const T& u)
        CERASTES_ENSURES(cerastes_forall(detail::contract_value_at<T, N>, elems_, u))
    {
        std::size_t i {0U};
        CERASTES_INVARIANT(i <= N)
        CERASTES_INVARIANT(cerastes_forall(detail::contract_value_below<T>, elems_, u, i))
        CERASTES_DECREASES(N - i)
        while (i < N)
        {
            elems_[i] = u;
            ++i;
        }
    }

    constexpr void swap(array& y) noexcept(std::is_nothrow_swappable_v<T>)
        CERASTES_ENSURES(cerastes_forall(detail::contract_swapped_at<T, N>, elems_, y.elems_, cerastes_old(elems_),
                                         cerastes_old(y.elems_)))
    {
        using std::swap;
        std::size_t i {0U};
        CERASTES_INVARIANT(i <= N)
        CERASTES_DECREASES(N - i)
        while (i < N)
        {
            swap(elems_[i], y.elems_[i]);
            ++i;
        }
    }

    constexpr iterator begin() noexcept
        CERASTES_ENSURES(r, r == elems_)
    {
        return elems_;
    }

    constexpr const_iterator begin() const noexcept
        CERASTES_ENSURES(r, r == elems_)
    {
        return elems_;
    }

    constexpr iterator end() noexcept
        CERASTES_ENSURES(r, r == elems_ + N)
    {
        return elems_ + N;
    }

    constexpr const_iterator end() const noexcept
        CERASTES_ENSURES(r, r == elems_ + N)
    {
        return elems_ + N;
    }

    constexpr reverse_iterator rbegin() noexcept
        CERASTES_ENSURES(r, r.base() == elems_ + N)
    {
        return reverse_iterator {elems_ + N};
    }

    constexpr const_reverse_iterator rbegin() const noexcept
        CERASTES_ENSURES(r, r.base() == elems_ + N)
    {
        return const_reverse_iterator {elems_ + N};
    }

    constexpr reverse_iterator rend() noexcept
        CERASTES_ENSURES(r, r.base() == elems_)
    {
        return reverse_iterator {elems_};
    }

    constexpr const_reverse_iterator rend() const noexcept
        CERASTES_ENSURES(r, r.base() == elems_)
    {
        return const_reverse_iterator {elems_};
    }

    constexpr const_iterator cbegin() const noexcept
        CERASTES_ENSURES(r, r == elems_)
    {
        return elems_;
    }

    constexpr const_iterator cend() const noexcept
        CERASTES_ENSURES(r, r == elems_ + N)
    {
        return elems_ + N;
    }

    constexpr const_reverse_iterator crbegin() const noexcept
        CERASTES_ENSURES(r, r.base() == elems_ + N)
    {
        return const_reverse_iterator {elems_ + N};
    }

    constexpr const_reverse_iterator crend() const noexcept
        CERASTES_ENSURES(r, r.base() == elems_)
    {
        return const_reverse_iterator {elems_};
    }

    constexpr size_type size() const noexcept
        CERASTES_ENSURES(r, r == N)
    {
        return N;
    }

    constexpr size_type max_size() const noexcept
        CERASTES_ENSURES(r, r == N)
    {
        return N;
    }

    [[nodiscard]] constexpr bool empty() const noexcept
        CERASTES_ENSURES(r, !r)
    {
        return false;
    }

    constexpr reference operator[](size_type n)
        CERASTES_REQUIRES(n < N)
        CERASTES_ENSURES(r, &r == &elems_[n])
    {
        return elems_[n];
    }

    constexpr const_reference operator[](size_type n) const
        CERASTES_REQUIRES(n < N)
        CERASTES_ENSURES(r, &r == &elems_[n])
    {
        return elems_[n];
    }

    constexpr reference at(size_type n)
        CERASTES_ENSURES(r, n < N && &r == &elems_[n])
    {
        if (n >= N)
        {
            throw std::out_of_range("vstd::array::at: the index is out of range");
        }
        return elems_[n];
    }

    constexpr const_reference at(size_type n) const
        CERASTES_ENSURES(r, n < N && &r == &elems_[n])
    {
        if (n >= N)
        {
            throw std::out_of_range("vstd::array::at: the index is out of range");
        }
        return elems_[n];
    }

    constexpr reference front()
        CERASTES_ENSURES(r, &r == &elems_[0])
    {
        return elems_[0];
    }

    constexpr const_reference front() const
        CERASTES_ENSURES(r, &r == &elems_[0])
    {
        return elems_[0];
    }

    constexpr reference back()
        CERASTES_ENSURES(r, &r == &elems_[N - 1U])
    {
        return elems_[N - 1U];
    }

    constexpr const_reference back() const
        CERASTES_ENSURES(r, &r == &elems_[N - 1U])
    {
        return elems_[N - 1U];
    }

    constexpr T* data() noexcept
        CERASTES_ENSURES(r, r == elems_)
    {
        return elems_;
    }

    constexpr const T* data() const noexcept
        CERASTES_ENSURES(r, r == elems_)
    {
        return elems_;
    }
};

namespace detail {

// The type of the one member of the array of no elements.
struct array_no_elements
{
};

} // namespace detail

// The array of no elements has no element, so `vstd::array<T, 0> a {};` is valid for any T.  Its one member is of an
// empty aggregate type, so that `{{}}` and `= {{}}` are valid too, as with the standard libraries: generic code writes
// `array<T, sizeof...(xs)> {{xs...}}`, which is `{{}}` for an empty pack.
template <typename T>
struct array<T, 0>
{
    using value_type = T;
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using iterator = T*;
    using const_iterator = const T*;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    // Public, so that the class is an aggregate; not part of the documented interface.
    detail::array_no_elements elems_;

    // fill and swap of no elements change nothing, so they carry no contract.
    constexpr void fill(const T&)
    {
    }

    constexpr void swap(array&) noexcept
    {
    }

    constexpr iterator begin() noexcept
        CERASTES_ENSURES(r, r == nullptr)
    {
        return nullptr;
    }

    constexpr const_iterator begin() const noexcept
        CERASTES_ENSURES(r, r == nullptr)
    {
        return nullptr;
    }

    constexpr iterator end() noexcept
        CERASTES_ENSURES(r, r == nullptr)
    {
        return nullptr;
    }

    constexpr const_iterator end() const noexcept
        CERASTES_ENSURES(r, r == nullptr)
    {
        return nullptr;
    }

    constexpr reverse_iterator rbegin() noexcept
        CERASTES_ENSURES(r, r.base() == nullptr)
    {
        return reverse_iterator {nullptr};
    }

    constexpr const_reverse_iterator rbegin() const noexcept
        CERASTES_ENSURES(r, r.base() == nullptr)
    {
        return const_reverse_iterator {nullptr};
    }

    constexpr reverse_iterator rend() noexcept
        CERASTES_ENSURES(r, r.base() == nullptr)
    {
        return reverse_iterator {nullptr};
    }

    constexpr const_reverse_iterator rend() const noexcept
        CERASTES_ENSURES(r, r.base() == nullptr)
    {
        return const_reverse_iterator {nullptr};
    }

    constexpr const_iterator cbegin() const noexcept
        CERASTES_ENSURES(r, r == nullptr)
    {
        return nullptr;
    }

    constexpr const_iterator cend() const noexcept
        CERASTES_ENSURES(r, r == nullptr)
    {
        return nullptr;
    }

    constexpr const_reverse_iterator crbegin() const noexcept
        CERASTES_ENSURES(r, r.base() == nullptr)
    {
        return const_reverse_iterator {nullptr};
    }

    constexpr const_reverse_iterator crend() const noexcept
        CERASTES_ENSURES(r, r.base() == nullptr)
    {
        return const_reverse_iterator {nullptr};
    }

    constexpr size_type size() const noexcept
        CERASTES_ENSURES(r, r == 0U)
    {
        return 0U;
    }

    constexpr size_type max_size() const noexcept
        CERASTES_ENSURES(r, r == 0U)
    {
        return 0U;
    }

    [[nodiscard]] constexpr bool empty() const noexcept
        CERASTES_ENSURES(r, r)
    {
        return true;
    }

    // The standard leaves operator[], front and back of an empty array undefined; this one aborts, which keeps UBSan
    // and -Wnull-dereference quiet.
    constexpr reference operator[](size_type)
        CERASTES_REQUIRES(false)
    {
        std::abort();
    }

    constexpr const_reference operator[](size_type) const
        CERASTES_REQUIRES(false)
    {
        std::abort();
    }

    constexpr reference at(size_type)
        CERASTES_ENSURES(false)
    {
        throw std::out_of_range("vstd::array::at: the index is out of range");
    }

    constexpr const_reference at(size_type) const
        CERASTES_ENSURES(false)
    {
        throw std::out_of_range("vstd::array::at: the index is out of range");
    }

    constexpr reference front()
        CERASTES_REQUIRES(false)
    {
        std::abort();
    }

    constexpr const_reference front() const
        CERASTES_REQUIRES(false)
    {
        std::abort();
    }

    constexpr reference back()
        CERASTES_REQUIRES(false)
    {
        std::abort();
    }

    constexpr const_reference back() const
        CERASTES_REQUIRES(false)
    {
        std::abort();
    }

    constexpr T* data() noexcept
        CERASTES_ENSURES(r, r == nullptr)
    {
        return nullptr;
    }

    constexpr const T* data() const noexcept
        CERASTES_ENSURES(r, r == nullptr)
    {
        return nullptr;
    }
};

namespace detail {

// The type of the deduction guide: every initializer must have the type of the first.
template <typename T, typename... U>
struct array_deduction
{
    static_assert((std::is_same_v<T, U> && ...), "vstd::array: deduction needs every initializer to have the same type");

    using type = T;
};

} // namespace detail

template <typename T, typename... U>
array(T, U...) -> array<typename detail::array_deduction<T, U...>::type, 1U + sizeof...(U)>;

// The comparison of the elements with == is the user's, as in a standard library header: -Wfloat-equal is not reported
// for an array of floating-point numbers.  The cerastes front end emulates Clang but rejects the GCC pragma (in
// cerastes verify, "unrecognized GCC pragma" is an error), so it does not see it.
#if (defined(__GNUC__) || defined(__clang__)) && !defined(__CERASTES__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wfloat-equal"
#endif

template <typename T, std::size_t N>
constexpr bool operator==(const array<T, N>& x, const array<T, N>& y)
    CERASTES_ENSURES(r, !r || cerastes_forall(detail::contract_equal_at<T, T, N>, x.elems_, y.elems_))
{
    std::size_t i {0U};
    CERASTES_INVARIANT(i <= N)
    CERASTES_INVARIANT(cerastes_forall(detail::contract_equal_below<T, T>, x.elems_, y.elems_, i))
    CERASTES_DECREASES(N - i)
    while (i < N)
    {
        if (!(x.elems_[i] == y.elems_[i]))
        {
            return false;
        }
        ++i;
    }
    return true;
}

#if (defined(__GNUC__) || defined(__clang__)) && !defined(__CERASTES__)
#  pragma GCC diagnostic pop
#endif

template <typename T>
constexpr bool operator==(const array<T, 0>&, const array<T, 0>&)
    CERASTES_ENSURES(r, r)
{
    return true;
}

template <typename T, std::size_t N>
constexpr detail::synth_three_way_result<T> operator<=>(const array<T, N>& x, const array<T, N>& y)
    CERASTES_ENSURES(r, !(r == std::strong_ordering::equal) ||
                        cerastes_forall(detail::contract_equal_at<T, T, N>, x.elems_, y.elems_))
{
    using result_type = detail::synth_three_way_result<T>;
    std::size_t i {0U};
    CERASTES_INVARIANT(i <= N)
    CERASTES_INVARIANT(cerastes_forall(detail::contract_equal_below<T, T>, x.elems_, y.elems_, i))
    CERASTES_DECREASES(N - i)
    while (i < N)
    {
        const auto c {detail::synth_three_way(x.elems_[i], y.elems_[i])};
        if (c != 0)
        {
            return c;
        }
        ++i;
    }
    return static_cast<result_type>(std::strong_ordering::equal);
}

template <typename T>
constexpr detail::synth_three_way_result<T> operator<=>(const array<T, 0>&, const array<T, 0>&)
    CERASTES_ENSURES(r, r == std::strong_ordering::equal)
{
    return static_cast<detail::synth_three_way_result<T>>(std::strong_ordering::equal);
}

template <typename T, std::size_t N>
constexpr void swap(array<T, N>& x, array<T, N>& y) noexcept(noexcept(x.swap(y)))
    CERASTES_ENSURES(cerastes_forall(detail::contract_swapped_at<T, N>, x.elems_, y.elems_, cerastes_old(x.elems_),
                                     cerastes_old(y.elems_)))
    requires (N == 0U || std::is_swappable_v<T>)
{
    x.swap(y);
}

template <typename T>
constexpr void swap(array<T, 0>&, array<T, 0>&) noexcept
{
}

namespace detail {

template <typename T, std::size_t N, std::size_t... I>
constexpr array<std::remove_cv_t<T>, N> to_array_copy(T (&a)[N], std::index_sequence<I...>)
    CERASTES_ENSURES(r, cerastes_forall(detail::contract_equal_at<std::remove_cv_t<T>, T, N>, r.elems_, a))
{
    return array<std::remove_cv_t<T>, N> {{a[I]...}};
}

template <typename T, std::size_t N, std::size_t... I>
constexpr array<std::remove_cv_t<T>, N> to_array_move(T (&&a)[N], std::index_sequence<I...>)
    CERASTES_ENSURES(r, cerastes_forall(detail::contract_equal_at<std::remove_cv_t<T>, T, N>, r.elems_, cerastes_old(a)))
{
    return array<std::remove_cv_t<T>, N> {{std::move(a[I])...}};
}

} // namespace detail

template <typename T, std::size_t N>
constexpr array<std::remove_cv_t<T>, N> to_array(T (&a)[N])
    CERASTES_ENSURES(r, cerastes_forall(detail::contract_equal_at<std::remove_cv_t<T>, T, N>, r.elems_, a))
{
    static_assert(!std::is_array_v<T>, "vstd::to_array: the element type is an array");
    static_assert(std::is_constructible_v<T, T&>, "vstd::to_array: the element type is not copy constructible");
    return detail::to_array_copy(a, std::make_index_sequence<N> {});
}

template <typename T, std::size_t N>
constexpr array<std::remove_cv_t<T>, N> to_array(T (&&a)[N])
    CERASTES_ENSURES(r, cerastes_forall(detail::contract_equal_at<std::remove_cv_t<T>, T, N>, r.elems_, cerastes_old(a)))
{
    static_assert(!std::is_array_v<T>, "vstd::to_array: the element type is an array");
    static_assert(std::is_move_constructible_v<T>, "vstd::to_array: the element type is not move constructible");
    return detail::to_array_move(std::move(a), std::make_index_sequence<N> {});
}

template <std::size_t I, typename T, std::size_t N>
constexpr T& get(array<T, N>& a) noexcept
    CERASTES_ENSURES(r, &r == &a.elems_[I])
{
    static_assert(I < N, "vstd::get: the index is out of range");
    return a.elems_[I];
}

template <std::size_t I, typename T, std::size_t N>
constexpr T&& get(array<T, N>&& a) noexcept
    CERASTES_ENSURES(r, &r == &a.elems_[I])
{
    static_assert(I < N, "vstd::get: the index is out of range");
    return std::move(a.elems_[I]);
}

template <std::size_t I, typename T, std::size_t N>
constexpr const T& get(const array<T, N>& a) noexcept
    CERASTES_ENSURES(r, &r == &a.elems_[I])
{
    static_assert(I < N, "vstd::get: the index is out of range");
    return a.elems_[I];
}

template <std::size_t I, typename T, std::size_t N>
constexpr const T&& get(const array<T, N>&& a) noexcept
    CERASTES_ENSURES(r, &r == &a.elems_[I])
{
    static_assert(I < N, "vstd::get: the index is out of range");
    return std::move(a.elems_[I]);
}

} // namespace vstd

namespace std {

template <typename T, size_t N>
struct tuple_size<vstd::array<T, N>> : integral_constant<size_t, N>
{
};

template <size_t I, typename T, size_t N>
struct tuple_element<I, vstd::array<T, N>>
{
    static_assert(I < N, "tuple_element of vstd::array: the index is out of range");

    using type = T;
};

} // namespace std

#endif // VLIBCPP_ARRAY_HPP
