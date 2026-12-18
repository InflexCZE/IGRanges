// Copyright Ian Good

#pragma once

/**
 * This file contains "customization points" required to allow Unreal containers to be used with C++20 Ranges.
 *
 * At least as of UE5.4 these are required. Future versions of the engine might make these obsolete.
 */

#include "Containers/Array.h"
#include "Containers/ArrayView.h"
#include <iterator>

//---------------------------------------------------------------------------------------

#if TARRAY_RANGED_FOR_CHECKS
// Since UE5.9 TArray's checked ranged-for iterator is complete enough that std::ranges picks the member
// begin() over the free functions below, but it declares no value_type, so std::iter_value_t hard-errors.
template <typename ElementType, typename SizeType, bool bReverse>
struct std::indirectly_readable_traits<TCheckedPointerIterator<ElementType, SizeType, bReverse>>
{
	using value_type = std::remove_cv_t<ElementType>;
};
#endif

//---------------------------------------------------------------------------------------

template <class T>
auto begin(TArray<T>& r)
{
	return r.GetData();
}

template <class T>
auto end(TArray<T>& r)
{
	return r.GetData() + r.Num();
}

template <class T>
auto begin(const TArray<T>& r)
{
	return r.GetData();
}

template <class T>
auto end(const TArray<T>& r)
{
	return r.GetData() + r.Num();
}

// optional; compiles fine w/o, but probably better to provide this
template <class T>
auto size(const TArray<T>& r)
{
	return r.Num();
}

//---------------------------------------------------------------------------------------

// optional; compiles fine w/o, but probably better to provide this
template <class T>
auto size(const TArrayView<T>& r)
{
	return r.Num();
}

//---------------------------------------------------------------------------------------
