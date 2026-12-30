// Copyright Ian Good

#include "IGRanges/AllAnyNone.h"
#include "IGRanges/CustomizationPoints.h"
#include "IGRanges/Sum.h"
#include "IGRanges/ToArray.h"
#include "Misc/AutomationTest.h"
#include "Templates/UniquePtr.h"
#include <ranges>

#if WITH_DEV_AUTOMATION_TESTS

DEFINE_SPEC(FIGRangesRangeClosureSpec, "IG.Ranges.RangeClosure", EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)

void FIGRangesRangeClosureSpec::Define()
{
	using namespace IG::Ranges;

	static constexpr auto Square = [](int32 X) { return X * X; };
	static constexpr auto IsEven = [](int32 X) { return X % 2 == 0; };

	It("chains with standard adaptors before there is a range", [this] {
		const TArray<int32> Numbers = {1, 2, 3, 4};

		const auto SumOfEvenSquares = std::views::filter(IsEven) | std::views::transform(Square) | Sum();
		TestEqual("sum", Numbers | SumOfEvenSquares, 20);

		const auto Nested = std::views::filter(IsEven) | (std::views::transform(Square) | ToArray());
		TestEqual("array", Numbers | Nested, TArray<int32>{4, 16});
	});

	It("can be stored and used more than once", [this] {
		const auto HasEven = Any(IsEven);
		TestTrue("first", TArray<int32>{1, 2} | HasEven);
		TestFalse("second", TArray<int32>{1, 3} | HasEven);
	});

	It("accepts predicates that can only be moved", [this] {
		const TArray<int32> Numbers = {1, 2, 3};
		TestTrue("any", Numbers | Any([Limit = MakeUnique<int32>(2)](int32 X) { return X > *Limit; }));
	});
}

#endif // WITH_DEV_AUTOMATION_TESTS
