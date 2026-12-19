#pragma once

#include <cstddef>
#include <functional>
#include <iterator>
#include <queue>
#include <type_traits>
#include <utility>
#include <vector>

namespace generic {

namespace detail {

template <typename Value, typename Compare>
void placeCard(std::vector<std::vector<Value>>& piles, const Value& value, Compare& compare) {
    std::size_t left = 0;
    std::size_t right = piles.size();

    while (left < right) {
        const std::size_t middle = left + (right - left) / 2;
        const Value& top = piles[middle].back();
        if (compare(value, top)) {
            right = middle;
        } else {
            left = middle + 1;
        }
    }

    if (left == piles.size()) {
        piles.emplace_back();
    }
    piles[left].push_back(value);
}

template <typename Value, typename Compare>
std::vector<Value> mergePiles(std::vector<std::vector<Value>>& piles, Compare& compare) {
    const auto heapOrder = [&piles, &compare](std::size_t left, std::size_t right) {
        const Value& leftValue = piles[left].back();
        const Value& rightValue = piles[right].back();
        if (compare(rightValue, leftValue)) {
            return true;
        }
        if (compare(leftValue, rightValue)) {
            return false;
        }
        return left > right;
    };

    std::priority_queue<std::size_t, std::vector<std::size_t>, decltype(heapOrder)> heap(heapOrder);
    for (std::size_t index = 0; index < piles.size(); ++index) {
        heap.push(index);
    }

    std::vector<Value> merged;
    while (!heap.empty()) {
        const std::size_t index = heap.top();
        heap.pop();
        merged.push_back(std::move(piles[index].back()));
        piles[index].pop_back();
        if (!piles[index].empty()) {
            heap.push(index);
        }
    }
    return merged;
}

template <typename Iterator, typename Compare>
void patienceSortRange(Iterator first, Iterator last, Compare compare) {
    if (first == last) {
        return;
    }

    using Value = typename std::iterator_traits<Iterator>::value_type;
    std::vector<Value> input(first, last);
    std::vector<std::vector<Value>> piles;

    for (const Value& value : input) {
        placeCard(piles, value, compare);
    }

    std::vector<Value> sorted = mergePiles(piles, compare);
    Iterator output = first;
    for (Value& value : sorted) {
        *output = std::move(value);
        ++output;
    }
}

} // namespace detail

template <typename Iterator, typename Compare = std::less<>>
void patienceSort(Iterator first, Iterator last, Compare compare = Compare{}) {
    detail::patienceSortRange(first, last, std::move(compare));
}

template <typename T, std::size_t Size, typename Compare = std::less<>,
          typename = std::enable_if_t<std::is_invocable_v<Compare&, const T&, const T&>>>
void patienceSort(T (&items)[Size], Compare compare = Compare{}) {
    patienceSort(std::begin(items), std::end(items), std::move(compare));
}

template <typename T, typename Allocator, typename Compare = std::less<>,
          typename = std::enable_if_t<std::is_invocable_v<Compare&, const T&, const T&>>>
void patienceSort(std::vector<T, Allocator>& items, Compare compare = Compare{}) {
    patienceSort(items.begin(), items.end(), std::move(compare));
}

} // namespace generic
