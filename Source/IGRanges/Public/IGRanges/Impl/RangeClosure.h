// Copyright Ian Good

#pragma once

#include <ranges>
#include <tuple>
#include <type_traits>
#include <utility>

namespace IG::Ranges::Private
{
/**
 * Two adaptors chained before there is a range to run them on, e.g. `std::views::transform(Proj) | Sum()`.
 */
template <class LeftType, class RightType>
struct ComposedClosure
{
	LeftType Left;
	RightType Right;

	template <std::ranges::range RangeType>
	[[nodiscard]] friend constexpr auto operator|(RangeType&& Range, ComposedClosure Self)
	{
		return std::forward<RangeType>(Range) | std::move(Self.Left) | std::move(Self.Right);
	}

	template <class OuterType>
		requires(!std::ranges::range<OuterType>)
	[[nodiscard]] friend constexpr auto operator|(OuterType&& Outer, ComposedClosure Self)
	{
		return ComposedClosure<std::decay_t<OuterType>, ComposedClosure>{std::forward<OuterType>(Outer), std::move(Self)};
	}
};

/**
 * Lets `Range | RangeClosure<Fn, Args...>{args...}` call `Fn{}(Range, args...)`.
 *
 * C++20 has no public way to do this: `std::ranges::range_adaptor_closure` is C++23, and what the standard libraries use
 * internally differs between them.
 */
template <class FnType, class... ArgTypes>
struct RangeClosure
{
	std::tuple<ArgTypes...> Args;

	constexpr RangeClosure()
		requires(sizeof...(ArgTypes) == 0)
	= default;

	constexpr explicit RangeClosure(ArgTypes... InArgs)
		requires(sizeof...(ArgTypes) > 0)
		: Args(std::move(InArgs)...)
	{
	}

	template <std::ranges::range RangeType>
	[[nodiscard]] friend constexpr auto operator|(RangeType&& Range, RangeClosure Self)
	{
		return std::apply(
			[&Range](ArgTypes&... Unpacked) {
				return FnType{}(std::forward<RangeType>(Range), std::move(Unpacked)...);
			},
			Self.Args);
	}

	template <class LeftType>
		requires(!std::ranges::range<LeftType>)
	[[nodiscard]] friend constexpr auto operator|(LeftType&& Left, RangeClosure Self)
	{
		return ComposedClosure<std::decay_t<LeftType>, RangeClosure>{std::forward<LeftType>(Left), std::move(Self)};
	}
};

} // namespace IG::Ranges::Private
