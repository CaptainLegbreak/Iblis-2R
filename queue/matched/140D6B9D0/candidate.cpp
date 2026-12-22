// Blizzard::Telemetry::Fenway::Client::ItemPickedUp::New, as protoc wrote it in item_picked_up.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "item_picked_up.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ItemPickedUp* ItemPickedUp_default_instance_;   // 0x0000000141DEB890
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::ItemPickedUp::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  item_ = NULL;
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::ItemPickedUp::ItemPickedUp()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.ItemPickedUp)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::ItemPickedUp::SharedDtor() {
  if (this != ItemPickedUp_default_instance_) {
    delete user_data_;
    delete item_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::ItemPickedUp::~ItemPickedUp() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.ItemPickedUp)
  SharedDtor();
}

// 0x0000000140D6B9D0
Blizzard::Telemetry::Fenway::Client::ItemPickedUp* Blizzard::Telemetry::Fenway::Client::ItemPickedUp::New() const {
  return new ItemPickedUp;
}
