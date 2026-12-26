#pragma once

#include <cstddef>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

namespace vector_test
{
struct AllocationState
{
    std::ptrdiff_t live_slots = 0;
    int live_elements = 0;
    bool fail_allocation = false;
    AllocationState* copy_target = nullptr;
};

template <class T, bool Propagate = false>
struct TrackingAllocator
{
    using value_type = T;
    using propagate_on_container_copy_assignment = std::bool_constant<Propagate>;
    using propagate_on_container_move_assignment = std::bool_constant<Propagate>;
    using propagate_on_container_swap = std::bool_constant<Propagate>;
    using is_always_equal = std::false_type;

    template <class U>
    struct rebind
    {
        using other = TrackingAllocator<U, Propagate>;
    };

    AllocationState* state;

    explicit TrackingAllocator(AllocationState& state) noexcept
        : state(&state)
    {}

    template <class U>
    TrackingAllocator(TrackingAllocator<U, Propagate> const& other) noexcept
        : state(other.state)
    {}

    T* allocate(std::size_t count)
    {
        if (state->fail_allocation)
        {
            throw std::bad_alloc{};
        }
        auto* data = std::allocator<T>{}.allocate(count);
        state->live_slots += static_cast<std::ptrdiff_t>(count);
        return data;
    }

    void deallocate(T* data, std::size_t count) noexcept
    {
        state->live_slots -= static_cast<std::ptrdiff_t>(count);
        std::allocator<T>{}.deallocate(data, count);
    }

    template <class U, class... Args>
    void construct(U* address, Args&&... args)
    {
        std::construct_at(address, std::forward<Args>(args)...);
        ++state->live_elements;
    }

    template <class U>
    void destroy(U* address)
    {
        std::destroy_at(address);
        --state->live_elements;
    }

    TrackingAllocator select_on_container_copy_construction() const noexcept
    {
        return TrackingAllocator{state->copy_target ? *state->copy_target : *state};
    }

    template <class U>
    bool operator==(TrackingAllocator<U, Propagate> const& other) const noexcept
    {
        return state == other.state;
    }
};
} // namespace vector_test
