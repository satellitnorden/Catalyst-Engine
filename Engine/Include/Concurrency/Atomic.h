#pragma once

//Core.
#include <Core/Essential/CatalystEssential.h>

//STL.
#include <atomic> // IWYU pragma: keep

//For now there's no atomic class, just use the standard library one.
template <typename TYPE>
class Atomic final
{

public:

	/*
	*	Default constructor.
	*/
	FORCE_INLINE Atomic() NOEXCEPT
	{

	}

	/*
	*	Constructor taking the value as an argument.
	*/
	FORCE_INLINE Atomic(const TYPE value) NOEXCEPT
		:
		_Value(value)
	{

	}

	/*
	*	Performs a load operation.
	*/
	FORCE_INLINE NO_DISCARD TYPE Load() const NOEXCEPT
	{
		return _Value.load();
	}

	/*
	*	Performs a store operation.
	*/
	FORCE_INLINE void Store(const TYPE value) NOEXCEPT
	{
		return _Value.store(value);
	}

	/*
	*	Performs a compare/exchange weak operation.
	*/
	FORCE_INLINE NO_DISCARD bool CompareExchangeWeak(TYPE &expected, const TYPE desired) NOEXCEPT
	{
		return _Value.compare_exchange_weak(expected, desired);
	}

	/*
	*	Performs an exchange operation.
	*/
	FORCE_INLINE NO_DISCARD TYPE Exchange(const TYPE value) NOEXCEPT
	{
		return _Value.exchange(value);
	}

	/*
	*	Performs a fetch/add operation.
	*/
	FORCE_INLINE NO_DISCARD TYPE FetchAdd(const TYPE value) NOEXCEPT
	{
		return _Value.fetch_add(value);
	}

	/*
	*	Performs a fetch/sub operation.
	*/
	FORCE_INLINE NO_DISCARD TYPE FetchSub(const TYPE value) NOEXCEPT
	{
		return _Value.fetch_sub(value);
	}

private:

	//The underlying value.
	std::atomic<TYPE> _Value;

};