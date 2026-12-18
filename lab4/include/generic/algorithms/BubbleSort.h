#pragma once

#include <cstddef>
#include <functional>
#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>

namespace generic {

namespace detail {

template <typename Iterator, typename Compare>
void bubbleSortRange(Iterator first, Iterator last, Compare compare) {
    if (first == last) {
        return;
    }

    Iterator sortedEnd = last;
    while (sortedEnd != first) {
        Iterator previous = first;
        Iterator current = first;
        ++current;
        bool swapped = false;

        for (; current != sortedEnd; ++previous, ++current) {
            if (compare(*current, *previous)) {
                using std::iter_swap;
                iter_swap(previous, current);
                swapped = true;
            }
        }

        sortedEnd = previous;
        if (!swapped) {
            break;
        }
    }
}

} // namespace detail

template <typename Iterator, typename Compare = std::less<>>
void bubbleSort(Iterator first, Iterator last, Compare compare = Compare{}) {
    detail::bubbleSortRange(first, last, std::move(compare));
}

template <typename T, std::size_t Size, typename Compare = std::less<>,
          typename = std::enable_if_t<std::is_invocable_v<Compare&, const T&, const T&>>>
void bubbleSort(T (&items)[Size], Compare compare = Compare{}) {
    bubbleSort(std::begin(items), std::end(items), std::move(compare));
}

template <typename T, typename Allocator, typename Compare = std::less<>,
          typename = std::enable_if_t<std::is_invocable_v<Compare&, const T&, const T&>>>
void bubbleSort(std::vector<T, Allocator>& items, Compare compare = Compare{}) {
    bubbleSort(items.begin(), items.end(), std::move(compare));
}

} // namespace generic
