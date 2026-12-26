#pragma once

namespace vector_test
{
struct ElementError
{};

struct Counts
{
    int live = 0;
    int transfers = 0;
    int transfers_before_throw = -1;
};

struct Element
{
    Counts* counts;
    int value;

    Element(Counts& counts, int value)
        : counts(&counts)
        , value(value)
    {
        ++counts.live;
    }

    Element(Element const& other)
        : counts(other.counts)
        , value(other.value)
    {
        record_transfer();
    }

    Element(Element&& other)
        : counts(other.counts)
        , value(other.value)
    {
        record_transfer();
        other.value = -1;
    }

    Element& operator=(Element const&) = default;
    Element& operator=(Element&&) = default;

    ~Element()
    {
        --counts->live;
    }

    void record_transfer()
    {
        if (counts->transfers_before_throw == 0)
        {
            throw ElementError{};
        }
        if (counts->transfers_before_throw > 0)
        {
            --counts->transfers_before_throw;
        }
        ++counts->live;
        ++counts->transfers;
    }
};
} // namespace vector_test
