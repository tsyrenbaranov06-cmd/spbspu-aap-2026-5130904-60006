#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace baranov
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept = default;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape();
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void preappend(const Shape& shape);
    void append(const Shape& shape);
    void add(std::size_t index, const Shape& shape);
    bool remove(std::size_t index) noexcept;
    bool dropFirst() noexcept;
    bool dropLast() noexcept;
    void clear() noexcept;
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape** shapes_ = nullptr;
    std::size_t size_ = 0;
    void swap(CompositeShape& other) noexcept;
    std::size_t lastIndex() const;
  };
}

#endif

