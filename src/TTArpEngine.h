#pragma once
#include <cstdint>

namespace ttar {

constexpr int kMaxPool = 32;
constexpr int kMaxEvents = 128;

enum class Style : uint8_t { Played, Up, Down, UpDown, Random, RandomOther, RandomOnce, Brownian, RandomWalk, Shuffle };
enum class Mode : uint8_t { Sample, Pitched, Slice, Chord };

struct Note { uint8_t note = 0, velocity = 0; uint32_t order = 0; bool held = false; };

class NotePool {
  Note notes_[kMaxPool]{}; int count_ = 0; uint32_t order_ = 0; bool latch_ = false;
public:
  void clear(); bool add(uint8_t note, uint8_t velocity); bool remove(uint8_t note);
  void set_latch(bool enabled); int count() const { return count_; }
  const Note& at(int i) const { return notes_[i]; }
  bool contains(uint8_t note) const;
};

struct Event { uint32_t frame; uint8_t status, data1, data2; };
class Scheduler {
  Event events_[kMaxEvents]{}; int count_ = 0;
public:
  void clear() { count_ = 0; }
  bool push(Event e); int size() const { return count_; }
  const Event& at(int i) const { return events_[i]; }
  void shift(uint32_t frames);
};

class Engine {
  NotePool pool_; Scheduler scheduler_; uint32_t rng_ = 1; uint32_t step_ = 0; int cursor_ = 0;
  double sample_rate_ = 48000.0; float controls_[32]{}; bool running_ = false;
  uint32_t random(); int selected_index(Style style); int step_frames() const;
  int output_note(int source, Mode mode) const;
public:
  explicit Engine(double sample_rate);
  void reset(); void set_control(int index, float value); void midi(uint8_t status, uint8_t note, uint8_t velocity);
  void run(uint32_t block_frames); const Scheduler& scheduled() const { return scheduler_; }
  int pool_size() const { return pool_.count(); }
};

} // namespace ttar p
