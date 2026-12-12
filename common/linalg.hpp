#include <concepts>
#include <cstddef>
#include <format>
#include <print>

namespace linalg {
template <std::integral Num> struct Vec2 {
  constexpr Vec2() : x_{0}, y_{0} {}
  constexpr Vec2(Num x, Num y) : x_{x}, y_{y} {}

  constexpr Num x() const { return x_; }
  constexpr Num y() const { return y_; }

  constexpr Num operator[](size_t index) const {
    if (index == 0) {
      return x_;
    } else if (index == 1) {
      return y_;
    } else {
      std::println("Out of bounds vec read");
      return 0;
    }
  }

  constexpr Vec2 operator+(Vec2 rhs) const {
    return {static_cast<Num>(x_ + rhs.x_), static_cast<Num>(y_ + rhs.y_)};
  }

  constexpr Vec2 operator-(Vec2 rhs) const {
    return {static_cast<Num>(x_ - rhs.x_), static_cast<Num>(y_ - rhs.y_)};
  }

  constexpr Vec2 &operator+=(Vec2 rhs) { return *this = *this + rhs; }
  constexpr Vec2 &operator-=(Vec2 rhs) { return *this = *this - rhs; }
  constexpr Vec2 &operator*=(Num rhs) { return *this = *this * rhs; }
  constexpr Vec2 &operator/=(Num rhs) { return *this = *this / rhs; }

  constexpr Vec2 operator*(Num rhs) const {
    return {static_cast<Num>(x_ * rhs), static_cast<Num>(y_ * rhs)};
  }

  friend constexpr Vec2 operator*(Num lhs, Vec2 rhs) { return rhs * lhs; }

  constexpr Vec2 operator/(Num rhs) const {
    return {static_cast<Num>(x_ / rhs), static_cast<Num>(y_ / rhs)};
  }

private:
  Num x_, y_;
};

template <std::integral Num> struct Mat2 {
  using Vec2 = linalg::Vec2<Num>;

  constexpr Mat2(Vec2 col0, Vec2 col1) : col0_{col0}, col1_{col1} {}

  constexpr Vec2 col0() const { return col0_; }
  constexpr Vec2 col1() const { return col1_; }

  // Matrix vector multiplication
  constexpr Vec2 operator*(Vec2 rhs) const {
    return {
        static_cast<Num>(col0_.x() * rhs.x() + col1_.x() * rhs.y()),
        static_cast<Num>(col0_.y() * rhs.x() + col1_.y() * rhs.y())
    };
  }

  // Matrix-matrix multiplication
  constexpr Mat2 operator*(Mat2 rhs) const {
    return {*this * rhs.col0_, *this * rhs.col1_};
  }

  // Element-wise integer division
  constexpr Mat2 operator/(Num s) const {
    return {
        {static_cast<Num>(col0_.x() / s), static_cast<Num>(col0_.y() / s)},
        {static_cast<Num>(col1_.x() / s), static_cast<Num>(col1_.y() / s)}
    };
  }

  constexpr bool divisible_by(Num s) const {
    return col0_.x() % s == 0
           && col0_.y() % s == 0
           && col1_.x() % s == 0
           && col1_.y() % s == 0;
  }

  constexpr Num det() const {
    return static_cast<Num>(col0_.x() * col1_.y() - col1_.x() * col0_.y());
  }

  // M^-1 = adj(M) / det(M)
  constexpr Mat2 adj() const {
    return {
        {col1_.y(), static_cast<Num>(-col0_.y())},
        {static_cast<Num>(-col1_.x()), col0_.x()}
    };
  }

private:
  Vec2 col0_, col1_;
};
} // namespace linalg

template <std::integral Num> struct std::formatter<linalg::Vec2<Num>> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

  auto format(const linalg::Vec2<Num> &v, std::format_context &ctx) const {
    return std::format_to(ctx.out(), "({}, {})", v.x(), v.y());
  }
};

template <std::integral Num> struct std::formatter<linalg::Mat2<Num>> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

  auto format(const linalg::Mat2<Num> &m, std::format_context &ctx) const {
    return std::format_to(ctx.out(), "[{}, {}]", m.col0(), m.col1());
  }
};
