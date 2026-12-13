#include "composite-shape.hpp"
#include <limits>
#include <stdexcept>
#include <utility>

namespace baranov
{
  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(other.empty() ? nullptr : new Shape*[other.size_])
  {
    try
    {
      for (; size_ < other.size_; ++size_)
      {
        shapes_[size_] = other.shapes_[size_]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept
  {
    swap(other);
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (size_ == std::numeric_limits< std::size_t >::max() / sizeof(Shape*))
    {
      throw std::length_error("Too many shapes");
    }
    Shape** const expanded = new Shape*[size_ + 1];
    try
    {
      expanded[index] = shape.clone();
    }
    catch (...)
    {
      delete[] expanded;
      throw;
    }
    for (std::size_t i = 0; i < size_; ++i)
    {
      expanded[i < index ? i : i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = expanded;
    ++size_;
  }

  bool CompositeShape::remove(std::size_t index) noexcept
  {
    if (index >= size_)
    {
      return false;
    }
    delete shapes_[index];
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
    if (empty())
    {
      clear();
    }
    return true;
  }

  bool CompositeShape::dropFirst() noexcept
  {
    return remove(0);
  }

  bool CompositeShape::dropLast() noexcept
  {
    return !empty() && remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  std::size_t CompositeShape::lastIndex() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite shape is empty");
    }
    return size_ - 1;
  }

  Shape& CompositeShape::last()
  {
    return at(lastIndex());
  }

  const Shape& CompositeShape::last() const
  {
    return at(lastIndex());
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid shape index");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid shape index");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return at(index);
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return at(index);
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }
}

