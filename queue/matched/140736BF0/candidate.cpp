// Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::New, as protoc wrote it in item_transmogrified.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "item_transmogrified.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  game_context_ = NULL;
  output_item_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::ItemTransmogrified()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.ItemTransmogrified)
}

// 0x0000000140736BF0
Blizzard::Telemetry::Fenway::Client::ItemTransmogrified* Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::New() const {
  return new ItemTransmogrified;
}
