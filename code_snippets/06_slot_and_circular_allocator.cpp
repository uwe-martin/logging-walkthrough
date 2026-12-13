// =============================================================================
// Snippet 06: Lock-Free Slot & Bounded CircularAllocator
// Sources (score_baselibs):
//   - score/mw/log/detail/slot.h (lines 67-82)
//   - score/mw/log/detail/circular_allocator.h (lines 64-82)
//   - score/mw/log/slot_handle.h (lines 83-89)
// =============================================================================

// Slot<T>: atomic ownership flag guarding one pre-allocated LogRecord
template <typename T>
class Slot
{
  public:
    bool TryUse() noexcept
    {
        bool expected = false;
        return in_use_.compare_exchange_strong(
            expected, true, std::memory_order_acq_rel, std::memory_order_relaxed);
    }

    void Release() noexcept
    {
        in_use_.store(false, std::memory_order_release);
    }

  private:
    T data_;
    std::atomic<bool> in_use_;
};

// CircularAllocator<LogRecord>: bounded, lock-free slot acquisition
score::cpp::optional<std::size_t> AcquireSlotToWrite() noexcept
{
    const auto max_number_of_loops = buffer_.size();
    std::uint32_t loop_limiter{0UL};
    std::size_t slot_index{};
    do
    {
        loop_limiter++;
        slot_index = claimed_sequence_.fetch_add(1UL);
        slot_index %= buffer_.capacity();

        if (loop_limiter > max_number_of_loops)
        {
            return {};  // All slots busy -> drop message instead of blocking
        }
    } while (!buffer_.at(slot_index).TryUse());

    return slot_index;
}

// SlotHandle: opaque stack value (24 B) supporting up to 4 concurrent recorders
static constexpr std::size_t kMaxRecorders{4U};
std::array<SlotIndex, kMaxRecorders> recorder_to_slot_{};
std::bitset<kMaxRecorders> recorder_slot_available_{};
RecorderIdentifier selected_recorder_{};
