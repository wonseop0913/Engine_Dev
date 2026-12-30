#pragma once

#include <atomic>
#include <cstdint>
#include <limits>
#include <vector>

namespace Bulb {

template<typename T>
class ObjectHandleRegistry;

// A non-owning identifier. A set handle may still refer to a deleted object.
template<typename T>
class ObjectHandle
{
	friend class ObjectHandleRegistry<T>;

public:
	constexpr ObjectHandle() = default;
	constexpr bool IsSet() const { return _generation != 0; }
	constexpr bool operator==(const ObjectHandle&) const = default;

private:
	constexpr ObjectHandle(uint32_t index, uint64_t generation)
		: _index(index), _generation(generation) {}

	uint32_t _index = (std::numeric_limits<uint32_t>::max)();
	uint64_t _generation = 0;
};

// The owner registers and unregisters objects. This registry never owns them.
// Access must be synchronized by the owner if used across threads.
template<typename T>
class ObjectHandleRegistry
{
public:
	ObjectHandleRegistry() = default;
	ObjectHandleRegistry(const ObjectHandleRegistry&) = delete;
	ObjectHandleRegistry& operator=(const ObjectHandleRegistry&) = delete;

	ObjectHandle<T> Register(T* object)
	{
		if (object == nullptr) return {};

		uint32_t index;
		if (_freeSlots.empty()) {
			if (_slots.size() >= (std::numeric_limits<uint32_t>::max)()) return {};
			index = static_cast<uint32_t>(_slots.size());
			_slots.emplace_back();
		}
		else {
			index = _freeSlots.back();
			_freeSlots.pop_back();
		}

		// A new generation also distinguishes different registry instances.
		uint64_t generation = _nextGeneration.fetch_add(1, std::memory_order_relaxed);
		if (generation == 0)
			generation = _nextGeneration.fetch_add(1, std::memory_order_relaxed);
		_slots[index] = { object, generation };
		return ObjectHandle<T>(index, generation);
	}

	T* Resolve(ObjectHandle<T> handle) const
	{
		if (handle._index >= _slots.size()) return nullptr;
		const auto& slot = _slots[handle._index];
		return slot.generation == handle._generation ? slot.object : nullptr;
	}

	void Unregister(ObjectHandle<T> handle)
	{
		if (Resolve(handle) == nullptr) return;
		_slots[handle._index] = {};
		_freeSlots.push_back(handle._index);
	}

private:
	struct Slot
	{
		T* object = nullptr;
		uint64_t generation = 0;
	};

	inline static std::atomic<uint64_t> _nextGeneration{ 1 };
	std::vector<Slot> _slots;
	std::vector<uint32_t> _freeSlots;
};

}
